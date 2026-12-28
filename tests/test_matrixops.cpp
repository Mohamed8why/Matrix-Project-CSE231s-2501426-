#include <iostream>
#include <cmath>
#include "../Matrix.h"
#include "../Complex.h"
#include <sstream>

using namespace std;

void check(const char *name, bool passed)
{
      cout << name << ": " << (passed ? "PASS" : "FAIL") << endl;
}

bool matchesDisplay(Matrix &actual, const string &expected)
{
      ostringstream captured;
      streambuf *original = cout.rdbuf(captured.rdbuf());

      actual.displayMatrix();

      cout.rdbuf(original);
      return captured.str() == expected;
}

bool isEqual(const Complex &value, float expectedReal, float expectedImag)
{
      const float epsilon = 0.0001f;
      return fabs(value.getReal() - expectedReal) < epsilon &&
             fabs(value.getImag() - expectedImag) < epsilon;
}

int main()
{
      Matrix a("[1+i 2-i;3 4i]");
      Matrix b("[2-i -1;1+i 3]");

      Matrix sum = a + b;
      Matrix expectedSum("[3 1-i;4+i 3+4i]");

      cout << "a + b, actual:   ";
      sum.displayMatrix();
      cout << "a + b, expected: ";
      expectedSum.displayMatrix();

      check("Addition",
            matchesDisplay(sum, "[3 1-i;4+i 3+4i]\n"));

      Matrix difference = a - b;
      Matrix expectedDifference("[-1+2i 3-i;2-i -3+4i]");

      cout << "a - b, actual:   ";
      difference.displayMatrix();
      cout << "a - b, expected: ";
      expectedDifference.displayMatrix();

      check("Subtraction",
            matchesDisplay(difference, "[-1+2i 3-i;2-i -3+4i]\n"));

      Matrix c("[1+i 2;3-i 4i]");
      Matrix d("[2 i;1+i 3]");
      Matrix product = c * d;
      Matrix expectedProduct("[4+4i 5+i;2+2i 1+15i]");

      cout << "c * d, actual:   ";
      product.displayMatrix();
      cout << "c * d, expected: ";
      expectedProduct.displayMatrix();

      check("Multiplication",
            matchesDisplay(product, "[4+4i 5+i;2+2i 1+15i]\n"));

      Matrix determinantInput("[1+i 2;3 4-i]");
      Complex actualDeterminant = determinantInput.determinant();

      cout << "Determinant actual:   ";
      actualDeterminant.displayComplex();
      cout << "\nDeterminant expected: -1+3i\n";

      check("Determinant", isEqual(actualDeterminant, -1, 3));

      Matrix zeroColumn("[1 0 2;3 0 4;5 0 6]");
      Complex zeroDeterminant = zeroColumn.determinant();

      check("Determinant with a zero column",
            isEqual(zeroDeterminant, 0, 0));

      Matrix small("[1 2;3 4]");
      Matrix large("[1 2 3;4 5 6]");

      check("Addition/ subtraction size mismatch detected",
            !small.isSameSize(large));

      cout << "Mismatched addition (expected ERROR): ";
      Matrix invalidSum = small + large;
      cout << "FAIL" << endl;

      return 0;
}
