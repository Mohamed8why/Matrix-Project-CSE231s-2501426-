// Test main for Matrix::operator^ (runs on its own)
#include <iostream>
#include "../Complex.h"
#include "../Matrix.h"
using namespace std;


// ===== TEST MAIN =====
int main()
{
    Matrix a = Matrix("[1 -2.5;4 5.2]");

    cout << "A^1 expected: [1 -2.5;4 5.2]" << endl;
    cout << "A^1 actual:   ";
    (a ^ 1).displayMatrix();

    cout << "A^2 expected: [-9 -15.5;24.8 17.04]" << endl;
    cout << "A^2 actual:   ";
    (a ^ 2).displayMatrix();
    return 0;
}
