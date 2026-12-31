#!/usr/bin/env python3
"""Results of the MATCH runs, side by side (task B4).

  report.py record <target> [L1 KiB]   called by `make match-run`: saves the run just made (MATCH's predicted
                                       cycles from build/logs/match-compile.log, measured cycles and PASS
                                       from build/logs/verilator-run.log) to build/report/<run>.json
  report.py show                       `make report`: per-layer table of every recorded run
  report.py check                      `make check-B4`: are the three runs of B4 recorded and correct?
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LOGS = ROOT / "build" / "logs"
OUT = ROOT / "build" / "report"
CPU = "xheep"
B4_RUNS = [CPU, "xheep_conv_acc L1 32 KiB", "xheep_conv_acc L1 4 KiB"]
ROWS = ["conv1", "conv2", "maxpool1", "conv3", "maxpool2", "fc", "other"]


def run_name(target, l1_kb):
    return target if target == CPU else f"{target} L1 {l1_kb or 32} KiB"


def layer_rows(layers):
    """Map the TVM function names of one build to model layers (CPU and conv_acc builds name them differently)."""
    rows, convs, pools = {r: 0 for r in ROWS}, 0, 0
    for name, cycles in layers:
        if "match_main" in name or "conv2d" in name:
            convs += 1
            key = f"conv{convs}"
        elif "max_pool2d" in name:
            pools += 1
            key = f"maxpool{pools}"
        elif "dense" in name:
            key = "fc"
        else:
            key = "other"  # layout transforms, flatten
        rows[key if key in rows else "other"] += cycles
    return rows


def record(target, l1_kb):
    compile_log = (LOGS / "match-compile.log").read_text(errors="replace")
    run_log = (LOGS / "verilator-run.log").read_text(errors="replace")
    layers = [(n, int(c)) for n, c in re.findall(r"^\[tvmgen_(\w+)\]\s+(\d+)\s*$", run_log, re.M)]
    total = re.search(r"Simulation finished after (\d+) clock cycles", run_log)
    acc = re.search(r"\[conv_acc\] (\d+) runs", run_log)
    dma = re.search(r"DMA: (\d+) transactions", run_log)
    rec = {
        "run": run_name(target, l1_kb),
        "rows": layer_rows(layers),
        "predicted": [float(p) for p in re.findall(r"expected latency ([0-9.]+)", compile_log)],
        "total": int(total.group(1)) if total else None,
        "pass": "[CHECK] PASS" in run_log,
        "conv_acc_runs": int(acc.group(1)) if acc else 0,
        "dma_transactions": int(dma.group(1)) if dma else 0,
    }
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / (rec["run"].replace(" ", "_") + ".json")).write_text(json.dumps(rec, indent=1))
    total_txt = f"{rec['total']:,}" if rec["total"] else "?"
    print(f"   recorded for make report: {rec['run']}: {total_txt} cycles, {'PASS' if rec['pass'] else 'FAIL'}")


def load():
    recs = {json.loads(p.read_text())["run"]: json.loads(p.read_text()) for p in sorted(OUT.glob("*.json"))}
    order = [r for r in B4_RUNS if r in recs] + sorted(r for r in recs if r not in B4_RUNS)
    return [recs[r] for r in order]


def show():
    recs = load()
    if not recs:
        print("no runs recorded yet: make match-run MATCH_TARGET=... records one")
        return 0
    w = 26
    print("cycles per layer: measured (MATCH predicted, error)")
    print(f"{'layer':<10}" + "".join(f"{r['run']:>{w}}" for r in recs))
    for row in ROWS:
        cells = []
        for r in recs:
            c, conv = r["rows"][row], row.startswith("conv")
            k = int(row[4:]) - 1 if conv else -1
            if not c:
                cells.append("-")
            elif conv and k < len(r["predicted"]):
                p = r["predicted"][k]
                cells.append(f"{c:,} ({p:,.0f}, {100 * (p - c) / c:+.1f}%)")
            else:
                cells.append(f"{c:,}")
        if any(x != "-" for x in cells):
            print(f"{row:<10}" + "".join(f"{x:>{w}}" for x in cells))
    layers = [sum(r["rows"].values()) for r in recs]
    totals = [r["total"] or 0 for r in recs]
    cpu = next((i for i, r in enumerate(recs) if r["run"] == CPU), None)
    for label, vals in (("layers", layers), ("whole run", totals)):  # whole run = + boot and printf
        print(f"{label:<10}" + "".join(f"{v:>{w},}" for v in vals))
        if cpu is not None:
            print(f"{'  speedup':<10}" + "".join(f"{vals[cpu] / v:>{w - 1}.1f}x" for v in vals))
    print(f"{'output':<10}" + "".join(f"{'PASS' if r['pass'] else 'FAIL':>{w}}" for r in recs))
    print(f"{'acc runs':<10}" + "".join(f"{r['conv_acc_runs']:>{w}}" for r in recs))
    print(f"{'DMA xfers':<10}" + "".join(f"{r['dma_transactions']:>{w}}" for r in recs))
    return 0


def check():
    recs = {r["run"]: r for r in load()}
    cmds = {CPU: "make match-run MATCH_TARGET=xheep",
            B4_RUNS[1]: "make match-run MATCH_TARGET=xheep_conv_acc",
            B4_RUNS[2]: "make match-run MATCH_TARGET=xheep_conv_acc CONV_ACC_L1_KB=4"}
    print("B4 runs:")
    ok = True
    for run in B4_RUNS:
        r = recs.get(run)
        if r and r["pass"] and (run == CPU or r["conv_acc_runs"] > 0):
            print(f"OK   {run}: {r['total']:,} cycles, PASS")
        else:
            ok = False
            why = "not run yet" if not r else "output FAIL" if not r["pass"] else "no layer ran on conv_acc"
            print(f"FAIL {run}: {why}")
            print(f"     hint: {cmds[run]}" + ("" if run != CPU else "   (the Part A baseline, A2)"))
    return 0 if ok else 1


if __name__ == "__main__":
    if len(sys.argv) in (3, 4) and sys.argv[1] == "record":
        record(sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else "")
    elif sys.argv[1:] == ["show"]:
        sys.exit(show())
    elif sys.argv[1:] == ["check"]:
        sys.exit(check())
    else:
        sys.exit(__doc__)
