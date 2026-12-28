// test_basic.cpp
// Written by: Zeyad Hossam Mohamed (2500320)
// Tests add, subtract, transpose, and print functions.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
using namespace std;

struct Matrix {
    int rows;
    int cols;
    float real[100][100];
    float imag[100][100];
};

bool addMatrices(const Matrix &A, const Matrix &B, Matrix &res) {
    if (A.rows != B.rows || A.cols != B.cols) {
        return false;
    }

    res.rows = A.rows;
    res.cols = A.cols;

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.cols; j++) {
            res.real[i][j] = A.real[i][j] + B.real[i][j];
            res.imag[i][j] = A.imag[i][j] + B.imag[i][j];
        }
    }
    return true;
}

bool subtractMatrices(const Matrix &A, const Matrix &B, Matrix &res) {
    if (A.rows != B.rows || A.cols != B.cols) {
        return false;
    }

    res.rows = A.rows;
    res.cols = A.cols;

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.cols; j++) {
            res.real[i][j] = A.real[i][j] - B.real[i][j];
            res.imag[i][j] = A.imag[i][j] - B.imag[i][j];
        }
    }
    return true;
}

void transposeMatrix(const Matrix &A, Matrix &res) {
    res.rows = A.cols;
    res.cols = A.rows;

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < A.cols; j++) {
            res.real[j][i] = A.real[i][j];
            res.imag[j][i] = A.imag[i][j];
        }
    }
}

string formatFloat(float val) {
    // avoid printing -0
    if (fabs(val) < 0.00005f) {
        val = 0.0f;
    }

    ostringstream ss;
    ss << fixed << setprecision(4) << val;
    string s = ss.str();

    // remove trailing zeros
    while (s.length() > 1 && s[s.length() - 1] == '0') {
        s.pop_back();
    }
    if (s.length() > 1 && s[s.length() - 1] == '.') {
        s.pop_back();
    }
    return s;
}

string formatComplex(float r, float im) {
    if (fabs(r) < 0.00005f) r = 0.0f;
    if (fabs(im) < 0.00005f) im = 0.0f;

    if (im == 0.0f) {
        return formatFloat(r);
    }

    string imStr = formatFloat(im);
    if (r == 0.0f) {
        if (imStr == "1") return "i";
        if (imStr == "-1") return "-i";
        return imStr + "i";
    }

    string rStr = formatFloat(r);
    if (imStr == "1") return rStr + "+i";
    if (imStr == "-1") return rStr + "-i";
    if (im > 0.0f) return rStr + "+" + imStr + "i";
    return rStr + imStr + "i";
}

string matrixToString(const Matrix &m) {
    string out = "[";
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            out += formatComplex(m.real[i][j], m.imag[i][j]);
            if (j < m.cols - 1) {
                out += " ";
            }
        }
        if (i < m.rows - 1) {
            out += ";";
        }
    }
    out += "]";
    return out;
}

void printMatrix(const Matrix &m) {
    cout << matrixToString(m) << endl;
}

void printValue(float r, float im) {
    cout << formatComplex(r, im) << endl;
}

