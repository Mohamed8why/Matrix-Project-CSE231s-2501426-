#include <iostream>
#include <sstream>
#include <string>
#include "../Matrix.h"
#include "../Complex.h"

using namespace std;

int passedCount = 0;
int failedCount = 0;

void check(const string& name, bool passed) {
cout << (passed ? "[PASS] " : "[FAIL] ") << name << '\n';
if (passed) passedCount++;
else failedCount++;
}

bool matchesDisplay(Matrix& actual, const string& expected) {
ostringstream captured;
streambuf* original = cout.rdbuf(captured.rdbuf());
actual.displayMatrix();
cout.rdbuf(original);
return captured.str() == expected;
}

int main() {
cout << "=== Matrix Inverse & Division Bulk Tests ===\n\n";

// --- 1. VALID INVERSE CASES ---
cout << "-- Valid Inverse --\n";
{
// Standard 2x2 real inverse: det = 10
Matrix A("[4 7;2 6]");
Matrix inv = A.Inverse();
check("2x2 real inverse isValid", inv.getIsValid());
check("2x2 real inverse value",
matchesDisplay(inv, "[0.6 -0.7;-0.2 0.4]\n"));
}
{
// Identity matrix inverse is itself
Matrix I("[1 0 0;0 1 0;0 0 1]");
Matrix inv = I.Inverse();
check("3x3 identity inverse",
inv.getIsValid() && matchesDisplay(inv, "[1 0 0;0 1 0;0 0 1]\n"));
}
{
// 1x1 matrix inverse
Matrix A("[4]");
Matrix inv = A.Inverse();
check("1x1 real inverse",
inv.getIsValid() && matchesDisplay(inv, "[0.25]\n"));
}
{
// Complex diagonal inverse: 1/i = -i, 1/2 = 0.5
Matrix A("[i 0;0 2]");
Matrix inv = A.Inverse();
check("2x2 complex diagonal inverse",
inv.getIsValid() && matchesDisplay(inv, "[-i 0;0 0.5]\n"));
}
{
// Zero on the diagonal -> forces partial pivoting (row swap)
Matrix A("[0 1 0;1 0 0;0 0 2]");
Matrix inv = A.Inverse();
check("3x3 inverse requiring row swap",
inv.getIsValid() && matchesDisplay(inv, "[0 1 0;1 0 0;0 0 0.5]\n"));
}
{
// A * A^-1 = I sanity check (tests general complex inverse)
Matrix A("[1+i 2;3 4-i]");
Matrix inv = A.Inverse();
Matrix prod = A * inv;
check("2x2 complex A * A^-1 == I",
inv.getIsValid() && prod.getIsValid() &&
matchesDisplay(prod, "[1 0;0 1]\n"));
}

// --- 2. INVALID INVERSE CASES (expect isValid == false) ---
cout << "\n-- Invalid Inverse --\n";
{
Matrix nonSquare("[1 2 3;4 5 6]");
check("Non-square 2x3 inverse rejected", !nonSquare.Inverse().getIsValid());
}
{
Matrix singularReal("[1 2;2 4]");
check("Singular 2x2 real inverse rejected", !singularReal.Inverse().getIsValid());
}
{
Matrix zeroCol("[1 0 2;3 0 4;5 0 6]");
check("3x3 zero-column inverse rejected", !zeroCol.Inverse().getIsValid());
}
{
// Row 2 is i * Row 1 -> linearly dependent complex rows
Matrix singularComplex("[1 i;i -1]");
check("Singular 2x2 complex inverse rejected", !singularComplex.Inverse().getIsValid());
}
{
Matrix zero1x1("[0]");
check("1x1 zero matrix inverse rejected", !zero1x1.Inverse().getIsValid());
}

// --- 3. VALID DIVISION CASES (A / B = A * B^-1) ---
cout << "\n-- Valid Division --\n";
{
// Dividing by identity returns A unchanged
Matrix A("[3 4;5 6]");
Matrix I("[1 0;0 1]");
Matrix res = A / I;
check("A / I == A",
res.getIsValid() && matchesDisplay(res, "[3 4;5 6]\n"));
}
{
// Dividing a matrix by itself gives I
Matrix A("[4 7;2 6]");
Matrix res = A / A;
check("A / A == I",
res.getIsValid() && matchesDisplay(res, "[1 0;0 1]\n"));
}
{
// Complex division: [2 0; 0 2] * [-i 0; 0 0.5-0.5i]
Matrix A("[2 0;0 2]");
Matrix B("[i 0;0 1+i]");
Matrix res = A / B;
check("2x2 complex division",
res.getIsValid() && matchesDisplay(res, "[-2i 0;0 1-i]\n"));
}
{
// Rectangular A (2x3) divided by square invertible B (3x3)
// Result should be 2x3 with each entry halved
Matrix A("[2 4 6;8 10 12]");
Matrix B("[2 0 0;0 2 0;0 0 2]");
Matrix res = A / B;
check("Rectangular (2x3) / (3x3) division",
res.getIsValid() && matchesDisplay(res, "[1 2 3;4 5 6]\n"));
}

// --- 4. INVALID DIVISION CASES (expect isValid == false) ---
cout << "\n-- Invalid Division --\n";
{
Matrix A("[1 2;3 4]");
Matrix nonSquareB("[1 2 3;4 5 6]");
check("Division by non-square matrix rejected", !(A / nonSquareB).getIsValid());
}
{
Matrix A("[1 2;3 4]");
Matrix singularB("[1 2;2 4]");
check("Division by singular matrix rejected", !(A / singularB).getIsValid());
}
{
Matrix A("[1 2;3 4]");
Matrix wrongSizeB("[1 0 0;0 1 0;0 0 1]");
check("Division with mismatched sizes rejected", !(A / wrongSizeB).getIsValid());
}
{
Matrix A("[1 2;3 4]");
Matrix zeroB("[0 0;0 0]");
check("Division by zero matrix rejected", !(A / zeroB).getIsValid());
}

// --- SUMMARY ---
cout << "\n=== Summary: " << passedCount << " passed, "
<< failedCount << " failed ===\n";

return (failedCount == 0) ? 0 : 1;
}
