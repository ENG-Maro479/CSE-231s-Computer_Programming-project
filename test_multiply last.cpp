
#include <cmath>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>

using namespace std;


struct Matrix {
    int rows = 0;
    int cols = 0;
    float real[100][100] = {};
    float imag[100][100] = {};
};

static bool validSize(const Matrix& matrix) {
    return matrix.rows >= 1 && matrix.rows <= 100 &&
           matrix.cols >= 1 && matrix.cols <= 100;
}


bool multiplyMatrix(const Matrix& A, const Matrix& B, Matrix& result) {
    if (!validSize(A) || !validSize(B) || A.cols != B.rows) {
        return false;
    }

    Matrix temp;
    temp.rows = A.rows;
    temp.cols = B.cols;

    for (int i = 0; i < temp.rows; ++i) {
        for (int j = 0; j < temp.cols; ++j) {
            float realSum = 0.0f;
            float imagSum = 0.0f;

            for (int k = 0; k < A.cols; ++k) {
                const float a = A.real[i][k];
                const float b = A.imag[i][k];
                const float c = B.real[k][j];
                const float d = B.imag[k][j];

                // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
                realSum += a * c - b * d;
                imagSum += a * d + b * c;
            }

            if (!isfinite(realSum) || !isfinite(imagSum)) {
                return false;
            }

            temp.real[i][j] = realSum;
            temp.imag[i][j] = imagSum;
        }
    }

    result = temp;
    return true;
}

// Checks the complete exponent input line, not just its first number.
bool readExponent(const string& line, int& exponent) {
    istringstream input(line);
    int value;
    char extra;

    if (!(input >> value) || value <= 0 || (input >> extra)) {
        return false;
    }

    exponent = value;
    return true;
}

// Uses exponentiation by squaring and reuses multiplyMatrix().
bool powerMatrix(const Matrix& A, int exponent, Matrix& result) {
    if (!validSize(A) || A.rows != A.cols || exponent <= 0) {
        return false;
    }

    Matrix base;
    base.rows = A.rows;
    base.cols = A.cols;

    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.cols; ++j) {
            base.real[i][j] = A.real[i][j];
            base.imag[i][j] = A.imag[i][j];
        }
    }

    // Identity matrix: the starting value for the result.
    Matrix product;
    product.rows = A.rows;
    product.cols = A.cols;
    for (int i = 0; i < A.rows; ++i) {
        product.real[i][i] = 1.0f;
    }

    int remaining = exponent;
    while (remaining > 0) {
        if (remaining % 2 == 1) {
            if (!multiplyMatrix(product, base, product)) {
                return false;
            }
        }

        remaining /= 2;
        if (remaining > 0) {
            if (!multiplyMatrix(base, base, base)) {
                return false;
            }
        }
    }

    result = product;
    return true;
}


static bool closeEnough(float actual, float expected,float tolerance = 0.0001f) {
    return isfinite(actual) && fabs(actual - expected) <= tolerance;
}

static bool matricesEqual(const Matrix& actual, const Matrix& expected,float tolerance = 0.0001f) {
    if (actual.rows != expected.rows || actual.cols != expected.cols) {
        return false;
    }

    for (int i = 0; i < actual.rows; ++i) {
        for (int j = 0; j < actual.cols; ++j) {
            if (!closeEnough(actual.real[i][j], expected.real[i][j], tolerance) ||
                !closeEnough(actual.imag[i][j], expected.imag[i][j], tolerance)) {
                return false;
            }
        }
    }
    return true;
}

static string formatFloat(float value) {
    if (fabs(value) < 0.00005f) {
        value = 0.0f;
    }

    ostringstream output;
    output << fixed << setprecision(4) << value;
    string text = output.str();

    while (text.size() > 1 && text.back() == '0') {
        text.pop_back();
    }
    if (text.size() > 1 && text.back() == '.') {
        text.pop_back();
    }
    return text;
}

static string formatComplex(float realPart, float imagPart) {
    if (fabs(realPart) < 0.00005f) realPart = 0.0f;
    if (fabs(imagPart) < 0.00005f) imagPart = 0.0f;

    if (imagPart == 0.0f) {
        return formatFloat(realPart);
    }

    const string imagText = formatFloat(imagPart);
    if (realPart == 0.0f) {
        if (imagText == "1") return "i";
        if (imagText == "-1") return "-i";
        return imagText + "i";
    }

    const string realText = formatFloat(realPart);
    if (imagText == "1") return realText + "+i";
    if (imagText == "-1") return realText + "-i";
    if (imagPart > 0.0f) return realText + "+" + imagText + "i";
    return realText + imagText + "i";
}

static string matrixToString(const Matrix& matrix) {
    string output = "[";
    for (int i = 0; i < matrix.rows; ++i) {
        for (int j = 0; j < matrix.cols; ++j) {
            output += formatComplex(matrix.real[i][j], matrix.imag[i][j]);
            if (j + 1 < matrix.cols) output += " ";
        }
        if (i + 1 < matrix.rows) output += ";";
    }
    output += "]";
    return output;
}

static int totalTests = 0;
static int passedTests = 0;

static void reportConditionTest(const string& name, bool condition) {
    ++totalTests;
    if (condition) ++passedTests;
    cout << (condition ? "PASS: " : "FAIL: ") << name << "\n\n";
}

static void reportMatrixTest(const string& name, const Matrix& actual,
                             const Matrix& expected) {
    const bool passed = matricesEqual(actual, expected);
    ++totalTests;
    if (passed) ++passedTests;

    cout << (passed ? "PASS: " : "FAIL: ") << name << '\n';
    cout << "Expected: " << matrixToString(expected) << '\n';
    cout << "Actual:   " << matrixToString(actual) << "\n\n";
}

