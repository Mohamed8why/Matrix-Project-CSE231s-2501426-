#include <iostream>
#include "../Complex.h"

using namespace std;

void check(const Complex& c, float expReal, float expImg, bool expValid = true) {
    cout << "Expected: real=" << expReal << ", img=" << expImg
        << ", valid=" << expValid << endl;
    cout << "Actual:   real=" << c.getReal() << ", img=" << c.getImag()
        << ", valid=" << c.isValid() << endl;

    if (c.getReal() == expReal && c.getImag() == expImg && c.isValid() == expValid)
        cout << "PASS" << endl << endl;
    else
        cout << "FAIL" << endl << endl;
}

int main() {


    check(Complex("1+2i"), 1, 2);
    check(Complex("-3-i"), -3, -1);
    check(Complex("-2.5i"), 0, -2.5);
    check(Complex("5"), 5, 0);

    Complex a("1.5+2.5i");
    Complex b(3.5, -1.5);
    check(a + b, 5, 1);

    cout << "Expected: 5+i | Actual: ";
    (a + b).displayComplex();
    cout << endl;

    Complex d(5.5, 3);
    Complex e(2.25, 4.5);
    check(d - e, 3.25, -1.5);

    Complex f(5.015625, 3);
    Complex g(2, 4.5);
    check(f - g, 3.015625, -1.5);

    cout << "Expected: 3.0156-1.5i | Actual: ";
    (f - g).displayComplex();
    cout << endl;

    check(Complex("3+4ii"), 0, 0, false);
    check(Complex("2i+3"), 0, 0, false);
    check(Complex("5+4b"), 0, 0, false);
    check(Complex("abc"), 0, 0, false);



    Complex value("3+4i");
    float mag = value.magnitude();
    cout << "Expected: 5" << endl;
    cout << "Actual:   " << mag << endl;
    if (mag == 5)
        cout << "PASS" << endl << endl;
    else
        cout << "FAIL" << endl << endl;


    return 0;
}

