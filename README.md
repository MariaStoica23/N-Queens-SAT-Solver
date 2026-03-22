# N-Queens SAT Solver

A C++ application that solves the N-Queens problem using a SAT solver, following the classic **ENCODE -> SOLVE -> DECODE -> VERIFY** pipeline. The project is available in two interfaces: a command-line interface (CLI) and a graphical interface (GUI) built with Qt 6.

The core idea: any combinatorial problem that can be translated into a Boolean formula in CNF (Conjunctive Normal Form) can be solved using a SAT solver. This project encodes the N-Queens problem as a CNF formula in DIMACS format, feeds it to MiniSat, and decodes the result back into a chessboard.

---

## Project Structure

```
N-Queens-SAT-Solver/
├── N-Queens/                # Static library — problem logic
│   ├── SatTypes.h           # Common types (CNF, Model, Board)
│   ├── Encoder.h/.cpp       # N-Queens → CNF encoding
│   ├── DimacsWriter.h/.cpp  # CNF → DIMACS file export
│   ├── SATSolver.h/.cpp     # MiniSat integration
│   ├── Decoder.h/.cpp       # Model → Board decoding
│   └── CNFVerifier.h/.cpp   # Model verification
├── CLI/                     # Console interface
│   └── Source.cpp
├── GUI/                     # Qt 6 graphical interface
│   ├── MainWindow.h/.cpp
│   └── BoardWidget.h/.cpp   # Custom QPainter chessboard widget
├── third_party/
│   └── minisat.exe          # MiniSat SAT solver binary
└── N-Queens.sln             # Visual Studio 2022 solution
```

---

## Prerequisites & Installation

### Requirements

- **Visual Studio 2022** with the **Desktop development with C++** workload
- **Qt 6.9.0** with the MSVC 2022 64-bit component
- **Qt Visual Studio Tools** extension

### Installing Qt

1. Download the Qt installer from https://www.qt.io/download
2. During installation, select **Qt 6.9.0 → MSVC 2022 64-bit**
3. Complete the installation

### Installing Qt Visual Studio Tools

1. In Visual Studio, go to **Extensions → Manage Extensions**
2. Search for **Qt Visual Studio Tools** and install it
3. Restart Visual Studio
4. Go to **Extensions → Qt VS Tools → Qt Versions**
5. Add the path to your Qt MSVC installation (e.g. `C:\Qt\6.9.0\msvc2022_64`)

### Building the project

1. Clone the repository:
```bash
git clone https://github.com/your-username/N-Queens-SAT-Solver.git
```
2. Open `N-Queens.sln` in Visual Studio 2022
3. Set the build configuration to **Debug x64** or **Release x64**
4. Build the solution: **Build → Build Solution** (`Ctrl+Shift+B`)

> `minisat.exe` is included in the `third_party/` folder and is automatically copied to the output directory by a post-build event - no additional setup required.

---

## How to Run

### CLI Version

Run the **CLI** project from Visual Studio or execute `CLI.exe` directly from the output directory.

```
       === N-Queens SAT Solver ===

Enter the number of queens: 4

------------------------------------------
ENCODE
------------------------------------------
Generating CNF... OK
  Variables : 16
  Clauses   : 84
Writing DIMACS file... OK -> nqueens_4.cnf

------------------------------------------
SOLVE
------------------------------------------
Running SAT solver... OK
Result: SAT
Model:  -1  -2   3  -4   5  -6  -7  -8  -9 -10 -11  12 -13  14 -15 -16

------------------------------------------
DECODE
------------------------------------------
  Variable  3  -> Queen at (row 1, col 3)
  Variable  5  -> Queen at (row 2, col 1)
  Variable 12  -> Queen at (row 3, col 4)
  Variable 14  -> Queen at (row 4, col 2)

------------------------------------------
VERIFY
------------------------------------------
Checking model against CNF... OK
Board (N=4):
+---+---+---+---+
|   |   | Q |   |
+---+---+---+---+
| Q |   |   |   |
+---+---+---+---+
|   |   |   | Q |
+---+---+---+---+
|   | Q |   |   |
+---+---+---+---+
==========================================

Press Enter to test for another number of queens...
```

### GUI Version

Run the **GUI** project from Visual Studio or execute `GUI.exe` directly from the output directory.

1. Enter the number of queens `N` in the spin box
2. Click **Solve** - the application automatically runs the full pipeline
3. The chessboard is displayed on the left, and the ENCODE/SOLVE/DECODE/VERIFY details appear on the right panel
4. Click **Open DIMACS** to inspect the generated `.cnf` file

<img src="assets/GUI_demo.gif" width="500" alt="GUI demo"/>

---

## Architecture

The project is split into three layers, with a clean separation between logic and interface.
 
- **N-Queens** - a static library containing all the problem logic (encoding, solving, decoding, verification), shared by both interfaces
- **CLI** - a console interface that displays the full ENCODE → SOLVE → DECODE → VERIFY pipeline step by step in the terminal
- **GUI** - a Qt 6 graphical interface that displays the chessboard visually and shows the pipeline details in a side panel

### Pipeline

```
[Encoder] -> DIMACS file -> [MiniSat] -> Model -> [CNFVerifier] -> [Decoder] -> Board
```

### CNF Encoding

Each cell `(r, c)` on the N×N board is mapped to a Boolean variable with id `(r * N) + c + 1`. The following constraints are encoded as CNF clauses:

- **At least one queen per row** - one clause of N literals per row
- **At most one queen per row** - one clause per pair of cells in the same row
- **At least one queen per column** - one clause of N literals per column
- **At most one queen per column** - one clause per pair of cells in the same column
- **At most one queen per diagonal** - one clause per pair of cells sharing a diagonal

### SAT Solver

[MiniSat 2.2.0](http://minisat.se) is used as the SAT solver. It accepts the DIMACS CNF file and returns a model (variable assignment) if the formula is satisfiable, or UNSAT otherwise. The solver is invoked as a subprocess via `system()`.

### Verification

The model returned by MiniSat is independently verified by `CNFVerifier` - every clause in the CNF is checked to ensure at least one literal is satisfied by the model. This ensures correctness regardless of solver behavior.

---

## Author

> Project developed by Stoica Anna Maria.
