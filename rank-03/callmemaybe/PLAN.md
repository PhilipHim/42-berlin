# Call Me Maybe – Plan (Subject v1.5)

Gespeichert, noch nicht umgesetzt. Stand: nur Subject, `llm_sdk`, Input-Dateien
und ein leerer `src`-Stub. Kein Decoder, kein Makefile, kein `pyproject.toml`.

## Was das Subject verlangt (der Kern)

- Eingabe: `data/input/functions_definition.json` (Funktionen mit typisierten
  Parametern) und `data/input/function_calling_tests.json` (Prompts)
- Ausgabe: `data/output/function_calling_results.json`, ein Array aus Objekten
  mit genau den Keys `prompt`, `name`, `parameters`
- Das LLM (`Qwen/Qwen3-0.6B` über `Small_LLM_Model`) muss die Funktion wählen.
  Keine if/else-Heuristik
- Pflicht ist Constrained Decoding: illegale Tokens bekommen den Logit `-inf`,
  Schema und Typen werden erzwungen. Nur Prompting zählt nicht
- Ziele: mindestens 90 % richtig, 100 % valides JSON, alle Prompts in unter
  5 Minuten, kein Absturz
- Python 3.10 oder neuer, flake8, mypy (Flags laut Subject), Docstrings,
  Type Hints, jede Klasse mit Pydantic, nur numpy, json und pydantic dazu
- Verboten: dspy, outlines, transformers oder torch direkt, private
  `llm_sdk`-Attribute (`_model`, `_tokenizer`)
- Start: `uv sync`, dann
  `uv run python -m src [--functions_definition F] [--input I] [--output O]`
- Inputs ändern sich beim Review: nichts hardcoden, kaputtes oder fehlendes
  JSON sauber abfangen

## Die zentrale Designidee

Das Modell schreibt nicht das JSON. Der Code schreibt das Gerüst, das Modell
entscheidet nur dort, wo es wirklich eine Wahl gibt:

1. Funktionsname: Das Modell darf nur Tokens wählen, die zu einem der erlaubten
   Namen passen (Präfix-Baum über die Token-IDs der Namen). Gibt es nur eine
   mögliche Fortsetzung, wird sie ohne Modellaufruf angehängt.
2. Keys und Satzzeichen (`{"a": `, `, "b": `, `}`): Die stehen im Schema fest.
   Ihre Token-IDs werden direkt angehängt, ohne das Modell zu fragen.
3. Werte: pro Typ ein kleiner Zustandsautomat auf Zeichenebene.
   - `number` / `integer`: `-?\d+(\.\d+)?`, Ende mit `,` oder `}`
   - `string`: beliebige Zeichen, JSON-Escapes geprüft (`\d` in Regex wird zu
     `\\d`), Ende mit `"`
   - `boolean`: nur `true` / `false`
4. Am Ende wird das erzeugte JSON geparst, mit Pydantic validiert und mit
   `json.dump` geschrieben. Zahlen werden zu `float` (wie im Beispiel `2.0`).

Warum so: `get_logits_from_input_ids` hat keinen Cache und rechnet jedes Mal
die ganze Sequenz neu. Jeder gesparte Modellaufruf ist direkt Geschwindigkeit.
Gleichzeitig ist ungültiges JSON durch die Konstruktion unmöglich.

Ablauf:

```
Prompt -> Prompt bauen -> Name (Trie-Maske) -> Gerüst (Keys fest)
       -> Wert (Typ-Automat) -> zurück zum Gerüst
       -> json.loads + Pydantic -> Ausgabedatei
```

Ein Decoding-Schritt:

1. Logits holen (Liste in Modellgröße, kann länger sein als die Vocab-Datei:
   fehlende IDs immer `-inf`)
2. Maske aus dem aktuellen Zustand bauen (numpy-Array, vorberechnete
   Token-Strings)
3. Argmax über die erlaubten Tokens (greedy, deterministisch)
4. Token anhängen, Zustand weiterschalten, wiederholen
5. Sicherheitsgrenze: max. Tokens pro Wert, damit nichts endlos läuft

## Vocab (wichtig für die Maske)

- `get_path_to_vocab_file()` liefert `vocab.json` (Token-String -> ID)
- Qwen nutzt Byte-Level-BPE: `Ġ` = Leerzeichen, `Ċ` = Zeilenumbruch. Die
  GPT-2-Tabelle `bytes_to_unicode` wird nachgebaut und jeder Token-String
  einmal beim Start in echten Text dekodiert
