---
name: lab-guide-page
description: Write one task page of the Hands-on 2.2 lab guide (LaTeX, docs/lab_guide) in the fixed layout, with snippets and expected outputs copied from the real code and real runs. Use after a gap is cut (skill cut-gap) or when the code behind a page changes.
---

# Write a lab-guide task page

Done for real with B0 (conv_acc card), B1, B2 (29–30 Dec 2026). Since 30 Dec the guide is a **tutorial**
(user decision): participants paste a given snippet, the page explains what they pasted, and an experiment
makes them predict-then-run. Tone: **didactic but not verbose**: worked examples with real numbers (B2's
byte count of a tile at 32 vs 4 KiB), a loop nest, a real "what a different choice does" comparison.
One page per task; two when the idea needs it (B2: page 1 = Background, `\newpage`, page 2 = Paste..Experiment).

## Files
- `docs/lab_guide/lab_guide.tex`: document; `\input{partX/<id>}` per task, in order. Parts start with
  `\partsection{...}` (the first task stays on the section's page). Setup has "How each task works"
  (copy from VS Code, select the TODO block as whole lines, paste, check): don't repeat it per page.
- `docs/lab_guide/labguide.sty`: layout. Do not restyle per page.
- `docs/lab_guide/part{A,B}/<id>.tex`: one file per task (lowercase id, e.g. `partB/b1.tex`).
- Build: `make lab-guide` → `build/lab_guide/lab_guide.pdf` (latexmk; log in build/logs/lab-guide.log).

## Page layout (always this order)
```latex
% <id>. Snippets: handson/snippets/<files>. Outputs: <commands, date, cycles>.
\task{B1}{Title}{match\_target/conv\_acc/patterns.py}{10 min}   % file empty for read/run-only pages
\Goal        one or two sentences
\Background  the idea + one figure (TikZ) + a worked example from real runs; numbered bold run-in
             paragraphs (\textbf{1. ...}) when there are two ideas; refer to other pages with \tref{B0}
\Paste       "Replace the TODO(<id>) block in <function> with:" + \snippet{<task>_<what>.py}
             (prints the snippet file itself, numbered; never retype code in the .tex)
\Explain     "What you pasted": bullets keyed to snippet lines with \Ln{2--3}; why the hardware needs it
\TaskCheck   the passing make check-<id> line (term box); may sit at the end of \Explain if space is short
\Expected    "Run it": the command (term box, never a long \texttt) + real UART lines, "..." for cuts
\Experiment  one change to make, "Predict first:" questions, then the real output and one sentence of why
```
Run-only tasks (B4, A2): `\task{B4}{Title}{}{min}` (no file) → `\Goal` → `\Background` (2 lines) → `\Expected`
(commands + real output, e.g. `make report`) → `\TaskCheck` → `\Discuss` (3–4 bold questions, each with an
italic note answering it from the real numbers). In italic notes wrap code as `\textup{\texttt{...}}`
(inconsolata has no italic: font warning).
(`\Check` is taken by fontawesome5: the macro is `\TaskCheck`.)

## Content rules
- Code shown is only ever `\snippet{...}` (from handson/snippets/) or real terminal output.
- Outputs: copy from real runs (after `python3 handson/snippets.py apply <tasks>`: `make check-<id>`, the UART
  of `make match-run ...` in the dev container). Write the source and date in the page's first comment line.
- Numbers (cycles, sizes) must match docs/results.md.
- "Run it" must be reachable *at that task* with the later tasks not done (B1's run only offloads after B2:
  B1 shows the build note, B2 shows the offloaded run).
- Experiments must be real runs too (B1: snippet without the padding lines → check-B1 1 FAIL; B2:
  `CONV_ACC_L1_KB=4` → 16 runs, 817,302 cycles). Keep each under ~3 min of simulation.

## LaTeX traps met
- `_` inside `\texttt{}` must be `\_` (not inside pycode/term listings).
- Non-ASCII in listings needs a `literate` entry in labguide.sty (✅ ❌ → × § are mapped).
- tcolorbox listings do not break across pages: if a page spills, tighten text, merge boxes; do not shrink fonts.
- Long commands in `\texttt` cannot break (Overfull): put them in a `term` box.
- Underscores in a tcolorbox title: `\detokenize{...}` (done in `\snippet`).
- `\checkmark` is undefined (no amssymb): use `\faCheck`.
- Wrap a centred figure as `\par{\centering ... \par}` (without the leading `\par` the paragraph above is centred).

## Verify
1. `make lab-guide` ✅ and no `Overfull`/`undefined` in `build/lab_guide/lab_guide.log`.
2. Render and look: `pdftoppm -r 70 -png -f <p> -l <p> build/lab_guide/lab_guide.pdf <scratchpad>/lg`,
   then read the PNG: nothing spilling, no heading orphaned at a page bottom, references show §<id>.
