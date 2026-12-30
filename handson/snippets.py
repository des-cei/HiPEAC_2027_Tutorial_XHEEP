#!/usr/bin/env python3
"""Paste markers on main <-> snippets in handson/snippets/ <-> complete files on solutions (organisers).

A gap on main is a block that starts with
    # TODO(<task>): paste handson/snippets/<file> here, replacing this block (lab guide §<task>).
followed by comment lines and ends with the first non-comment line (the stub). Participants replace
the whole block with the snippet; this script does the same.

  python3 handson/snippets.py apply <task>...   paste the snippets of these tasks into the working files
  python3 handson/snippets.py check [ref]       main's files + all snippets == the files on ref (solutions)
"""
import difflib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MARKER = re.compile(r"^\s*# TODO\((\w+)\): paste (handson/snippets/\S+) here")


def task_files():
    """Files participants edit, from handson/tasks.txt."""
    files = []
    for line in (ROOT / "handson/tasks.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) == 2 and not line.startswith("#") and parts[1] != "-" and parts[1] not in files:
            files.append(parts[1])
    return files


def paste(text, tasks=None):
    """Replace every paste block (of `tasks`, or all) in text by its snippet. Returns (text, pasted)."""
    lines, out, pasted, i = text.splitlines(keepends=True), [], [], 0
    while i < len(lines):
        m = MARKER.match(lines[i])
        if m and (tasks is None or m.group(1) in tasks):
            i += 1
            while i < len(lines) and lines[i].lstrip().startswith("#"):
                i += 1
            i += 1  # the stub line
            out.append((ROOT / m.group(2)).read_text())
            pasted.append(m.group(2))
        else:
            out.append(lines[i])
            i += 1
    return "".join(out), pasted


def apply(tasks):
    for f in task_files():
        path = ROOT / f
        new, pasted = paste(path.read_text(), set(tasks))
        if pasted:
            path.write_text(new)
            print(f"{f}: pasted {', '.join(pasted)}")


def check(ref):
    ok = True
    for f in task_files():
        new, pasted = paste((ROOT / f).read_text())
        want = subprocess.run(["git", "show", f"{ref}:{f}"], cwd=ROOT, capture_output=True, text=True).stdout
        if new == want:
            print(f"✅ {f}: + {len(pasted)} snippet(s) == {ref}")
        else:
            ok = False
            print(f"❌ {f}: + {len(pasted)} snippet(s) differs from {ref}")
            diff = difflib.unified_diff(want.splitlines(keepends=True), new.splitlines(keepends=True),
                                        f"{ref}:{f}", f"main+snippets:{f}")
            print("".join(diff)[:3000])
    return 0 if ok else 1


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "apply":
        apply(sys.argv[2:])
    elif len(sys.argv) in (2, 3) and sys.argv[1] == "check":
        sys.exit(check(sys.argv[2] if len(sys.argv) == 3 else "solutions"))
    else:
        sys.exit(__doc__)