int main() {
    
    static Matrix A;
    static Matrix B;
    static Matrix actual;
    static Matrix expected;

    // Test 1: compatible rectangular multiplication (2x3) * (3x2).
    A = Matrix{};
    B = Matrix{};
    expected = Matrix{};

    A.rows = 2; A.cols = 3;
    A.real[0][0] = 1; A.real[0][1] = 2; A.real[0][2] = 3;
    A.real[1][0] = 4; A.real[1][1] = 5; A.real[1][2] = 6;

    B.rows = 3; B.cols = 2;
    B.real[0][0] = 7;  B.real[0][1] = 8;
    B.real[1][0] = 9;  B.real[1][1] = 10;
    B.real[2][0] = 11; B.real[2][1] = 12;

    expected.rows = 2; expected.cols = 2;
    expected.real[0][0] = 58;  expected.real[0][1] = 64;
    expected.real[1][0] = 139; expected.real[1][1] = 154;

    bool worked = multiplyMatrix(A, B, actual);
    reportConditionTest("Rectangular multiplication is accepted", worked);
    if (worked) reportMatrixTest("Rectangular multiplication result", actual, expected);

    // Test 2: the exact invalid dimension pattern required by the team plan:
    // a 3x3 matrix multiplied by a 2x3 matrix must be rejected.
    A = Matrix{};
    B = Matrix{};
    A.rows = 3; A.cols = 3;
    B.rows = 2; B.cols = 3;
    reportConditionTest("3x3 multiplied by 2x3 is rejected", !multiplyMatrix(A, B, actual));

    // Test 3: complex multiplication (1+i)(2+3i) = -1+5i.
    A = Matrix{};
    B = Matrix{};
    expected = Matrix{};
    A.rows = 1; A.cols = 1;
    A.real[0][0] = 1; A.imag[0][0] = 1;
    B.rows = 1; B.cols = 1;
    B.real[0][0] = 2; B.imag[0][0] = 3;
    expected.rows = 1; expected.cols = 1;
    expected.real[0][0] = -1; expected.imag[0][0] = 5;

    worked = multiplyMatrix(A, B, actual);
    reportConditionTest("Complex multiplication is accepted", worked);
    if (worked) reportMatrixTest("Complex multiplication result", actual, expected);

    // Test 4: power 2 from Example 2 in the project handout.
    A = Matrix{};
    expected = Matrix{};
    A.rows = 2; A.cols = 2;
    A.real[0][0] = 1; A.real[0][1] = -2.5f;
    A.real[1][0] = 4; A.real[1][1] = 5.2f;
    expected.rows = 2; expected.cols = 2;
    expected.real[0][0] = -9; expected.real[0][1] = -15.5f;
    expected.real[1][0] = 24.8f; expected.real[1][1] = 17.04f;

    worked = powerMatrix(A, 2, actual);
    reportConditionTest("Power 2 is accepted", worked);
    if (worked) reportMatrixTest("Power 2 result (project Example 2)", actual, expected);

    // Test 5: A^1 must return A.
    worked = powerMatrix(A, 1, actual);
    reportConditionTest("Power 1 is accepted", worked);
    if (worked) reportMatrixTest("Power 1 returns the original matrix", actual, A);

    // Test 6: A^3 for [1 2;0 1] is [1 6;0 1].
    A = Matrix{};
    expected = Matrix{};
    A.rows = 2; A.cols = 2;
    A.real[0][0] = 1; A.real[0][1] = 2;
    A.real[1][0] = 0; A.real[1][1] = 1;
    expected.rows = 2; expected.cols = 2;
    expected.real[0][0] = 1; expected.real[0][1] = 6;
    expected.real[1][0] = 0; expected.real[1][1] = 1;

    worked = powerMatrix(A, 3, actual);
    reportConditionTest("Power 3 is accepted", worked);
    if (worked) reportMatrixTest("Power 3 result", actual, expected);

    // Test 7: complex matrix power: (1+i)^2 = 2i.
    A = Matrix{};
    expected = Matrix{};
    A.rows = 1; A.cols = 1;
    A.real[0][0] = 1; A.imag[0][0] = 1;
    expected.rows = 1; expected.cols = 1;
    expected.imag[0][0] = 2;

    worked = powerMatrix(A, 2, actual);
    reportConditionTest("Complex matrix power is accepted", worked);
    if (worked) reportMatrixTest("Complex matrix power result", actual, expected);

    // Test 8: invalid matrix dimensions and invalid integer powers.
    A = Matrix{};
    A.rows = 2; A.cols = 3;
    reportConditionTest("Power of a non-square matrix is rejected", !powerMatrix(A, 2, actual));
    A.rows = 2; A.cols = 2;
    reportConditionTest("Power zero is rejected", !powerMatrix(A, 0, actual));
    reportConditionTest("Negative power is rejected", !powerMatrix(A, -2, actual));

    // Test 9: exponent input must be a positive integer with no extra text.
    int exponent = 0;
    reportConditionTest("Positive integer exponent text is accepted",
                        readExponent("3", exponent) && exponent == 3);
    reportConditionTest("Fractional exponent text is rejected", !readExponent("2.5", exponent));
    reportConditionTest("Zero exponent text is rejected", !readExponent("0", exponent));
    reportConditionTest("Negative exponent text is rejected", !readExponent("-1", exponent));

    cout << "Summary: " << passedTests << "/" << totalTests << " tests passed.\n";
    return (passedTests == totalTests) ? 0 : 1;
}
