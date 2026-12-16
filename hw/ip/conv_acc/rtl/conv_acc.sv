// Copyright 2026 Universidad Politecnica de Madrid.
// Solderpad Hardware License, Version 2.1, see LICENSE.md for details.
// SPDX-License-Identifier: Apache-2.0 WITH SHL-2.1
//
// conv_acc: tiny int8 3x3 convolution accelerator for the X-HEEP + MATCH tutorial.
// Specification: hw/ip/conv_acc/doc/spec.md. Bit-exact reference: hw/ip/conv_acc/model/.
//
// One OBI slave (X-HEEP flavour: gnt in the request cycle, rvalid + rdata one cycle later):
//   addr[16] = 0 -> registers (addr[11:2]), addr[16] = 1 -> private L1 SRAM (addr[AW-1:0]).
// Datapath: 4 PEs, one output channel each. Per output pixel and group of 4 channels:
//   MAC phase  C*9 cycles  (1 input byte broadcast + 1 packed weight word per cycle)
//   RQ phase   4 cycles    (scale, bias, shift, clip and byte write of one channel per cycle)
// L1 is a behavioural multi-port memory (simulation model; a real design would bank it).

module conv_acc #(
  parameter int unsigned L1_BYTES = 32 * 1024
) (
  input  logic        clk_i,
  input  logic        rst_ni,
  // OBI slave
  input  logic        req_i,
  input  logic        we_i,
  input  logic [ 3:0] be_i,
  /* verilator lint_off UNUSEDSIGNAL */  // addr[1:0]: word accesses use be_i
  input  logic [31:0] addr_i,
  /* verilator lint_on UNUSEDSIGNAL */
  input  logic [31:0] wdata_i,
  output logic        gnt_o,
  output logic        rvalid_o,
  output logic [31:0] rdata_o,
  // done interrupt (level)
  output logic        irq_o
);

  localparam int unsigned AW = $clog2(L1_BYTES);
  localparam logic [31:0] IdValue = 32'hCA0C_0001;

  // Register word indexes (byte offset >> 2), see sw/conv_acc_regs.h
  localparam logic [9:0] RegCtrl = 10'h00;
  localparam logic [9:0] RegStatus = 10'h01;
  localparam logic [9:0] RegSrc = 10'h02;
  localparam logic [9:0] RegWgt = 10'h03;
  localparam logic [9:0] RegDst = 10'h04;
  localparam logic [9:0] RegScale = 10'h05;
  localparam logic [9:0] RegBias = 10'h06;
  localparam logic [9:0] RegDimHw = 10'h07;
  localparam logic [9:0] RegDimCk = 10'h08;
  localparam logic [9:0] RegPad = 10'h09;
  localparam logic [9:0] RegShift = 10'h0A;
  localparam logic [9:0] RegClipMin = 10'h0B;
  localparam logic [9:0] RegClipMax = 10'h0C;
  localparam logic [9:0] RegFlags = 10'h0D;
  localparam logic [9:0] RegCycles = 10'h0E;
  localparam logic [9:0] RegId = 10'h0F;

  typedef enum logic [2:0] {
    IDLE,
    SETUP,
    MAC,
    RQ,
    FINISH
  } state_e;

  state_e state_q;
  logic   busy;
  assign busy = (state_q != IDLE);

  // ------------------------------------------------------------------------------------------
  // Registers
  // ------------------------------------------------------------------------------------------
  logic irq_en_q, done_q, err_q, in_signed_q;
  logic [31:0] src_q, wgt_q, dst_q, scale_q, bias_q, dim_hw_q, dim_ck_q;
  logic [31:0] clip_min_q, clip_max_q, cycles_q;
  logic [3:0] pad_q;
  logic [4:0] shift_q;

  // ------------------------------------------------------------------------------------------
  // L1 memory
  // ------------------------------------------------------------------------------------------
  logic [7:0] l1_q[L1_BYTES];

  function automatic logic [31:0] l1_rd32(input logic [31:0] a);
    return {l1_q[AW'(a+32'd3)], l1_q[AW'(a+32'd2)], l1_q[AW'(a+32'd1)], l1_q[AW'(a)]};
  endfunction

  // ------------------------------------------------------------------------------------------
  // Bus decode
  // ------------------------------------------------------------------------------------------
  logic       is_l1;
  logic [9:0] reg_idx;
  logic bus_wr, reg_wr, l1_wr, l1_conflict, start;

  assign is_l1       = addr_i[16];
  assign reg_idx     = addr_i[11:2];
  assign bus_wr      = req_i & we_i;
  assign reg_wr      = bus_wr & ~is_l1;
  assign l1_wr       = bus_wr & is_l1 & ~busy;
  assign l1_conflict = req_i & is_l1 & busy;  // L1 belongs to the datapath while busy
  assign start       = reg_wr & (reg_idx == RegCtrl) & wdata_i[0] & ~busy;
  assign gnt_o       = req_i;  // always ready

  // ------------------------------------------------------------------------------------------
  // Datapath: configuration views and loop counters
  // ------------------------------------------------------------------------------------------
  logic [15:0] dim_h, dim_w, dim_c, dim_k;
  logic pad_t, pad_b, pad_l, pad_r;
  logic signed [31:0] oh_s, ow_s;
  logic [16:0] num_g;  // ceil(K/4)
  logic cfg_invalid;

  assign dim_h = dim_hw_q[15:0];
  assign dim_w = dim_hw_q[31:16];
  assign dim_c = dim_ck_q[15:0];
  assign dim_k = dim_ck_q[31:16];
  assign {pad_r, pad_l, pad_b, pad_t} = pad_q;
  assign oh_s = $signed(
      {16'd0, dim_h}
  ) + $signed(
      {31'd0, pad_t}
  ) + $signed(
      {31'd0, pad_b}
  ) - 32'sd2;
  assign ow_s = $signed(
      {16'd0, dim_w}
  ) + $signed(
      {31'd0, pad_l}
  ) + $signed(
      {31'd0, pad_r}
  ) - 32'sd2;
  assign num_g = ({1'b0, dim_k} + 17'd3) >> 2;
  assign cfg_invalid = (dim_c == '0) | (dim_k == '0) | (oh_s <= 0) | (ow_s <= 0) |
                       (|wgt_q[1:0]) | (|scale_q[1:0]) | (|bias_q[1:0]);

  logic [15:0] oy_q, ox_q, c_q;
  logic [16:0] g_q;
  logic [1:0] fy_q, fx_q, lane_q;
  logic [31:0] wptr_q;
  logic [31:0] acc_q  [4];

  logic mac_last, g_last, ox_last, oy_last;
  assign mac_last = (c_q == dim_c - 16'd1) & (fy_q == 2'd2) & (fx_q == 2'd2);
  assign g_last   = (g_q == num_g - 17'd1);
  assign ox_last  = ({16'd0, ox_q} == ow_s - 32'sd1);
  assign oy_last  = ({16'd0, oy_q} == oh_s - 32'sd1);

  // MAC phase: input pixel (zero outside the image) and packed weight word
  logic signed [31:0] iy, ix;
  logic               in_valid;
  /* verilator lint_off UNUSEDSIGNAL */  // L1 addresses wrap modulo L1_BYTES (spec §3)
  logic        [31:0] in_addr;
  /* verilator lint_on UNUSEDSIGNAL */
  logic        [ 7:0] in_byte;
  logic signed [31:0] act;
  logic        [31:0] wword;

  assign iy = $signed({16'd0, oy_q}) + $signed({30'd0, fy_q}) - $signed({31'd0, pad_t});
  assign ix = $signed({16'd0, ox_q}) + $signed({30'd0, fx_q}) - $signed({31'd0, pad_l});
  assign in_valid = (iy >= 0) & (iy < $signed(
      {16'd0, dim_h}
  )) & (ix >= 0) & (ix < $signed(
      {16'd0, dim_w}
  ));
  assign in_addr = src_q + ({16'd0, c_q} * {16'd0, dim_h} + iy) * {16'd0, dim_w} + ix;
  assign in_byte = l1_q[AW'(in_addr)];
  assign act = !in_valid ? 32'sd0 : in_signed_q ? $signed(
      {{24{in_byte[7]}}, in_byte}
  ) : $signed(
      {24'd0, in_byte}
  );
  assign wword = l1_rd32(wptr_q);

  // RQ phase: requantize lane `lane_q` = output channel k
  logic [18:0] k_idx;
  logic        k_valid;
  logic [31:0] rq_scale, rq_bias, rq_t;
  logic signed [31:0] rq_s, rq_lo;
  /* verilator lint_off UNUSEDSIGNAL */  // address wraps modulo L1_BYTES; output is rq_clip[7:0]
  logic [31:0] out_addr;
  logic signed [31:0] rq_clip;
  /* verilator lint_on UNUSEDSIGNAL */

  assign k_idx    = {g_q, lane_q};
  assign k_valid  = k_idx < {3'd0, dim_k};
  assign rq_scale = l1_rd32(scale_q + {11'd0, k_idx, 2'b00});
  assign rq_bias  = l1_rd32(bias_q + {11'd0, k_idx, 2'b00});
  assign rq_t     = acc_q[lane_q] * rq_scale + rq_bias;  // int32, wraps mod 2^32
  assign rq_s     = $signed(rq_t) >>> shift_q;
  assign rq_lo    = (rq_s < $signed(clip_min_q)) ? $signed(clip_min_q) : rq_s;
  assign rq_clip  = (rq_lo > $signed(clip_max_q)) ? $signed(clip_max_q) : rq_lo;
  assign out_addr = dst_q + ({13'd0, k_idx} * oh_s + {16'd0, oy_q}) * ow_s + {16'd0, ox_q};

  logic dp_wr;
  assign dp_wr = (state_q == RQ) & k_valid;

  // ------------------------------------------------------------------------------------------
  // L1 writes (bus or datapath; never both: the bus is locked out while busy)
  // ------------------------------------------------------------------------------------------
  always_ff @(posedge clk_i) begin
    if (l1_wr) begin
      for (int b = 0; b < 4; b++) begin
        if (be_i[b]) l1_q[{addr_i[AW-1:2], 2'(b)}] <= wdata_i[8*b+:8];
      end
    end
    if (dp_wr) l1_q[AW'(out_addr)] <= rq_clip[7:0];
  end

  // ------------------------------------------------------------------------------------------
  // Register file and status
  // ------------------------------------------------------------------------------------------
  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      irq_en_q    <= 1'b0;
      done_q      <= 1'b0;
      err_q       <= 1'b0;
      in_signed_q <= 1'b0;
      src_q       <= '0;
      wgt_q       <= '0;
      dst_q       <= '0;
      scale_q     <= '0;
      bias_q      <= '0;
      dim_hw_q    <= '0;
      dim_ck_q    <= '0;
      pad_q       <= '0;
      shift_q     <= '0;
      clip_min_q  <= '0;
      clip_max_q  <= '0;
      cycles_q    <= '0;
    end else begin
      // CTRL.IRQ_EN and STATUS (W1C) are writable at any time
      if (reg_wr && reg_idx == RegCtrl) irq_en_q <= wdata_i[1];
      if (reg_wr && reg_idx == RegStatus) begin
        if (wdata_i[1]) done_q <= 1'b0;
        if (wdata_i[2]) err_q <= 1'b0;
      end
      // configuration registers: ignored while busy
      if (reg_wr && !busy) begin
        unique case (reg_idx)
          RegSrc:     src_q <= wdata_i;
          RegWgt:     wgt_q <= wdata_i;
          RegDst:     dst_q <= wdata_i;
          RegScale:   scale_q <= wdata_i;
          RegBias:    bias_q <= wdata_i;
          RegDimHw:   dim_hw_q <= wdata_i;
          RegDimCk:   dim_ck_q <= wdata_i;
          RegPad:     pad_q <= wdata_i[3:0];
          RegShift:   shift_q <= wdata_i[4:0];
          RegClipMin: clip_min_q <= wdata_i;
          RegClipMax: clip_max_q <= wdata_i;
          RegFlags:   in_signed_q <= wdata_i[0];
          default:    ;
        endcase
      end
      // run status
      if (start) begin
        done_q   <= 1'b0;
        err_q    <= 1'b0;
        cycles_q <= '0;
      end else if (busy) begin
        cycles_q <= cycles_q + 32'd1;
      end
      if (l1_conflict) err_q <= 1'b1;
      if (state_q == SETUP && cfg_invalid) err_q <= 1'b1;
      if (state_q == FINISH) done_q <= 1'b1;
    end
  end

  assign irq_o = done_q & irq_en_q;

  // ------------------------------------------------------------------------------------------
  // Bus read data (registered, valid one cycle after the request)
  // ------------------------------------------------------------------------------------------
  logic [31:0] rdata_d;
  always_comb begin
    rdata_d = '0;
    if (is_l1) begin
      if (!busy) rdata_d = l1_rd32({addr_i[31:2], 2'b00});
    end else begin
      unique case (reg_idx)
        RegCtrl:    rdata_d = {30'd0, irq_en_q, 1'b0};
        RegStatus:  rdata_d = {29'd0, err_q, done_q, busy};
        RegSrc:     rdata_d = src_q;
        RegWgt:     rdata_d = wgt_q;
        RegDst:     rdata_d = dst_q;
        RegScale:   rdata_d = scale_q;
        RegBias:    rdata_d = bias_q;
        RegDimHw:   rdata_d = dim_hw_q;
        RegDimCk:   rdata_d = dim_ck_q;
        RegPad:     rdata_d = {28'd0, pad_q};
        RegShift:   rdata_d = {27'd0, shift_q};
        RegClipMin: rdata_d = clip_min_q;
        RegClipMax: rdata_d = clip_max_q;
        RegFlags:   rdata_d = {31'd0, in_signed_q};
        RegCycles:  rdata_d = cycles_q;
        RegId:      rdata_d = IdValue;
        default:    rdata_d = '0;
      endcase
    end
  end

  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      rvalid_o <= 1'b0;
      rdata_o  <= '0;
    end else begin
      rvalid_o <= req_i;
      if (req_i && !we_i) rdata_o <= rdata_d;
    end
  end

  // ------------------------------------------------------------------------------------------
  // Control FSM and loop counters
  // ------------------------------------------------------------------------------------------
  always_ff @(posedge clk_i or negedge rst_ni) begin
    if (!rst_ni) begin
      state_q <= IDLE;
      oy_q    <= '0;
      ox_q    <= '0;
      g_q     <= '0;
      c_q     <= '0;
      fy_q    <= '0;
      fx_q    <= '0;
      lane_q  <= '0;
      wptr_q  <= '0;
      for (int j = 0; j < 4; j++) acc_q[j] <= '0;
    end else begin
      unique case (state_q)
        IDLE: if (start) state_q <= SETUP;

        SETUP: begin
          oy_q   <= '0;
          ox_q   <= '0;
          g_q    <= '0;
          c_q    <= '0;
          fy_q   <= '0;
          fx_q   <= '0;
          lane_q <= '0;
          wptr_q <= wgt_q;
          for (int j = 0; j < 4; j++) acc_q[j] <= '0;
          state_q <= cfg_invalid ? FINISH : MAC;
        end

        MAC: begin
          for (int j = 0; j < 4; j++) begin
            acc_q[j] <= acc_q[j] + 32'(act * $signed({{24{wword[8*j+7]}}, wword[8*j+:8]}));
          end
          wptr_q <= wptr_q + 32'd4;
          if (fx_q == 2'd2) begin
            fx_q <= '0;
            if (fy_q == 2'd2) begin
              fy_q <= '0;
              c_q  <= c_q + 16'd1;
            end else begin
              fy_q <= fy_q + 2'd1;
            end
          end else begin
            fx_q <= fx_q + 2'd1;
          end
          if (mac_last) begin
            lane_q  <= '0;
            state_q <= RQ;
          end
        end

        RQ: begin
          lane_q <= lane_q + 2'd1;
          if (lane_q == 2'd3) begin
            for (int j = 0; j < 4; j++) acc_q[j] <= '0;
            c_q     <= '0;
            fy_q    <= '0;
            fx_q    <= '0;
            state_q <= MAC;
            if (g_last) begin
              g_q    <= '0;
              wptr_q <= wgt_q;
              if (ox_last) begin
                ox_q <= '0;
                if (oy_last) state_q <= FINISH;
                else oy_q <= oy_q + 16'd1;
              end else begin
                ox_q <= ox_q + 16'd1;
              end
            end else begin
              g_q <= g_q + 17'd1;  // wptr_q already points at the next group's weights
            end
          end
        end

        FINISH:  state_q <= IDLE;
        default: state_q <= IDLE;
      endcase
    end
  end

endmodule
