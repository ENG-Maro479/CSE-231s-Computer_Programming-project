#include <iostream>
#include <complex>
#include <utility>
using namespace std;

const int MAX_N = 100;
using Number = complex<float>;
using Work = complex<double>;
bool solve(const Number A[][MAX_N], int rows, int cols, char op, Number& det, Number inv[][MAX_N]) {
    if (rows != cols || rows < 1 || rows > MAX_N) return false;
    if (op != 'D' && op != 'I') return false;
    int n = rows;

    Work aug[MAX_N][2 * MAX_N] = {};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            aug[i][j] = A[i][j];
        aug[i][n + i] = 1;
    }

    int sign = 1;
    for (int i = 0; i < n; i++) {
        if (abs(aug[i][i]) == 0) {
            int row = i + 1;
            while (row < n && abs(aug[row][i]) == 0)
                row++;

            if (row == n) {
                det = 0;
                return op == 'D';
            }
            swap(aug[i], aug[row]);
            sign = -sign;
        }

        for (int j = i + 1; j < n; j++) {
            Work factor = aug[j][i] / aug[i][i];
            for (int k = 0; k < 2 * n; k++)
                aug[j][k] -= factor * aug[i][k];
        }
    }

    Work product = sign;
    for (int i = 0; i < n; i++)
        product *= aug[i][i];
    det = Number(product);
    if (op == 'D') return true;

    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j < i; j++) {
            Work factor = aug[j][i] / aug[i][i];
            for (int k = 0; k < 2 * n; k++)
                aug[j][k] -= factor * aug[i][k];
        }
    }

    for (int i = 0; i < n; i++) {
        Work divisor = aug[i][i];
        for (int k = 0; k < 2 * n; k++)
            aug[i][k] /= divisor;
        for (int j = 0; j < n; j++)
            inv[i][j] = Number(aug[i][n + j]);
    }
    return true;
}

int main() {
    Number A[MAX_N][MAX_N] = {
        {{1, 1}, 2},
        {1, {0, 1}}
    };
    Number inv[MAX_N][MAX_N], det;
    const float EPS = 0.0001f;

    Number expectedDet = {-3, 1};
    cout << "Determinant\nExpected: " << expectedDet << "\n";
    bool detOK = solve(A, 2, 2, 'D', det, inv);
    if (detOK) cout << "Actual:   " << det << "\n";
    else cout << "Actual:   ERROR\n";
    detOK = detOK && abs(det - expectedDet) < EPS;
    cout << (detOK ? "PASS" : "FAIL") << "\n";

    Number expectedInv[2][2] = {
        {{0.1f, -0.3f}, {0.6f, 0.2f}},
        {{0.3f,  0.1f}, {-0.2f, -0.4f}}
    };
    cout << "\nInverse\nExpected:\n";
    for (int i = 0; i < 2; i++)
        cout << expectedInv[i][0] << "\t" << expectedInv[i][1] << "\n";

    cout << "Actual:\n";
    if (!solve(A, 2, 2, 'I', det, inv)) {
        cout << "ERROR\nFAIL\n";
        return 1;
    }
    bool invOK = true;
    for (int i = 0; i < 2; i++) {
        cout << inv[i][0] << "\t" << inv[i][1] << "\n";
        for (int j = 0; j < 2; j++)
            if (!(abs(inv[i][j] - expectedInv[i][j]) < EPS))
                invOK = false;
    }
    cout << (invOK ? "PASS" : "FAIL") << "\n";
    return detOK && invOK ? 0 : 1;
}
