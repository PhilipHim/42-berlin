# A1–A11 — Erklärung für Person A (Engine)

Ganz einfach erklärt: was in jedem Schritt passiert, ob dabei ein echtes Labyrinth **gebaut** oder nur **gelöst** wird, und was du in der Eval dazu sagen kannst.

Alles Wichtige für die Eval steht auch auf Englisch im Root-`README.md` unter **Maze generation (eval answers)** und **Rebuild the package**. Dieses Blatt ist deine deutschsprachige Defence-Hilfe.

> Alle Engine-Logik liegt in `src/mazegen/generator.py` (plus `errors.py`). Die leeren Day-0-Hülsen `constraints.py` / `pattern42.py` / `solver.py` gibt es nicht mehr. Wenn jemand fragt „wo ist der Solver?“: in `generator.py` → Methode `solve()`.

---

## A1 — baut NICHTS Echtes. Das ist nur der leere Rahmen.

Stell dir vor, bevor du überhaupt anfängst, ein Haus zu bauen, stellst du erstmal ein Modellhaus aus Pappe hin – nur damit dein Teammate (Person B) schon mal die Möbel, die Beleuchtung, die Türklingel usw. planen kann, ohne auf das echte Haus zu warten.

Genau das ist A1. Konkret drei Dinge:

1. **Die Dateien und Ordner anlegen** – `src/mazegen/generator.py`, `errors.py` usw. existieren schon, aber sind am Anfang noch fast leer. Nur das Grundgerüst.
2. **Die Fehlernamen festlegen** (`errors.py`) – also die "Schilder", die später zeigen, was schiefgehen kann: `InvalidDimensionError`, `NoSolutionError` usw. Es passiert an dieser Stelle noch nichts Schlimmes, wir legen nur die *Namen* fest, damit B weiß: "wenn was kaputtgeht, kriege ich eine von diesen Fehlerarten, nie irgendeinen wilden Absturz."
3. **Ein Fake-Labyrinth** – `generate()` gab am Anfang einfach ein hartkodiertes 5×5-Gitter zurück. Es sah aus wie ein Labyrinth, war aber immer dasselbe.

**Warum brauchen wir das?** Weil B nicht warten kann, bis dein echter Algorithmus (A3) fertig ist. B braucht sofort etwas mit denselben Funktionsnamen (`generate`, `grid`, `solve`, …), damit Config, Anzeige und Menü parallel entstehen können. Später ersetzt du nur die Fake-Daten durch echten Code. Die Schnittstelle bleibt gleich (`INTERFACE.md`).

> **A1 = Attrappe, damit beide gleichzeitig arbeiten können.**

| Schritt | Baut es was Echtes? | Löst es was? |
| ------- | ------------------- | ------------ |
| A1      | Nein – nur Fake     | Nein         |

---

## A2 — baut noch NICHTS. Das ist nur das Regelwerk.

A2 ist nicht das Bauen selbst. A2 legt fest, *wie* du später überhaupt bauen darfst.

Konkret drei Dinge:

1. **Wie speichere ich eine Wand?** Jede Zelle ist eine Zahl `0..15`. Bit gesetzt = Wand **zu**. Am Anfang ist jede Zelle `15` = alle vier Wände zu (`ALL_WALLS`).
2. **Wie mache ich eine Tür auf, ohne Fehler?** `_open_wall`: wenn bei Zelle A die Ost-Wand aufgeht, muss bei Zelle B (rechts) automatisch die West-Wand aufgehen. Eine Tür nur von einer Seite = kaputt (Eval: Wall coherence).
3. **Wie schreibe ich das in eine Datei?** `to_rows()` wandelt die Zahlen in Hex-Zeichen um (Subject IV.5).

**Warum?** A3 benutzt genau diese Werkzeuge. Ohne A2 hätte der Backtracker keine sichere Methode, Türen zu öffnen.

> **A2 = Werkzeugkiste. Noch kein Labyrinth.**

**Eval-Satz:** „Shared walls always match, because `_open_wall` clears both sides. Outer border has no neighbour, so those walls stay closed.“

---

## A3 — HIER wird zum ersten Mal wirklich gebaut

Jetzt entsteht das Labyrinth: **iterativer Recursive Backtracker** (`_carve`).

- Du stehst am Eingang.
- Welche Nachbarn sind noch nie besucht?
- Zufällig einen wählen, Wand einreißen (`_open_wall`), hineingehen.
- Sackgasse? Auf dem Stack einen Schritt zurück.
- Bis alles besucht ist.

Wichtig: **expliziter Stack**, keine echte Python-Rekursion. Bei 200×200 in der Defence würde Rekursion mit `RecursionError` sterben. Eine Liste als Stack nicht.

Danach ist das Maze *perfect*: genau ein Weg zwischen zwei Korridor-Zellen, keine Loops.

> **A3 = Bauen. Hier entsteht das Labyrinth.**

