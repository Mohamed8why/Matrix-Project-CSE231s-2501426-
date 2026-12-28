#include "Complex.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

bool isValidComplex(const string& s) {
    bool isValid = true;

    if (s.empty()) {
        isValid = false;
    }
    else {
        int n = s.length();

        for (int k = 0; k < n && isValid; k++) {
            char c = s[k];
            bool isDigit = (c >= '0' && c <= '9');
            bool isImag = (c == 'i' || c == 'I');
            bool isSign = (c == '+' || c == '-');
            bool isDot = (c == '.');

            // check digits
            if (!isDigit && !isImag && !isSign && !isDot) {
                isValid = false;
            }
            // check on format to be a+bi
            else if (isImag && k != n - 1) {
                isValid = false;
            }
        }

        // check if it doesn't end with +-
        if (isValid) {
            int Position = s.find_last_of("+-");
            bool endsWithImag = (s.back() == 'i' || s.back() == 'I');
            if (Position != -1 && Position > 0 && !endsWithImag) {
                isValid = false;
            }
        }
    }

    return isValid;
}

float imagValue(const string& t) {
    float value = 0;

    if (t == "i" || t == "+i" || t == "I" || t == "+I") {
        value = 1;
    }
    else if (t == "-i" || t == "-I") {
        value = -1;
    }
    else {
        value = atof(t.c_str());
    }

    return value;
}
// Round to 4 d.p and remove trailing 0
string round4(float v) {
    ostringstream out;
    out << fixed << setprecision(4) << v;
    string s = out.str();

    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
    if (s == "-0") s = "0";
    return s;
}


Complex::Complex() : real(0), img(0), valid(true) {}

Complex::Complex(float r, float i) : real(r), img(i), valid(true) {}

Complex::Complex(const string& c1) : real(0), img(0), valid(true) {
    if (!isValidComplex(c1)) {
        valid = false;
        cout << "ERROR";
        exit(1);
    }
    else {
        char last = c1.back();
        int signPos = c1.find_last_of("+-");

        if (last != 'i' && last != 'I') {
            // only real
            real = atof(c1.c_str());
            img = 0;
        }
        else if (signPos == -1 || signPos == 0) {
            //only imaginary
            real = 0;
            img = imagValue(c1);
        }
        else {
            //Both parts 
            real = atof(c1.substr(0, signPos).c_str());
            img = imagValue(c1.substr(signPos));
        }
    }
}

// + and -
Complex Complex::operator+(const Complex& c2) const {
    Complex result;
    if (!valid || !c2.valid) {
        result.valid = false;
    }
    else {
        result.real = real + c2.real;
        result.img = img + c2.img;
    }
    return result;
}

Complex Complex::operator-(const Complex& c2) const {
    Complex result;
    if (!valid || !c2.valid) {
        result.valid = false;
    }
    else {
        result.real = real - c2.real;
        result.img = img - c2.img;
    }
    return result;
}

void outImag(const string& i) {
    if (i == "1") cout << "i";
    else if (i == "-1") cout << "-i";
    else cout << i << "i";
}

void Complex::displayComplex() const {
    if (valid) {
        string r = round4(real);
        string i = round4(img);

        if (r == "0" && i == "0") {
            cout << 0;
        }
        else if (i == "0") {
            cout << r;
        }
        else if (r == "0") {
            outImag(i);
        }
        else {
            cout << r;
            if (i[0] != '-') {
                cout << "+";
            }
            outImag(i);
        }
    }
}

float Complex::magnitude() const {
    return sqrt(real * real + img * img);
}

Complex Complex::operator *(const Complex &obj) const {
            Complex res;
            res.real = real * obj.real - img * obj.img;
            res.img = real * obj.img + img * obj.real;
            return res;
        }
Complex Complex::operator / (const Complex &obj) const {
    Complex res;
    float denom = obj.real * obj.real + obj.img * obj.img;
    if (denom == 0) {
        cout << "ERROR" << endl;
        exit(1);
        res.real = 0;
        res.img = 0;
    } else {
    res.real = (real * obj.real + img * obj.img) / denom;
    res.img = (img * obj.real - real * obj.img) / denom; 
    }
    return res;
}