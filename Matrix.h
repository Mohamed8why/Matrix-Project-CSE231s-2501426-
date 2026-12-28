	#pragma once
#pragma warning(disable: 6262)
#include <iostream>
#include <string>
#include<cstdlib>
#include<sstream>
#include "Complex.h"
class Matrix {
private:
	Complex matrix[100][100] = {};
	int rows = 1;
	int columns = 1;
	bool isValid=true;
public:
	Matrix();
	Matrix(int m, int n);
	Matrix(std::string s);

	bool isSquare() const;
	bool isSameSize(const Matrix & obj);
	bool isSimilarSize(const Matrix & obj);
	bool getIsValid() const;
	void setIsValid(bool v);

	Matrix operator +(const Matrix &B);
	Matrix operator -(const Matrix &B);
	Matrix operator *(const Matrix& B);
	Matrix operator /(const Matrix &matB);
	Matrix operator^(int x);
	Complex determinant();
	Matrix Inverse() const;
	void displayMatrix();
	Matrix T();
};