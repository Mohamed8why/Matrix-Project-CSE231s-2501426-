#include <iostream>
#include <string>
#include <cstdlib>
#include "Complex.h"
#include "Matrix.h"
using namespace std;

// Visual Studio: give the program a bigger stack (matrices are big)
#ifdef _MSC_VER
#pragma comment(linker, "/STACK:16777216")
#endif

void printError()
{
    cout << "ERROR";
    exit(0);
}

// reads one line and removes spaces / '\r' from its end
string readLine()
{
    string line;
    getline(cin, line);
    while (!line.empty() && (line.back() == ' ' || line.back() == '\r'))
        line.pop_back();
    return line;
}

// the power must be a positive integer: digits only, not zero
int readPower()
{
    string s = readLine();
    if (s.empty() || s.length() > 6 || s.find_first_not_of("0123456789") != string::npos)
        printError();

    int x = atoi(s.c_str());
    if (x == 0)
        printError();
    return x;
}

void executeOperator(Matrix a, char op)
{
    static Matrix b, result;

    // these operators need a second matrix
    if (op == '+' || op == '-' || op == '*' || op == '/')
    {
        b = Matrix(readLine());
        if (!b.getIsValid())
            printError();
    }

    switch (op)
    {
    case '+': result = a + b; break;
    case '-': result = a - b; break;
    case '*': result = a * b; break;
    case '/': result = a / b; break;
    case '^':
    {
        int x = readPower();
        if (!a.isSquare())
            printError();
        result = a ^ x;
        break;
    }
    case 'T': result = a.T(); break;
    case 'I':
        if (!a.isSquare())
            printError();
        result = a.Inverse();
        break;
    case 'D':
        if (!a.isSquare())
            printError();
        a.determinant().displayComplex();   // a number, not a matrix
        return;
    default:
        printError();
    }

    // the operation itself marks the result invalid (wrong sizes, no inverse)
    if (!result.getIsValid())
        printError();
    result.displayMatrix();
}

int main()
{
    static Matrix a;
    a = Matrix(readLine());
    if (!a.getIsValid())
        printError();

    string op = readLine();
    if (op.length() != 1)
        printError();

    executeOperator(a, op[0]);
    return 0;
}