int main() {
    Matrix A, B, res;

    // Test 1: add (Example 1)
    A = {}; B = {}; res = {};
    A.rows = 3; A.cols = 3;
    A.real[0][0] = 1;  A.real[0][1] = -2.5; A.real[0][2] = 3;
    A.real[1][0] = 4;  A.real[1][1] = 5.25; A.real[1][2] = 6;
    A.real[2][0] = 7;  A.real[2][1] = 8;    A.real[2][2] = 9.12;

    B.rows = 3; B.cols = 3;
    B.real[0][0] = 3;  B.real[0][1] = 4.2;  B.real[0][2] = 10.2;
    B.real[1][0] = 12; B.real[1][1] = -1;   B.real[1][2] = 0;
    B.real[2][0] = 67; B.real[2][1] = 2;    B.real[2][2] = 13;

    cout << "Test 1 - Add:" << endl;
    string exp1 = "[4 1.7 13.2;16 4.25 6;74 10 22.12]";
    string act1 = addMatrices(A, B, res) ? matrixToString(res) : "ERROR";
    cout << "Expected: " << exp1 << endl;
    cout << "Actual:   " << act1 << endl;
    cout << (act1 == exp1 ? "PASS" : "FAIL") << endl << endl;

    // Test 2: subtract
    A = {}; B = {}; res = {};
    A.rows = 2; A.cols = 2;
    A.real[0][0] = 5; A.real[0][1] = 3;
    A.real[1][0] = 2; A.real[1][1] = 4;

    B.rows = 2; B.cols = 2;
    B.real[0][0] = 2; B.real[0][1] = 5;
    B.real[1][0] = 1; B.real[1][1] = 4;

    cout << "Test 2 - Subtract:" << endl;
    string exp2 = "[3 -2;1 0]";
    string act2 = subtractMatrices(A, B, res) ? matrixToString(res) : "ERROR";
    cout << "Expected: " << exp2 << endl;
    cout << "Actual:   " << act2 << endl;
    cout << (act2 == exp2 ? "PASS" : "FAIL") << endl << endl;

    // Test 3: subtract with wrong dimensions
    B.cols = 3;
    cout << "Test 3 - Subtract Error:" << endl;
    string act3 = subtractMatrices(A, B, res) ? matrixToString(res) : "ERROR";
    cout << "Expected: ERROR" << endl;
    cout << "Actual:   " << act3 << endl;
    cout << (act3 == "ERROR" ? "PASS" : "FAIL") << endl << endl;

    // Test 4: transpose (Example 3)
    A = {}; res = {};
    A.rows = 2; A.cols = 2;
    A.real[0][0] = 1; A.real[0][1] = -2.5;
    A.real[1][0] = 4; A.real[1][1] = 5.2;

    cout << "Test 4 - Transpose:" << endl;
    string exp4 = "[1 4;-2.5 5.2]";
    transposeMatrix(A, res);
    string act4 = matrixToString(res);
    cout << "Expected: " << exp4 << endl;
    cout << "Actual:   " << act4 << endl;
    cout << (act4 == exp4 ? "PASS" : "FAIL") << endl << endl;

    // Test 5: rectangular transpose with complex numbers
    A = {}; res = {};
    A.rows = 2; A.cols = 3;
    A.real[0][0] = 1; A.imag[0][0] = 2;
    A.real[0][1] = 3; A.imag[0][1] = 0;
    A.real[0][2] = 4; A.imag[0][2] = -1;
    A.real[1][0] = 6; A.imag[1][0] = 0;
    A.real[1][1] = 0; A.imag[1][1] = 1;
    A.real[1][2] = 8; A.imag[1][2] = 0;

    cout << "Test 5 - Complex Transpose:" << endl;
    string exp5 = "[1+2i 6;3 i;4-i 8]";
    transposeMatrix(A, res);
    string act5 = matrixToString(res);
    cout << "Expected: " << exp5 << endl;
    cout << "Actual:   " << act5 << endl;
    cout << (act5 == exp5 ? "PASS" : "FAIL") << endl << endl;

    // Test 6: complex add
    A = {}; B = {}; res = {};
    A.rows = 1; A.cols = 2;
    A.real[0][0] = 1; A.imag[0][0] = 2;
    A.real[0][1] = 3; A.imag[0][1] = 0;

    B.rows = 1; B.cols = 2;
    B.real[0][0] = 2; B.imag[0][0] = -5;
    B.real[0][1] = 0; B.imag[0][1] = 4;

    cout << "Test 6 - Complex Add:" << endl;
    string exp6 = "[3-3i 3+4i]";
    string act6 = addMatrices(A, B, res) ? matrixToString(res) : "ERROR";
    cout << "Expected: " << exp6 << endl;
    cout << "Actual:   " << act6 << endl;
    cout << (act6 == exp6 ? "PASS" : "FAIL") << endl << endl;

    // Test 7: single value print
    cout << "Test 7 - Print Value:" << endl;
    cout << "Expected: 15.2" << endl;
    cout << "Actual:   ";
    printValue(15.2f, 0.0f);
    cout << (formatComplex(15.2f, 0.0f) == "15.2" ? "PASS" : "FAIL") << endl;

    return 0;
}