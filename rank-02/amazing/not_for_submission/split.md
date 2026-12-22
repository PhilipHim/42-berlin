# A-Maze-ing — Two-Person Work Split

Split by **architectural seam**, not by feature count. The seam the subject hands you for free is:

> **Engine** (`mazegen`, the reusable pip-installable module) ⟷ **Application** (`a_maze_ing.py`, config + display + interaction)

The subject *requires* that seam anyway (Chapter VI: standalone importable module, packaged separately). So the split you need for parallel remote work is the same split the grader checks. Use it.

| | **Person A — Engine owner** | **Person B — Application owner** |
|---|---|---|
| Owns | `src/mazegen/**`, `pyproject.toml`, `LICENSE.md` | `a_maze_ing.py`, `app/**`, `config.txt`, `Makefile`, `.gitignore` |
| Nature of work | Algorithmic depth, few files, hard problems | Breadth, many small surfaces, lots of eval questions |
| Grades directly | "Maze generation", "Reusable module" | "Display", "Interactive menu", "Configuration file", "Error management", "Output file" |

Roughly even effort. A has fewer, harder problems; B has more, shallower ones with more eval questions attached.

---

## 0. Day-0 pair session (2–3 h, together, before anyone writes real code)

Do not skip this. Everything below depends on it.

**Outputs of the session, all pushed to `main` in one commit:**

1. Full repo skeleton — every file that will ever exist, stubbed.
2. `INTERFACE.md` — the frozen contract (below).
3. A **stub generator** from A that returns a hardcoded 5×5 grid, so B can build and test the entire application layer before a single real algorithm exists. This is the thing that makes remote parallel work actually possible.
4. Branch conventions and file ownership agreed out loud.

### Repo layout with owners

```
.
├── a_maze_ing.py              B    (name is mandatory, must be at root)
├── config.txt                 B    (default config, mandatory in repo)
├── Makefile                   B
├── .gitignore                 B
├── README.md                  assembled at CP5, see §6
├── LICENSE.md                 A
├── INTERFACE.md               frozen day 0, changes need both of you
├── pyproject.toml             A
├── mazegen-1.0.0-py3-none-any.whl   A  (build artifact, MUST be committed at root)
├── src/
│   └── mazegen/
│       ├── __init__.py        A
│       ├── errors.py          A    (frozen day 0 — B imports these)
│       └── generator.py       A    (carve, 42, braid, 3x3, solve; no split files)
├── app/
│   ├── config.py              B
│   ├── output.py              B
│   └── render.py              B
├── docs/
│   ├── readme_engine.md       A
│   └── readme_app.md          B
└── tools/
    └── maze_analyzer.py       provided on intra — commit it, it is your ground truth
```

`a_maze_ing.py` stays thin: parse args → build config → instantiate `MazeGenerator` → write output → hand to renderer. If it grows past ~80 lines, push logic into `app/`.

---

## 1. The frozen contract (`INTERFACE.md`)

```python
# Wall encoding — matches the output file spec exactly.
# bit 0 = N (1), bit 1 = E (2), bit 2 = S (4), bit 3 = W (8)
# Bit SET = wall CLOSED.

class MazeGenerator:
    def __init__(
        self,
        width: int,
        height: int,
        entry: tuple[int, int],
        exit: tuple[int, int],
        perfect: bool = False,
        seed: int | None = None,
        algorithm: str = "backtracker",
    ) -> None: ...

    def generate(self) -> None: ...

    @property
    def grid(self) -> list[list[int]]: ...        # grid[y][x] -> 0..15

    @property
    def pattern_cells(self) -> frozenset[tuple[int, int]]: ...   # the "42" cells

    @property
    def has_pattern(self) -> bool: ...            # False if maze too small

    def solve(self) -> list[str]: ...             # ["E", "S", "E", ...]

    def to_rows(self) -> list[str]: ...           # HEIGHT strings of WIDTH hex chars
```

```python
# mazegen/errors.py  — frozen day 0
class MazegenError(Exception): ...
class InvalidDimensionError(MazegenError): ...
class InvalidCoordinateError(MazegenError): ...
class ImpossibleMazeError(MazegenError): ...
class NoSolutionError(MazegenError): ...
```

