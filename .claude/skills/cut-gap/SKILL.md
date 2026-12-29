---
name: cut-gap
description: Turn a piece of working code into a hands-on gap TODO(<task>) on main, keeping the solutions branch complete, with make check-<task> and make checkpoint-<task> working. Use when cutting a task (A1..B4) of the hands-on.
---

# Cut a hands-on gap

Done for real first with B1 (29 Dec 2026, `match_target/conv_acc/patterns.py`). Format rules: CLAUDE.md
"Hands-on format". Branches: `solutions` = complete code; `main` = solutions + one commit per cut gap.
Any change to given code goes to `solutions` first, then `git merge solutions` into `main`.

## 0. Preconditions
- Working tree clean, on `main`; `solutions` exists (`git branch -v`). If not: the user commits, then
  `git branch solutions` at that commit (no commit by Claude).
- The task has a line in `handson/tasks.txt` (`<task> <file>` or `<task> -`).

## 1. Check first (on the complete code)
- Add a `<task>)` case to `handson/check.sh`: run a test, print `✅ check-<task>: ...` or
  `❌ check-<task>: ...` plus one actionable hint per failure; detect Python errors (`fail_python`).
  Prefer an existing test (B1 reuses `match_target/conv_acc/test_patterns.py`; each case carries its hint).
- Add the task to `HANDSON_CHECKS` in the Makefile.
- `make check-<task>` must pass on the complete code. Mutate the lines you will cut (copy the file
  to the scratchpad first), confirm each mutation gives a specific hint, restore, re-run: ✅.
- These infrastructure changes go to both branches: the user commits them on main *before*
  `solutions` moves (or commit on solutions and merge into main).

## 2. Cut the gap (main only)
- Remove 3–15 lines that carry the idea being taught; keep everything else given (put the
  given checks/lines *above* the gap as the style example).
- Replace them with a comment block:
  `# TODO(<task>): <what to write> (lab guide §<task>, other § refs)`, the conditions/values to
  express in words, `Hints:` (API traps, e.g. a.padding has 4 values; `print(a)`), and
  `Shape (not the answer):` with a commented-out skeleton. Same marker in C (`// TODO(<task>)`).
- Never the answer, not even in the hint text.

## 3. Verify (all must hold)
- `make check-<task>` on main: ❌ with the expected hints (exit ≠ 0).
- main still builds and runs end to end in the container, same cycles as before when the gap does
  not affect the default model (B1: `make match-run MATCH_TARGET=xheep_conv_acc` → 551,402, PASS).
  Run it in the dev container (`docker exec -u heep -w /workspace/heepmatch <id> bash -lc '...'`):
  a native shell needs `RISCV_XHEEP` set, otherwise `make app` fails in CMake.
- `make checkpoint-<next task>` restores the file from `solutions`, backs up the participant's
  version under `build/checkpoint-backup/`, and then `make check-<task>` is ✅;
  `git diff --quiet solutions -- <file>` confirms. Put the gap back afterwards (copy from scratchpad).
- On `solutions` (`git stash`/worktree or after the user commits): `make check-all` ✅.

## 4. Hand over
- The user commits the cut on main ("Cut gap <task>"). Do not commit.
- Update docs/PLAN.md only when verified; the lab-guide page for the task (skill `lab-guide-page`,
  once it exists) takes its expected output from these real runs.
