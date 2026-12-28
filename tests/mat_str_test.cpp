// Name: Hussein Mohamed Ahmed
// Code: 2500248

#include <iostream>
#include <string>
#include <sstream>
using namespace std;

class Matrix {
    public:
    int rows;
    int cols;
    float real[100][100];
    float imag[100][100];
};


bool textToFloat(string text, float &num) {
    if (text.empty()) {
        return false;
    }

    stringstream reader(text);

    if (!(reader >> num)) {
        return false;
    }

    char extra;
    if (reader >> extra) {
        return false;
    }

    return true;
}


bool readNumber(string word, float &r, float &im) {
   
    if (word[word.length() - 1] != 'i') {
        im = 0;
        return textToFloat(word, r);
    }

    
    string noI = word.substr(0, word.length() - 1);

    int signPos = -1;
    for (int k = 1; k < noI.length(); k++) {
        if (noI[k] == '+' || noI[k] == '-') {
            signPos = k;
            break;
        }
    }

    
    if (signPos == -1) {
        r = 0;
        if (noI == "" || noI == "+") {
            im = 1;
            return true;
        }
        if (noI == "-") {
            im = -1;
            return true;
        }
        return textToFloat(noI, im);
    }

    
    string realText = noI.substr(0, signPos);
    string imagText = noI.substr(signPos);

    if (!textToFloat(realText, r)) {
        return false;
    }

    if (imagText == "+") {
        im = 1;
        return true;
    }
    if (imagText == "-") {
        im = -1;
        return true;
    }
    return textToFloat(imagText, im);
}


bool readMatrix(string line, Matrix &mat) {
    if (line.length() < 3) {
        return false;
    }

    if (line[0] != '[' || line[line.length() - 1] != ']') {
        return false;
    }

    string inside = line.substr(1, line.length() - 2);

    if (inside[0] == ';' || inside[inside.length() - 1] == ';') {
        return false;
    }

    stringstream allRows(inside);
    string rowText;
    int rowCount = 0;
    int expectedCols = 0;

    while (getline(allRows, rowText, ';')) {
        if (rowCount >= 100) {
            return false;
        }

        stringstream oneRow(rowText);
        string word;
        int colCount = 0;

        while (oneRow >> word) {
            if (colCount >= 100) {
                return false;
            }

            if (!readNumber(word, mat.real[rowCount][colCount], mat.imag[rowCount][colCount])) {
                return false;
            }

            colCount++;
        }

        if (colCount == 0) {
            return false;
        }

        if (rowCount == 0) {
            expectedCols = colCount;
        }
        else if (colCount != expectedCols) {
            return false;
        }

        rowCount++;
    }

    mat.rows = rowCount;
    mat.cols = expectedCols;
    return true;
}

int main() {
    Matrix m;
    bool ok;

    // ---------------------------------------------------
    // Test 1: مثال 7 (إدخال سليم: صفين و 3 أعمدة)
    // ---------------------------------------------------
    string test1 = "[1 -2.5 10;4 5.2 12]";
    ok = readMatrix(test1, m);
    cout << "Test 1 : " << test1 << endl;
    cout << "Expected: Valid, rows = 2, cols = 3, m[0][1] = -2.5" << endl;
    if (ok) {
        cout << "Actual: Valid, rows = " << m.rows << ", cols = " << m.cols
             << ", m[0][1] = " << m.real[0][1] << endl;
    } else {
        cout << "Actual:   ERROR" << endl;
    }
    if (ok && m.rows == 2 && m.cols == 3 && m.real[0][1] == -2.5f) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    cout << endl;

    // ---------------------------------------------------
    // Test 2: مثال 6 (صف ناقص / اختلاف عدد الأعمدة -> ERROR)
    // ---------------------------------------------------
    string test2 = "[1 -2.5 10;4 5.2]";
    ok = readMatrix(test2, m);
    cout << "Test 2 : " << test2 << endl;
    cout << "Expected: ERROR" << endl;
    if (ok) cout << "Actual: Valid" << endl;
    else cout << "Actual: ERROR" << endl;
    if (!ok) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    cout << endl;

    // ---------------------------------------------------
    // Test 3: مصفوفة أعداد مركبة وتخيلية وسالبة
    // ---------------------------------------------------
    string test3 = "[-2.5 3+4i;-i 7]";
    ok = readMatrix(test3, m);
    cout << "Test 3 (Complex): " << test3 << endl;
    cout << "Expected: Valid, rows = 2, cols = 2, m[0][1] = 3 + 4i, m[1][0] = 0 + -1i" << endl;
    if (ok) {
        cout << "Actual:   Valid, rows = " << m.rows << ", cols = " << m.cols
             << ", m[0][1] = " << m.real[0][1] << " + " << m.imag[0][1] << "i"
             << ", m[1][0] = " << m.real[1][0] << " + " << m.imag[1][0] << "i" << endl;
    } else {
        cout << "Actual:   ERROR" << endl;
    }
    if (ok && m.rows == 2 && m.cols == 2 &&
        m.real[0][1] == 3 && m.imag[0][1] == 4 &&
        m.real[1][0] == 0 && m.imag[1][0] == -1) cout << "PASS" << endl;
    else cout << "FAIL" << endl;
    cout << endl;

    // ---------------------------------------------------
    // Test 4: رمز غير متوقع جوه عنصر (12x -> ERROR)
    // ---------------------------------------------------
    string test4 = "[1 12x;3 4]";
    ok = readMatrix(test4, m);
    cout << "Test 4 (Invalid Char): " << test4 << endl;
    cout << "Expected: ERROR" << endl;
    if (ok) cout << "Actual: Valid" << endl;
    else cout << "Actual: ERROR" << endl;
    if (!ok) cout << "PASS" << endl;
    else cout << "FAIL" << endl;

    return 0;
}