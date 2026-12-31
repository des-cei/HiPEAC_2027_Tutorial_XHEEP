---
name: cut-gap
description: Turn a piece of working code into a hands-on paste block TODO(<task>) on main with its snippet in handson/snippets/, keeping the solutions branch = main + snippets, with make check-<task> and make checkpoint-<task> working. Use when cutting a task (A1..B4) of the hands-on.
---

# Cut a hands-on task (tutorial format)

Done for real with B1 and B2 (29–30 Dec 2026). Since 30 Dec the hands-on is a **tutorial**, not a guessing
exercise (user decision): participants paste a given snippet and the lab guide explains it line by line,
then an experiment asks them to predict-then-run. Python copied from a PDF loses its indentation (tested
with pdftotext), so snippets live as files in `handson/snippets/` and the PDF prints those same files.

Invariant: **`main`'s files + snippets pasted == `solutions`** (`make check-snippets` on main).
Any change to given code: commit on `main`, then `git cherry-pick` it onto `solutions` (no merges).

Run-only tasks (`<task> -` in tasks.txt, e.g. B4) have no snippet: their check reads the recorded runs
(`make match-run` → `handson/report.py record`; `report.py check`), and they stay out of `HANDSON_CHECKS`
(check-all must not need simulations).

## 0. Preconditions
- On `main`; `solutions` exists (`git branch -v`). The task has a line in `handson/tasks.txt`.

## 1. Check first (on the complete code)
- Add a `<task>)` case to `handson/check.sh` using `run_cases <module> <header> <ok msg> <fail msg> <unit>`:
  the test prints the header, then `OK ...` / `FAIL ...` + `     hint: ...` lines; Python errors (also
  IndentationError from a bad paste) go to `fail_python`. Add the task to `HANDSON_CHECKS` in the Makefile.
- Try the wrong answers end to end first: if they still compile, run and PASS (B2: wrong spatial mapping =
  only a slower schedule), the check must be a unit test on the Python objects (B2: `test_module.py`).
- Mutate the lines you will cut (copy the file to the scratchpad first): each mutation gives a specific
  hint. Keep one mutation's real output for the page's Experiment (B1: drop the padding lines → 1 FAIL).

## 2. Cut (main)
- Snippet `handson/snippets/<task>_<what>.py`: the exact lines, with their indentation in the target file,
  ending with a newline; first line a short comment saying what the block is. 2–10 lines.
- In the file, replace those lines with a paste block (parsed by `handson/snippets.py`):
  ```
  # TODO(<task>): paste handson/snippets/<task>_<what>.py here, replacing this block (lab guide §<task>).
  # <one line: what the block does>
  <stub line>  # stub: <what happens without it>
  ```
  The block ends at the first non-comment line (the stub). The stub must keep `main` building and running
  (B1 `pass`, B2 `return []` / `return None`). C code that uses names MATCH generates from the cut Python
  (B2: `CONV_ACC_L1` from `module_memories()`) needs a guard in the given C (`#ifndef` + `#pragma message`
  naming the task). Same marker in C (`// TODO(<task>): paste ...`) if a C task comes.

## 3. Verify (all must hold)
- `make check-<task>` on main: ❌ with the expected hints.
- `python3 handson/snippets.py apply <earlier tasks> <task>` (what a participant does), then
  `make check-<task>` ✅ and the run in the dev container gives the reference cycles
  (`docker exec -u heep -w /workspace/heepmatch <id> bash -lc 'make match-run MATCH_TARGET=xheep_conv_acc'`
  → 551,402, PASS; a native shell needs `RISCV_XHEEP` or `make app` fails in CMake). Keep the UART for the page.
- main with the gap still runs end to end (B2 gap: everything on the CPU, 5,837,802 cycles, PASS).
- Put the gap files back (scratchpad copies).
- After the user's commits (or in a throwaway clone): `make check-snippets` ✅ on main; `make check-all` ✅ on
  solutions (in a worktree/clone: `MATCH_VENV=<main>/build/match-venv MATCH_DIR=<main>/third_party/match`);
  `make checkpoint-<next>` gives files equal to solutions.

## 4. Hand over (the user commits; test the sequence in a throwaway clone first)
```
git add <infra: check.sh, snippets.py, handson/snippets/, Makefile, tests, given-code fixes>
git commit -m "..."                                                        # main
git add -A && git commit -m "Task <task>: paste block; lab guide <task>"   # main
git checkout solutions && git cherry-pick main~1
git checkout main -- <task files> && python3 handson/snippets.py apply <all tasks so far>
git commit -am "solutions = main + snippets"
git checkout main && make check-snippets
```
- Update docs/PLAN.md only when verified; then the page (skill `lab-guide-page`).
