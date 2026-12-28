# Matrix-Project-CSE231s-2501426-
# Matrix & Complex Calculator (C++)

C++ Matrix and Complex-number CLI calculator. Presented to Prof. Dr. Bassem Abdallah as a final course project.

## Architecture Diagram
![Matrix Design Diagram](MatrixDesign.drawio.png)

## Project Structure
- `Complex.h` / `ComplexSource.cpp` — Complex number class and operations
- `Matrix.h` / `Matrix.cpp` — Matrix class, inversion, division, and operators
- `main.cpp` — CLI entry point and operator dispatch
- `MatrixDesign.drawio.png` — Exported class and function design diagram
- `tests/` (planned move for the standalone test mains below)
  - `test_InverseAndDivision.cpp` — Bulk tests for matrix inversion and division
  - `test_matrixops.cpp` — Matrix operator tests
  - `test_matrixMoF.cpp` — Matrix edge-case / member-function tests
  - `test_power_standalone.cpp` — Matrix exponentiation tests
  - `test_filo.cpp` — Additional matrix/flow test harness
  - `TestComplex.cpp` — Complex class tests

## Build & Run
Compile `main.cpp` separately from test harnesses so `main()` definitions do not conflict:

```powershell
# CLI submission build
g++ -std=c++17 main.cpp Matrix.cpp ComplexSource.cpp -o submission.exe

# Example single test harness (from tests/)
g++ -std=c++17 test_InverseAndDivision.cpp ../Matrix.cpp ../ComplexSource.cpp -o test_inv_div.exe
.\test_inv_div.exe
