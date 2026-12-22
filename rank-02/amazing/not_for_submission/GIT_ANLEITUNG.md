# Git Anleitung – Amazing (42 Berlin)

Kurzer Leitfaden für unsere Zusammenarbeit im Team. Kein Gitflow, keine komplizierten Branch-Hierarchien – nur das Nötigste für ein Zweier-Team.

## Setup

```bash
git clone <repo-url>
```
Lädt das Repo einmal runter (macht jeder einmal am Anfang).

## Branches

```bash
git checkout -b feature/name
```
Erstellt einen **neuen Branch** und wechselt gleich dahin. Das `-b` steht für "branch" (neu erstellen). Nutzen, wenn eine neue Aufgabe angefangen wird.

```bash
git checkout feature/name
```
Wechselt zu einem **bestehenden** Branch (ohne `-b`, da er schon existiert).

```bash
git branch -a
```
Zeigt **alle Branches** an (lokal + remote), damit man sieht, was der andere schon angelegt hat.

## Alltag

```bash
git status
```
Zeigt, welche Dateien geändert wurden. Vor jedem Commit checken.

```bash
git add .
```
Markiert alle geänderten Dateien zum Committen ("staging").

```bash
git commit -m "text"
```
Speichert die gestagten Änderungen als Snapshot mit Beschreibung.

```bash
git push origin feature/name
```
Lädt den Branch aufs GitHub-Repo hoch, damit der andere ihn sehen kann.

```bash
git pull origin main
```
Holt die neuesten Änderungen von `main` in den aktuellen Branch – wichtig vor dem Mergen, um Konflikte früh zu sehen.

## Zusammenführen

```bash
git checkout main
git merge feature/name
```
Wechselt zu `main` und fügt die Änderungen aus `feature/name` dort ein.

```bash
git log --oneline --graph --all
```
Zeigt die Branch-Historie visuell, gut um zu sehen, wer was wann gemacht hat.

---

## Die 5 wichtigsten Regeln

1. **Nie direkt auf `main` pushen**
   Jeder arbeitet nur auf seinem eigenen Branch. `main` bleibt immer der stabile, funktionierende Stand.

2. **Ein Branch pro Aufgabe**
   Nicht "Philip-Branch" und "Mate-Branch", sondern `feature/parsing`, `feature/login` usw. So ist klar, was gerade dran ist – auch fürs Eval nützlich.

3. **Vor dem Start immer aktuellen `main` holen**
   ```bash
   git checkout main
   git pull origin main
   git checkout -b feature/xyz
   ```
   Sonst baut man auf altem Stand auf und es gibt später mehr Konflikte.

4. **Kleine, häufige Commits mit klarer Message**
   Lieber 10 kleine Commits als 1 riesiger am Ende. Erleichtert Debugging enorm, wenn was kaputt geht.

5. **Vor dem Mergen: kurz Bescheid geben**
   Bevor ein Branch in `main` gemergt wird, kurz dem anderen sagen. Vermeidet, dass man sich gegenseitig überschreibt oder unbemerkt Konflikte entstehen.

### Bonus-Regel

**Nie an denselben Dateien gleichzeitig arbeiten** – wenn beide dieselbe Datei anfassen müssen, kurz absprechen, wer zuerst pusht.
