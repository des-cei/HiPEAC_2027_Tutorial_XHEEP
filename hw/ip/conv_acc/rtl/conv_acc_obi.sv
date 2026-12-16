// Copyright 2026 Universidad Politecnica de Madrid.
// Solderpad Hardware License, Version 2.1, see LICENSE.md for details.
// SPDX-License-Identifier: Apache-2.0 WITH SHL-2.1
//
// conv_acc with X-HEEP OBI struct ports, for the heepmatch external slave crossbar.

module conv_acc_obi #(
  parameter int unsigned L1_BYTES = 32 * 1024
) (
  input  logic                          clk_i,
  input  logic                          rst_ni,
  input  xheep_obi_pkg::xheep_obi_req_t slave_req_i,
  output xheep_obi_pkg::xheep_obi_rsp_t slave_resp_o,
  output logic                          irq_o
);

  conv_acc #(
    .L1_BYTES(L1_BYTES)
  ) conv_acc_i (
    .clk_i,
    .rst_ni,
    .req_i   (slave_req_i.req),
    .we_i    (slave_req_i.we),
    .be_i    (slave_req_i.be),
    .addr_i  (slave_req_i.addr),
    .wdata_i (slave_req_i.wdata),
    .gnt_o   (slave_resp_o.gnt),
    .rvalid_o(slave_resp_o.rvalid),
    .rdata_o (slave_resp_o.rdata),
    .irq_o
  );

endmodule
