# MATCH notes for the X-HEEP target (MATCH @ 9fef665)

Facts collected from reading `third_party/match` (15 Dec 2026). Items marked **(verified)** were run
here; the rest come from reading the code. Re-check them when bumping the MATCH commit.

## Environment (verified)
- Python **3.10** (MATCH fails on 3.11: numpy-array dataclass default in `match/matcha/tensor.py`).
- Extra deps not in MATCH's `requirements.txt`: `scripts/match-requirements-extra.txt` (`ortools<9.12`, `openpyxl`, `numpy<2`).
- TVM 0.15.dev0 built with LLVM 14 (`scripts/build_match.sh`). The graph flow also needs host **`clang`**.
- `test/test.py` writes into the submodule (`test/builds/`, `tmp/`); `match.match()` `rmtree`s its `output_path`;
  ZigZag writes `tmp/match-layer_*.json` relative to the cwd. Run our driver from `build/`.

## Defining the target outside MATCH
- `match.match(model=MatchModel(...), target=<MatchTarget instance>, output_path=...)` accepts any instance;
  the CLI registry (`match/target/get_target.py`) is only for built-in names.
- References: `test/targets/default.py` (minimal CPU-only), `test/targets/GAP9.py` (full pattern),
  `test/targets/arcane.py` (an X-HEEP target), `examples/targets/isolde_basic/astral.py` (bare-metal, static arena).
  Do not copy `match/target/examples/{gap9,diana}`: old API.
- `name` must be a plain C identifier (it becomes `include/<name>.h` and part of `match.<target>.<module>.<pattern>`).
- **Singleton**: `MatchTarget.__new__` caches one instance per class, inherited through subclasses. Make the
  CPU-only and conv_acc targets *sibling* classes, never `XheepAccel(XheepCpu)`.
- Never put `match` in `model_name`: the graph runtime marks nodes as offloaded if `"match"` is in the function name.
- Override `host_memories()`; `MemoryInst.k_bytes` is in **KiB**.
- Bare-metal settings: `has_external_memory=False`, `alloc_fn=free_fn=""` (static arena),
  `params_off_chip_file=False`, `fix_io_tensors_in_ext_mem=False`, `timestamp_to_ms=""` (report cycles),
  timestamp API = our timer, `params_data_on_chip_flag` for attributes (e.g. alignment) on weights and arena.
- Use `examples/targets/isolde_basic/config/tvm_runtime.c` as the runtime template: `TVMPlatformMemoryAllocate`
  must call `match_try_alloc_from_match_mem()` so TVM workspaces come from the planned arena.

## Model format
- Integerized ONNX graphs, not QDQ: `Conv(uint8, int8) → Cast(int32) → Mul → Add → Div(2^n) → Floor → Clip → Cast`.
  `MatchRequantRewriter` (target `network_transformations`) turns Div/Floor into `right_shift`.
  Building directly in Relay: see `test/quants.py`.
- `MatchModel(filename, model_type="onnx", model_name, executor="graph", default_inputs, golden_cpu_model,
  profile, profile_fallback, debug, debug_fallback, benchmark_model=<int>)`.
- Input files are used only if their count equals the number of graph params; otherwise **random inputs, silently**.
- The graph runtime writes golden activations (`models/<model>/golden/*.hex`, raw binary) and per-node
  checksums (checked with `debug=True`). No expected-output array: compare against our own golden.

## Generated code (graph executor)
- Layout: `src/`, `include/`, `codegen/<model>/{src,include}`, `runtime/` (TVM CRT), `Makefile` (host build, not usable as is).
- Firmware needs: `TVMPlatformMemoryAllocate/Free`, `TVMPlatformAbort`, `TVMLogf`, `TVMFuncRegisterGlobal` (stub),
  CRT `crt_backend_api.c` + `stack_allocator.c`, MATCH `src/match/*.c`, timestamp fn, `printf`.
- Profiling: set `profile=True` **and** `profile_fallback=True` together (otherwise it does not compile).
- GCC ≥ 14 needs relaxing flags (`-Wno-implicit-function-declaration -Wno-int-conversion -Wno-implicit-int
  -Wno-incompatible-pointer-types`) or `-include stdio.h`: MATCH static C has implicit declarations.

