#include <iostream>
#include <sstream>
#include <string>
#include "../Matrix.h"
using namespace std;
// catch what displayMatrix prints
string getText(Matrix& m) {
    stringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    m.displayMatrix();
    cout.rdbuf(old);
    return out.str();
}

void check(string name, string got, string expected) {
    if (got == expected)
        cout << "PASS: " << name << endl;
    else
        cout << "FAIL: " << name << "\n  expected: " << expected
        << "  got:      " << got;
}

void testParsing() {
    Matrix m("[1 2 3;4 5 6]");
    check("2x3 matrix", getText(m), "[1 2 3;4 5 6]\n");

    Matrix one("[7]");
    check("1x1 matrix", getText(one), "[7]\n");

    Matrix neg("[-2.5 10]");
    check("negative and decimal", getText(neg), "[-2.5 10]\n");
}

void testTranspose() {
    Matrix m("[1 2 3;4 5 6]");
    Matrix t = m.T();
    check("transpose", getText(t), "[1 4;2 5;3 6]\n");

    Matrix tt = t.T();
    check("transpose twice", getText(tt), "[1 2 3;4 5 6]\n");

    check("original not changed", getText(m), "[1 2 3;4 5 6]\n");
}

// must be last: the constructor calls exit(1)
void testWrongColumns() {
    cout << "Next line should be ERROR:" << endl;
    Matrix bad("[1 2 3;4 5]");
    cout << "\nFAIL: wrong columns accepted" << endl;
}

int main() {
    testParsing();
    testTranspose();
    testWrongColumns();
}