- Ergebnis: Liste `token_text[id]`, daraus vorberechnete Klassen (nur Ziffern,
  enthält `"`, enthält `\`, ...), damit die Maske pro Schritt schnell ist

## Prompt

Qwen3-Chat-Format von Hand, ohne Thinking:

- System: kurze Liste der Funktionen (Name, Beschreibung, Parameter mit Typ)
- User: der Prompt
- Assistant-Start mit leerem `<think>\n\n</think>\n\n`, dann beginnt das
  gezwungene JSON

Der Prompt hilft dem Modell bei der richtigen Wahl. Die Garantie für Format
und Typen kommt nur vom Decoder.

## Zielstruktur

```
callmemaybe/
  Makefile            install run debug clean lint lint-strict
  pyproject.toml      numpy, pydantic, llm-sdk als lokale Path-Dependency
  uv.lock
  README.md           Englisch, Pflichtabschnitte
  PLAN.md             dieser Plan
  .gitignore
  llm_sdk/            gegeben, unverändert
  data/input/         gegeben
  data/output/        nur lokal, nicht committen
  src/
    __init__.py
    __main__.py       Einstieg, fängt alle Fehler, Exit-Code
    cli.py            argparse, Defaults
    models.py         Pydantic: FunctionDef, ParamSpec, PromptItem, CallResult
    io_utils.py       JSON laden/schreiben mit klaren Fehlermeldungen
    vocab.py          vocab.json laden, Byte-Dekodierung, Token-Klassen
    prompt.py         Chat-Prompt bauen
    constraints.py    Zustandsautomaten: Name-Trie, number, string, boolean
    decoder.py        Schritt-Schleife: Logits, Maske, Argmax, Gerüst
    pipeline.py       alle Prompts -> Ergebnisse, Fortschritt, Zeit
```

`pyproject.toml` bindet das SDK so ein, dass `uv sync` reicht:

```toml
[tool.uv.sources]
llm-sdk = { path = "llm_sdk", editable = true }
```

## Schritte (je Schritt erst verstehen, dann bauen)

| Schritt | Was | Stand |
|--------|-----|--------|
| 0 | Wissen: Token, Logits, Argmax, Byte-Level-BPE, Constrained Decoding. Kein Code | offen |
| 1 | Skelett: `pyproject.toml`, `uv sync`, Makefile, `python -m src`, `make lint` grün | offen |
| 2 | Pydantic-Modelle und Laden der zwei Input-Dateien, klare Fehler | offen |
| 3 | CLI: `--functions_definition`, `--input`, `--output` mit Defaults | offen |
| 4 | SDK-Smoke-Test: encode, Logits, Vocab-Pfad, Längen vergleichen | offen |
| 5 | Vocab: Byte-Dekodierung, `token_text[id]`, Token-Klassen | offen |
| 6 | Chat-Prompt, einmal ohne Maske ansehen | offen |
| 7 | Funktionsname per Token-Trie-Maske | offen |
| 8 | Automaten number, integer, string, boolean, Unit-Tests ohne Modell | offen |
| 9 | Decoder komplett: Gerüst + Name + Werte, Parse, Pydantic | offen |
| 10 | Pipeline über alle Prompts, Datei schreiben | offen |
| 11 | Härten: Accuracy, Speed, Edge Cases, flake8, mypy | offen |
| 12 | README, Englisch, alle Pflichtabschnitte | offen |

Bonus (optional, erst nach bestandenem Mandatory): eigenen Encoder über Vocab
und Merges statt `encode`, Tests als pytest-Suite, Visualisierung der Masken
pro Schritt.

## Risiken, die früh geprüft werden

- Geschwindigkeit: ohne Cache wächst jeder Aufruf mit der Prompt-Länge. Deshalb
  kurzer Prompt, Gerüst ohne Modellaufrufe, Längengrenzen pro Wert
- Logits-Länge gegen Vocab-Größe: Spezial- und Füll-IDs immer maskieren
- Token, das über eine Grenze geht (z. B. `5,` oder `"}`): der Automat prüft
  das ganze Token Zeichen für Zeichen, der Rest nach dem Ende muss zum Gerüst
  passen oder das Token ist verboten
- Regex-Strings mit Backslash: Escape-Zustand im String-Automaten
- Erster Download des Modells (etwa 1,2 GB) dauert. Einmal vor dem Messen
  ausführen

## Abgabe-Check

- `src/`, `pyproject.toml`, `uv.lock`, `llm_sdk/`, `data/input/`, `README.md`,
  Makefile
- kein `data/output/` im Repo
- keine Lösung für die Beispiel-Prompts hardcoded
- eigenes Git-Repo anlegen (Codexion hat auch noch keins, separat)