**Videos:** https://www.youtube.com/watch?v=KWeeTMwFA9Y  
**Artikel:** https://weblog.jamisbuck.org/2010/12/27/maze-generation-recursive-backtracking

---

## A4 — baut nichts mehr, das LÖST das fertige Labyrinth

`solve()`: **BFS**, nicht DFS.

- Vom Eingang wellenförmig ausbreiten (`deque` + `popleft`).
- Erste Welle, die den Ausgang trifft = kürzester Weg.
- Ergebnis: Liste wie `["E", "E", "S"]`.

Die App darf BFS **nicht** nochmal selbst bauen. Ein `solve()`-Aufruf füttert Datei *und* Bildschirm. Sonst können die beiden auseinanderlaufen (Eval prüft das).

> **A4 = Lösen, nicht bauen.**

**Videos:** https://www.youtube.com/watch?v=xlVX7dXLS64 und https://www.youtube.com/watch?v=5MwMPklN6PA

---

## A5 — baut zusätzliche feste Wände, BEVOR A3 losläuft

Die „42“: ein Stempel aus **vollständig geschlossenen** Zellen (7×5 Glyph).

Ablauf in `generate()`:

1. Grid initialisieren (alles zu)
2. **`_place_pattern()`** – 42 setzen oder weglassen
3. **`_carve()`** – Backtracker; Pattern-Zellen sind schon `visited`, also läuft er drumherum

Regeln für die Platzierung:

- Nicht auf Entry, Exit, Ecken.
- Mindestens **eine** Mittelzelle bleibt Korridor (Pac-Man-Start; Analyzer-Regel). Bei gerader Größe ist die „Mitte“ ein 2×2; eine offene Zelle davon reicht, damit die 42 trotzdem mittig sitzen kann.
- Rest des Labyrinths muss verbunden bleiben (`_remainder_connected`).
- Zu klein / kein gültiger Offset → `has_pattern = False`. Engine **druckt nie**. App druckt `[PATTERN_ERROR]` und macht weiter (Exit 0).

> **A5 = vorher versiegeln. Kein Lösen, kein normales Bauen.**

**Eval-Satz:** „Fully closed cells forming a 42. Too small: omit and terminal message from the app.“

---

## A6 — Pac-Man-Modus (`PERFECT=false`)

Default im Subject. Start ist immer dasselbe perfect Maze aus A3/A5. Dann:

1. **`_braid()`** – Sackgassen öffnen, damit Loops entstehen (≥2 unabhängige Routen). Ein perfect Maze mit *einer* Wand weniger reicht dem Subject **nicht**.
2. **`_open_key_cells()`** – vier Ecken + Mitte bekommen möglichst einen zweiten Ausgang (Ghost-Spawns / Pac-Man-Start).

Ein paar echte Dead-Ends sind erlaubt. Null echte Dead-Ends = Bonus (Analyzer: `--max-dead-ends 0`).

Bei `PERFECT=true` stoppen wir nach dem Carve. Kein Braid.

> **A6 = nach dem Bauen extra Türen aufmachen, damit es wie ein Pac-Man-Brett aussieht.**

**Eval-Check:**

```bash
python3 tools/maze_analyzer.py maze.txt
```

- `PERFECT=true` → Verdict **PERFECT maze**
- `PERFECT=false` → Verdict **Pac-Man-USABLE**

---

## A7 — die 3×3-Regel (Eval fragt explizit „how implemented or verified“)

Korridore dürfen 2 Zellen breit sein. Ein **3×3-Block ohne innere Wände** ist verboten.

Das ist **kein** Cleanup am Ende. Der Check sitzt **im Öffnen**:

`_try_open` → `_creates_open_3x3`:

1. Alte Zellenwerte merken
2. Wand probeweise öffnen (beide Seiten)
3. `_has_open_3x3` / `_block_is_open_3x3` prüfen
4. Zellen wiederherstellen
5. Wenn bad: ablehnen. Sonst wirklich öffnen.

`_block_is_open_3x3` schaut nur auf **innere** Ost- und Süd-Wände des Fensters.

Läuft bei jedem Extra-Öffnen in A6 (`_braid`, `_open_key_cells`). Der perfect Carve erzeugt kein 3×3-Hall, weil er nur in *unbesuchte* Zellen bricht.

> **A7 = vor dem Öffnen prüfen, nicht hinterher aufräumen.**

**Eval-Satz (Englisch, auswendig):**  
„We verify the 3x3 rule inside the removal loop: open, inspect every 3x3 window, restore. If any window would be fully open, we refuse that wall.“

---

## A8 — Parameter-Validierung

In `__init__` → `_validate()`, **bevor** irgendwas indexiert wird:

- width/height &lt; 2 (auch negativ, 1×N) → `InvalidDimensionError`
- entry == exit oder außerhalb → `InvalidCoordinateError`

Python würde `ENTRY=-1,0` sonst als letzte Zelle der Zeile lesen. Deshalb vorher ablehnen.

Engine **printed nie**. App fängt `MazegenError` und schreibt eine Zeile `[MAZE_ERROR]` + Exit 1.

