// test_filo.cpp - written by Filo
// Tests: Complex * and /, Matrix isSquare, isSameSize, getIsValid
#include <iostream>
#include <string>
#include "../Matrix.h"
using namespace std;

void check(string name, bool ok) {
    cout << name << (ok ? ": PASS" : ": FAIL") << endl;
}

int main() {
    // (2+3i) * (4-5i) = 23+2i
    Complex m = Complex("2+3i") * Complex("4-5i");
    check("Multiply", m.getReal() == 23 && m.getImag() == 2);

    // (4+2i) / (1+i) = 3-i
    Complex q = Complex("4+2i") / Complex("1+i");
    check("Divide", q.getReal() == 3 && q.getImag() == -1);

    Matrix a("[1 2;3 4]"), b("[5 6;7 8]"), c("[1 2 3;4 5 6]");
    
    check("isSquare 2x2", a.isSquare());

    check("isSquare 2x3", !c.isSquare());

    check("Same size", a.isSameSize(b));

    check("Different size", !a.isSameSize(c));

    check("Valid input", a.getIsValid());

    // Must be last: prints ERROR and exits
    cout << "Divide by zero (expected ERROR): ";
    Complex("1") / Complex("0");
    cout << "FAIL" << endl;
    return 0;
}