## ExecModule API (for Part B)
- `PartitioningPattern(name, pattern_fn, ordered_operation="nn.conv2d", additional_checks=fn)`; `pattern_fn` takes
  no args; `additional_checks(node)` gets the *last* op; `match.partition.utils.add_checks_get_first_op` walks back.
- `module_memories() -> [MemoryInst(name, k_bytes, ..., sw_controlled=True, double_buffering_support=...)]`.
- `zigzag_optimal_spatial_mapping_def(match_node, pattern_name) -> [("K", 4), ...]`.
- `zigzag_cost_model()` returns a class derived from `match.cost_model.zigzag.ZigZagMatchCostModel`;
  override `def_transfer_cost()` (dict per operand) and `def_innermost_loops_cost()`.
- `update_constants(match_node, pattern_name)`: weight repacking (OIHW → conv_acc packed layout).
- API hooks `comp_apis_def / mem_apis_def / sync_apis_def / platform_apis_def(apis, pattern_name)` must **return** the object.
  `ExecModule.__init__` sets `time_stop_fn` (typo) while templates read `timer_stop_fn`.
- Intermediate tensors in node templates use `target.alloc_fn`: breaks with a static arena; avoid patterns that create them.

## ExecModule in practice: conv_acc (verified 16 Dec 2026)
- `update_constants` is called **twice** per node: make the weight repacking idempotent (we mark the
  tensor layout `CONV_ACC_PACKED` and skip it the second time).
- Const tensors of a conv node: `conv2d_arg_1` (OIHW int8), `multiply_arg_1` / `add_arg_1` (shape (1, K) int32),
  `right_shift_arg_1` (scalar). Op attrs reach C as `MatchConv2DAttrs`, `MatchRightShiftAttrs.right_shift`,
  `MatchClipAttrs.clip_min/max`, looked up by name with `ctx->ops->get_op(ctx->ops, "right_shift")`.
- Tensor order in `ctx->tensors`: pattern inputs in order (input, weights, scale, bias), output last.
  Tile of dim d at memory m: `tensor->tiles[m * num_dims + d]`; `.size` = real data rows of the tile
  (padding excluded), `curr_idx < 0` = padding before, `dim->size - (dim->curr_max_size + curr_idx) < 0` = after.
- MATCH generates `include/<exec_module name>.h` and `include/<target name>.h`: a driver header with the
  module's name (`conv_acc.h`) is shadowed. Ours is `conv_acc_driver.h`.
- The memory names become C macros (`XHEEP_L2 0`, `CONV_ACC_L1 1`) and so do pattern names (`conv2d_u8 0`);
  `ctx->pattern_name` compares against them.
- **Use `tensor->pt`, not `tensor->pts[L1]`, in compute_tile.** Tensors ZigZag does not know about (scale,
  bias) are loaded whole once per layer, outside the tile loops; MATCH then moves `->pt` per tile.
- **Default schedules break dense-tensor accelerators.** The default `adjust_temporal_mapping` keeps fewer
  loops in L1 for the output than for the inputs, so the input stays resident while compute iterates over
  sub-windows (`->pt` moves inside the L1 buffer, tile sizes stay those of the buffer). conv_acc has no
  stride registers: our cost model gives every operand the same innermost loops (one load per run).
- The base cost model's `overall_latency_async` assumes transfers overlap compute; blocking hooks need a
  sync formula (we override `def_overall_execution`). `MATCH_ITERATION_LATENCY` etc. are instance
  attributes set before the evaluation runs: override the formula, not the constants.
- X-HEEP DMA: the SDK's `dma_copy` waits with `wfi` + interrupt (~700 cycles per transfer) and never resets
  `DIM_CONFIG`. Programming the registers directly and polling `STATUS.READY` costs ~160 cycles per
  transaction; 2D transactions (`SIZE_D2`, `*_INC_D2` = row stride − (row bytes − element size)) copy a
  strided tile per channel in one go.
