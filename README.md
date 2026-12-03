# Mechanical Turtle — C++ OOP

An interactive Windows terminal **Mechanical Turtle** graphics simulator built with C++ Object-Oriented Programming, using strictly C-strings (`char*` / `const char*`) and `int` (`1` / `0`) with **no `std::string` and no `bool`**.

---

## Progress & Stages

| Stage | GitHub Snapshot | Focus |
|---|---|---|
| **Stage 1** | [View `stage-1`](https://github.com/mohamedyasser8118/MechanicalTurtle/tree/stage-1) | Procedural `Mechanical_Turtle.cpp` (50×50 array & text command loop) |
| **Stage 2** | [View `stage-2`](https://github.com/mohamedyasser8118/MechanicalTurtle/tree/stage-2) | OOP `Floor` + `Turtle` classes, bounds & pen-up bug fixes, live interactive terminal canvas |

---

## Project Structure

- `Floor.h` / `Floor.cpp` — Encapsulated 2D drawing grid (`40×80` active canvas, max `100×100`) with bounds checking
- `Turtle.h` / `Turtle.cpp` — `Turtle` class managing position, direction (`>`, `v`, `<`, `^`), pen state (`UP`/`DOWN`), brush (`*`, `#`, `@`, `+`), and safe step movement
- `main.cpp` — Flicker-free live terminal canvas + classic command prompt + `<cassert>` unit tests (`--test`)
- `.gitignore` — Excludes compiled binaries (`*.exe`, `*.o`, `*.out`) and `.vscode/`

---

## Improvements Over Stage 1
- **Fixed out-of-bounds crash:** `Turtle::moveForward` stops safely at floor boundaries instead of writing past array limits.
- **Fixed pen-up erasing bug:** Moving with the pen **UP** no longer overwrites existing `*` marks on the floor.
- **Live Interactive Terminal Canvas:** Draw in real time using `Arrow Keys` / `WASD`, toggle pen with `P` / `Space`, cycle brushes with `B`, turn with `Q`/`E`, or press `M` for classic `5 <n>` commands.

---

## How to Build & Run

```powershell
g++ -Wall -Wextra main.cpp Floor.cpp Turtle.cpp -o main.exe
.\main.exe
```

To run the automated `<cassert>` unit tests directly:

```powershell
.\main.exe --test
```
