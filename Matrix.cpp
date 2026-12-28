#pragma warning(disable: 6262)
#include <iostream>
#include <string>
#include<cstdlib>
#include<sstream>
#include"Complex.h"
#include"Matrix.h"
using namespace std;

	Matrix::Matrix() {}
	Matrix::Matrix(int m, int n) {
		rows = m;
		columns = n;
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < n; j++) {
				matrix[i][j] = Complex(0, 0);
			}
		}
	}
	Matrix::Matrix(string s) {
		int r = 0;
		int c = 0;
		string str = "";
		for (int i = 0; i < s.length(); i++) {
			if (s[i] == ';')
				rows++;
			if (s[i] == ' ' && rows == 1)
				columns++;
		}
		for (int j = 1; j < s.length(); j++) {
			if (s[j] != ';' && s[j] != ' ' && s[j] != ']') {
				str = str + s[j];
				continue;
			}
			matrix[r][c] = Complex(str);
			c++;
			if (s[j] == ';' || s[j] == ']') {
				if (c != columns) {
					isValid = false;
					cout << "ERROR";
					exit(1);
				}
				r++;
				c = 0;
			}
			str = "";
		}
	}
	void Matrix::displayMatrix() {
		cout << "[";
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++) {
			matrix[i][j].displayComplex();
				if (j != columns - 1) cout << " ";
			}
			if (i != rows - 1) cout << ";";
		}
		cout << "]" << endl;
	}
	Matrix Matrix::T() {
		Matrix mt;
		mt.rows = columns;
		mt.columns = rows;
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++) {
				mt.matrix[j][i] = matrix[i][j];
			}
		}
		return mt;
	}
	bool Matrix::isSquare() const {
		return rows == columns;
	}
	bool Matrix::isSameSize(const Matrix & obj) {
		return rows == obj.rows && columns == obj.columns;
	}
	bool Matrix::isSimilarSize(const Matrix & obj) {
		return columns == obj.rows;
	}
	bool Matrix::getIsValid() const {
		return isValid;
	}
	void Matrix::setIsValid(bool v) {
		isValid = v;
	}
	Complex Matrix::determinant() {
		Complex det = Complex(1, 0);
		Matrix copy = *this;
		int n = rows;
		
		for (int i = 0; i < n; i++) {
			// Find pivot
			int pivot = i;

			for (int j = i + 1; j < n; j++) {
				if (copy.matrix[j][i].magnitude() > copy.matrix[pivot][i].magnitude())
					pivot = j;
			}

			// Check for zero pivot
			//Code needs error handling
			if (copy.matrix[pivot][i].magnitude() < 1e-12) {
				return Complex(0, 0); // Determinant is zero
			}

			// Swap rows
			if (pivot != i) {
				for (int j = 0; j < rows; j++)
				swap(copy.matrix[i][j], copy.matrix[pivot][j]);
				det = det* Complex(-1,0);    // Change sign of determinant due to row swap
			}

			det = det* copy.matrix[i][i];

			// Eliminate elements below pivot
			for (int j = i + 1; j < n; j++) {
				Complex factor = copy.matrix[j][i] / copy.matrix[i][i];

				for (int k = i + 1; k < n; k++) {
					copy.matrix[j][k] = copy.matrix[j][k] - factor * copy.matrix[i][k];
				}
			}
		}
		return det;
	}
	Matrix Matrix::Inverse() const {
		//Gauss-Jordan
		Matrix ans(rows, columns);
		Matrix copy = *this;
		int m = rows;
		int n = columns;
		//replace the above with isSquare()
		//construct identity matrix
		for (int i = 0; i < m; i++) {
			for (int j = 0; j<n; j++) {
				if (i==j) ans.matrix[i][j] = Complex(1, 0);
			}
		}
		for (int pass = 0; pass<n; pass++) {
			//1. pivot selection
			int pivotRow = pass;
			for (int i = pass+1; i<m; i++) {
				if (copy.matrix[i][pass].magnitude() > copy.matrix[pivotRow][pass].magnitude()) pivotRow = i;
			}
			if (copy.matrix[pivotRow][pass].magnitude()<1e-12) {
				ans.isValid = 0;
				return ans;
			}
			if (pivotRow!=pass) {
				for (int j = 0; j < n; j++) {
					swap(copy.matrix[pass][j], copy.matrix[pivotRow][j]);
					swap(ans.matrix[pass][j], ans.matrix[pivotRow][j]);
				}
			}
			//2. scaling pivot to 1
			Complex pivotValue = copy.matrix[pass][pass];
			for (int col = 0; col<n; col++) {
				copy.matrix[pass][col] = copy.matrix[pass][col]/pivotValue;
				ans.matrix[pass][col] = ans.matrix[pass][col]/pivotValue;
			}
			//3. eliminating all entries in the same column
			for (int r = 0; r<n; r++) {
				if (r!=pass) {
					Complex factor = copy.matrix[r][pass];
					for (int j = 0; j < n; j++) {
						copy.matrix[r][j] = copy.matrix[r][j] - (factor*copy.matrix[pass][j]);
						ans.matrix[r][j] = ans.matrix[r][j] - (factor*ans.matrix[pass][j]);
					}
				}
			}
		}
		return ans;
	}
	Matrix Matrix::operator +(const Matrix &B) {
		//Need modification for error type
		if (!isSameSize(B)) {
			cout<<"ERROR";
			exit(1);
		}
		Matrix result(rows, columns);
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++) {
				result.matrix[i][j] = matrix[i][j] + B.matrix[i][j];
			}
		}
		return result;
	}

	Matrix Matrix::operator -(const Matrix &B) {
		//Need modification for error type
		if (!isSameSize(B)) {
			cout<<"ERROR";
			exit(1);
		}
		Matrix result(rows, columns);
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++) {
				result.matrix[i][j] = matrix[i][j] - B.matrix[i][j];
			}
		}
		return result;
	}

	Matrix Matrix::operator *(const Matrix& B) {
		//This Part needs modification for errors
		if (!isSimilarSize(B)) {
			cout<<"ERROR";
			exit(1);
		}

		Matrix result(rows, B.columns);

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < B.columns; j++) {
				for (int k = 0; k < columns; k++) {
					result.matrix[i][j] = result.matrix[i][j] + matrix[i][k] * B.matrix[k][j];
				}
			}
		}
		return result;
	}

	Matrix Matrix::operator /(const Matrix &matB) {
		Matrix denom = matB.Inverse();
		Matrix ans(1,1);
		if (matB.isSquare() && isSimilarSize(denom) && denom.isValid) {
			return *this*denom;
		} else {
			ans.isValid=0;
			return ans;
		}
	}
	Matrix Matrix::operator^(int x)
	{
		if(!isSquare() || x<1) {
			cout<<"ERROR";
			exit(1);
		}
		static Matrix result;          // static: a Matrix is too big for the stack
		result = *this;                // start with A  (this is A^1)

		for (int i = 1; i < x; i++)    // multiply (x - 1) more times
			result = result * (*this);

		return result;
	}
/*int main()
{
	string s1;
	getline(cin, s1);
	Matrix m(s1), mt;
	m.displayMatrix();
	mt = m.T();
	mt.displayMatrix();
}*/