**Two contract rules that are non-negotiable:**

- **B never reimplements BFS.** The path written to the output file and the path drawn on screen both come from the same `solve()` call. The eval sheet explicitly cross-checks the file's path string against the visual — this rule makes that check free.
- **Every exception the app can see is a `MazegenError` subclass.** B catches `MazegenError` at the top level and prints a clean message. Nothing else may escape. A single traceback during defence = grade 0 via the crash flag.

Changing this contract requires a message to the other person before you push. Everything else is yours to refactor freely.

---

## 2. Person A — Engine backlog (in order)

| # | Task | Notes |
|---|---|---|
| **A1** | Skeleton, `errors.py`, stub generator | Day 0. Unblocks B. Ship it before anything else. |
| **A2** | Grid + wall-coherence invariant + `to_rows()` + seeded RNG | Make setting a wall *always* set the neighbour's opposite wall. Enforce it in one place. This kills the "coherence" eval failure permanently. |
| **A3** | Perfect maze: iterative recursive-backtracker | Use an explicit stack, not recursion — a 200×200 maze will blow the recursion limit at defence. |
| **A4** | `solve()`: BFS → direction letters | Shortest path is required, so BFS not DFS. |
| **A5** | "42" pattern | Fully-closed cells forming the glyph. Must not overlap entry, exit, the four corners, or the centre; must not disconnect the rest of the grid. If the maze is too small: `has_pattern = False` and the app prints the console message. |
| **A6** | Pac-Man mode (`PERFECT=False`, the default) | Braid the perfect maze: remove walls at dead-ends. Then force the 4 corners + centre open. Must yield **≥2 independent routes** — a perfect maze with one wall removed is explicitly rejected by the subject. |
| **A7** | **The 3×3 constraint** | ⚠️ The hardest part of the project. Braiding removes walls; removing walls creates open areas. After every candidate removal, check no 3×3 block of cells has all internal walls open. Be ready to explain the check verbally — the eval sheet asks "how was this implemented or verified". |
| **A8** | Parameter validation | entry == exit, out of bounds, negative, zero, 1×N degenerate grids, entry/exit not reachable. Raise typed errors, never print. |
| **A9** | Packaging | `pyproject.toml` (src-layout), `python -m build`, commit the `.whl` at root. `LICENSE.md`: **MIT** is the sensible pick — permissive, one page, explicitly allows the later Pac-Man project to reuse and redistribute. Be ready to justify the choice; that's the pedagogical point. |
| **A10** | *Bonus:* second algorithm (Prim or Kruskal) | Cheap, because `algorithm=` is already in the contract. Best effort-to-bonus ratio available. |
| **A11** | `docs/readme_engine.md` | Instantiate + example, custom params, accessing structure and solution. |

---

## 3. Person B — Application backlog (in order)

| # | Task | Notes |
|---|---|---|
| **B1** | Config parser | `KEY=VALUE`, `#` comments, lowercase keys accepted, whitespace tolerant. Build directly against the eval's five sabotage cases: missing mandatory key / line without `=` / letters instead of numbers / bad boolean for `PERFECT` / malformed tuple for `ENTRY`\|`EXIT`. One clear message per case, exit code 1, zero tracebacks. |
| **B2** | CLI entry | Wrong argc, file not found, permission denied, path is a directory. Same discipline. |
| **B3** | Output writer | `HEIGHT` lines × `WIDTH` hex chars, blank line, entry tuple, exit tuple, path string. Every line ends `\n`. Use a context manager. Validate against `maze_analyzer.py` the day you write it, not later. |
| **B4** | ASCII renderer | Do ASCII first — portable, demo-able over a screen share, satisfies the mandatory requirement fully. Must visibly distinguish walls, entry, exit, solution path, and the "42" cells. |
| **B5** | Interactive menu | Regenerate / show-hide path / change wall colours / quit. Must survive garbage input, empty input, `Ctrl-D` (EOF), `Ctrl-C`. The eval treats any uncontrolled termination as a 0. |
| **B6** | Colour handling | ANSI palette rotation. Optional separate colour for the "42" pattern (uses `pattern_cells` from the contract). |
| **B7** | `Makefile` + `.gitignore` | Rules: `install`, `run`, `debug` (pdb), `clean`, `lint` (exact flag string from §III.2), `lint-strict`. ⚠️ Make sure `.gitignore` does **not** exclude `dist/` in a way that drops the required `mazegen-*.whl` from the repo root. |
| **B8** | Defence rehearsal harness | A script that runs the 5 sabotage configs, generates both `PERFECT` modes, and pipes each output through `maze_analyzer.py`. Run it before every push to `main`. This is the single highest-value item on either list. |
| **B9** | `docs/readme_app.md` | Config format, instructions, tools. |
| **B10** | *Bonus:* MLX display or generation animation | Only after B1–B9 are green. MLX is a real time sink and awkward to demo remotely. |

