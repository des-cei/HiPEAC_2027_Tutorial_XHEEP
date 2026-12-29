---
name: lab-guide-page
description: Write one task page of the Hands-on 2.2 lab guide (LaTeX, docs/lab_guide) in the fixed layout, with snippets and expected outputs copied from the real code and real runs. Use after a gap is cut (skill cut-gap) or when the code behind a page changes.
---

# Write a lab-guide task page

Done for real first with B0 (conv_acc card) and B1 (29 Dec 2026). The user wants it **not verbose**:
one page per task, short sentences, no repetition of what the TODO comment already says.

## Files
- `docs/lab_guide/lab_guide.tex`: document; `\input{partX/<id>}` per task, in order.
- `docs/lab_guide/labguide.sty`: layout. Do not restyle per page.
- `docs/lab_guide/part{A,B}/<id>.tex`: one file per task (lowercase id, e.g. `partB/b1.tex`).
- Build: `make lab-guide` → `build/lab_guide/lab_guide.pdf` (latexmk; log in build/logs/lab-guide.log).

## Page layout (always this order)
```latex
% <id>. Snippet: <file> on main (lines a-b, shortened). Expected outputs: <commands, date, cycles>.
\task{B1}{Title}{match\_target/conv\_acc/patterns.py}{10 min}   % file empty for read/run-only pages
\Goal        one or two sentences
\Background  3-5 lines + at most one small figure (TikZ), refer to other pages with \tref{B0}
\Fill        one sentence + \begin{pycode}...\end{pycode} (or term for C/shell): the TODO block as on main
\Hints       2-3 bullets: API traps, how to inspect (e.g. print(a))
\Expected    what the run shows (\begin{term}, real lines, "..." for cuts)
\TaskCheck   make check-<id>: failing then passing output in ONE term box
```
(`\Check` is taken by fontawesome5: the macro is `\TaskCheck`.)

## Content rules
- Snippets: copy from the file on `main` (`grep -n "TODO(<id>)" -B12 -A10 <file>`), shorten with `...`,
  never paraphrase code. Never show the solution.
- Outputs: copy from real runs (`make check-<id>` on main and after `make checkpoint-<next>`, the UART of
  `make match-run ...`). Write the source and date in the page's first comment line.
- Numbers (cycles, sizes) must match docs/results.md.

## LaTeX traps met
- `_` inside `\texttt{}` must be `\_` (not inside pycode/term listings).
- Non-ASCII in listings needs a `literate` entry in labguide.sty (✅ ❌ → × § are mapped).
- tcolorbox listings do not break across pages: if a page spills, tighten text, merge boxes; do not shrink fonts.
- Wrap a centred figure as `\par{\centering ... \par}` (without the leading `\par` the paragraph above is centred).

## Verify
1. `make lab-guide` ✅ and no `Overfull`/`undefined` in `build/lab_guide/lab_guide.log`.
2. Render and look: `pdftoppm -r 70 -png -f <p> -l <p> build/lab_guide/lab_guide.pdf <scratchpad>/lg`,
   then read the PNG: one page per task, nothing spilling, references show §<id>.
