#ifndef COMPLEX_H
#define COMPLEX_H

#include <string>
using namespace std;

class Complex {
private:
    float real;
    float img;
    bool valid;

public:
    Complex();
    Complex(float r, float i);
    Complex(const string& c1);

    float getReal() const { return real; }
    float getImag() const { return img; }
    bool isValid() const { return valid; }

    Complex operator+(const Complex& c2) const;
    Complex operator-(const Complex& c2) const;
    Complex operator*(const Complex& obj) const;
    Complex operator/(const Complex& obj) const;

    void displayComplex() const;
    float magnitude() const;
};

#endif