---

## 4. Integration checkpoints

| CP | When | Gate |
|---|---|---|
| **CP1** | End of day 0 | Stub engine + app skeleton on `main`; `make run` prints a fake maze and shows the menu. |
| **CP2** | ~40% | Real perfect maze + solver wired in. Output file passes `maze_analyzer.py` in perfect mode. Path in file matches path on screen. |
| **CP3** | ~70% | Pac-Man mode + "42" pattern done. **Both** modes pass the analyzer. Renderer displays everything. Freeze features here. |
| **CP4** | ~85% | Build the wheel in a clean venv, install it in a *second* venv, run `a_maze_ing.py` against the installed package. Do this early — it is a full eval question and it breaks the first time, always. |
| **CP5** | Final | README assembled. Then **mock defence**: each of you grades the other using the actual scale sheet, top to bottom, including the sabotage edits. |

---

## 5. Git rules

- `main` is protected. No direct pushes.
- One branch per backlog item: `engine/a3-backtracker`, `app/b1-config-parser`.
- Every PR is reviewed by the other person. This is not ceremony — the scale sheet has a **"Can't support / explain code"** flag that applies to the *team*. You will be asked about your partner's code.
- **Never edit a file you don't own.** Need a change in their file? Message them. This is the entire anti-clash mechanism.
- Rebase on `main` before opening a PR.
- Log every AI use in `docs/` as you go: one line, what task, which file. Reconstructing this at the end is miserable and the eval asks for specifics.

---

## 6. README assembly (the real conflict magnet)

Both of you write into separate `docs/` fragments during development. Assemble once at CP5, one person driving the keyboard, both present.

| Section | Author |
|---|---|
| Italicised first line, Description, Instructions | B |
| Complete config file structure and format | B |
| Chosen algorithm + **why** | A |
| Reusable module short documentation | A |
| What part of the code is reusable, and how | A |
| Resources + AI usage (which tasks, which parts) | both, appended continuously |
| Team roles, planning and how it evolved, what worked / what to improve, tools used | written together at CP5 |

Missing any single required README element = grade 0. Check it against the eval sheet line by line before you finish.

---

## 7. Risk register

| Risk | Owner | Mitigation |
|---|---|---|
| 3×3 open-area rule fights braiding (A7) | A | Budget real time here. Validate constraint *inside* the removal loop, not as a post-pass. |
| "42" pattern disconnects cells or lands on centre/corners | A | Place the pattern before braiding; re-verify connectivity after. |
| Path in output file ≠ path on screen | both | Single `solve()` source. Verified at CP2. |
| Wheel rebuild fails live at defence | A | CP4, in clean venvs, twice. |
| A traceback escapes during error-management questions | B | Top-level `except MazegenError` + `except Exception` safety net with a clean message. B8 harness. |
| mypy `--strict` retrofitted at the end | both | Type hints from the first line of code. `make lint` in CI or as a pre-push habit. |

---

## 8. If you want to rebalance

At CP3 the shapes of the two workloads diverge: A's remaining work is bonus algorithms, B's is polish and rehearsal. Reasonable swap at that point — A takes over the defence harness and README assembly, B takes the animation bonus. Decide at CP3, not before.