> **A8 = kaputte Config am Eingang der Engine abfangen.**

---

## A9 — Packaging (LICENSE + Wheel)

Eval Basics: fehlt LICENSE oder `mazegen-*.whl` → **Note 0**.

1. **`LICENSE.md` = MIT** – erlaubt reuse und redistribute (späteres Pac-Man-Projekt). Kurze Seite, kein Copyleft.
2. **`pyproject.toml`** – Name `mazegen`, Version `1.0.0`, Code unter `src/`.
3. **`mazegen-1.0.0-py3-none-any.whl` im Repo-Root** (nicht nur in `dist/`; `dist/` ist gitignored).

**Warum zwei venvs in der Eval?**  
Ein venv baut das Wheel neu. Ein *zweites* installiert **nur** das Wheel (`pip install ./mazegen-….whl`), nicht `pip install -e .`. Dann `a_maze_ing.py` starten. So beweist man: die Engine kommt aus dem Paket, nicht zufällig aus `src/` auf dem `PYTHONPATH`.

```bash
unset PYTHONPATH
python3 -c "import mazegen; print(mazegen.__file__)"
# muss .../site-packages/mazegen/... sein, NICHT .../src/mazegen/...
```

Alltag zum Entwickeln: ein `.venv` + `make install` reicht. Die zwei venvs sind nur der Eval-Trick.

Alles Schritt für Schritt im README: **Rebuild the package (eval, two virtualenvs)**.

> **A9 = aus dem Ordner ein pip-Paket machen + Lizenz, die Wiederverwendung erlaubt.**

---

## A10 — Bonus zweiter Algorithmus

Absichtlich **nicht** gemacht. `algorithm=` steht in der API, es gibt nur `"backtracker"`. Für die Pflichtnote egal. Bonus nur, wenn alles andere schon grün ist.

---

## A11 — Engine-Doku

- `docs/readme_engine.md` – Instantiate, Parameter, `grid` / `to_rows` / `solve`
- Root-`README.md` – gleiche Inhalte + Algorithmus + Why + Eval-Antworten + Team

Erste Zeile (muss exakt so kursiv sein):

`*This project has been created as part of the 42 curriculum by jakoch, jhimmero.*`

> **A11 = kurze Doku, damit jemand anderes `MazeGenerator` importieren kann.**

---

## Zusammenfassung A1–A11


| Schritt | Was passiert?                                      | Baut?              | Löst?        |
| ------- | -------------------------------------------------- | ------------------ | ------------ |
| A1      | Skelett, Errors, Fake-Grid                         | Nein (Fake)        | Nein         |
| A2      | `_open_wall`, Hex, Seed-RNG                        | Nein (Werkzeuge)   | Nein         |
| A3      | Backtracker auf dem Stack                          | **Ja**             | Nein         |
| A4      | BFS `solve()`                                      | Nein               | **Ja**       |
| A5      | 42-Stempel vor dem Carve                           | Nur versiegeln     | Nein         |
| A6      | Braid + Ecken/Mitte öffnen                         | Extra Öffnungen    | Nein         |
| A7      | 3×3-Check vor jedem Extra-Öffnen                   | Constraint         | Nein         |
| A8      | Maße/Koordinaten validieren                        | Nein               | Nein         |
| A9      | MIT + Wheel                                        | Nein (Packaging)   | Nein         |
| A10     | Zweiter Algo (Bonus)                               | bewusst weggelassen| —            |
| A11     | `docs/readme_engine.md` + README-Abschnitte        | Nein (Doku)        | Nein         |


Reihenfolge in `generate()` heute:

```
re-seed → init grid → place 42 → carve → (wenn nicht perfect: braid → open key cells)
```

---

## Was du in der Eval aus dem README / diesem Blatt ziehst

1. **3×3** → open, inspect, restore (`_creates_open_3x3`)
2. **42** → voll geschlossen, Mitte frei, zu klein = App-Meldung
3. **PERFECT vs Pac-Man** → Analyzer-Verdicts
4. **Seed** → gleicher Seed, gleiches Maze
5. **MIT** → reuse/distribute für Pac-Man-Projekt
6. **Zwei venvs** → Wheel wirklich installiert, `site-packages` prüfen
7. **Kein Print in der Engine** → nur `MazegenError`-Subklassen

---

## Weiterführende Links

**Erstellen (Recursive Backtracker), Live-Animation:**  
https://www.youtube.com/watch?v=KWeeTMwFA9Y

**Klassiker-Artikel (Bilder):**  
https://weblog.jamisbuck.org/2010/12/27/maze-generation-recursive-backtracking

**Wikipedia Pseudocode:**  
https://en.wikipedia.org/wiki/Maze_generation_algorithm#Recursive_backtracker

**BFS / kürzester Weg:**  
https://www.youtube.com/watch?v=xlVX7dXLS64  
https://www.youtube.com/watch?v=5MwMPklN6PA
