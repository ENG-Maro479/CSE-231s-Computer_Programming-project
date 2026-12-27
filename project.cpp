#include <iomanip>
#include <complex>
#include <utility>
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

// 1. تحويل نص رقم عادي لـ float والتأكد إنه رقم صافي من غير حروف زيادة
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

// 2. قراءة عنصر واحد (سواء حقيقي أو تخيلي أو مركب كامل)
bool readNumber(string word, float &r, float &im) {
    // الحالة 1: رقم حقيقي عادي (آخر حرف مش 'i')
    if (word[word.length() - 1] != 'i') {
        im = 0;
        return textToFloat(word, r);
    }

    // نشيل حرف 'i' من الآخر
    string noI = word.substr(0, word.length() - 1);

    // ندور على '+' أو '-' في النص (بنبدأ من 1 عشان مناخدش إشارة أول رقم)
    int signPos = -1;
    for (int k = 1; k < noI.length(); k++) {
        if (noI[k] == '+' || noI[k] == '-') {
            signPos = k;
            break;
        }
    }

    // الحالة 2: تخيلي بس (زي 4i أو -2.5i أو i أو -i)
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

    // الحالة 3: مركب كامل (زي 3+4i أو -3-2.5i أو 3-i)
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

// 3. قراءة المصفوفة كاملة وفحص الأقواس والصفوف والأعمدة والحد الأقصى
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


#include <sstream>
#include <cmath>

static bool validSize(const Matrix &m) {
    return m.rows >= 1 && m.rows <= 100 && m.cols >= 1 && m.cols <= 100;
}

bool multiplyMatrix(const Matrix &A, const Matrix &B, Matrix &result) {
    if (!validSize(A) || !validSize(B) || A.cols != B.rows)
        return false;

    // Keep both inputs intact until every row has been calculated.
    Matrix temp = {};
    temp.rows = A.rows;
    temp.cols = B.cols;

    for (int i = 0; i < temp.rows; ++i) {
        for (int j = 0; j < temp.cols; ++j) {
            float realSum = 0, imagSum = 0;
            for (int k = 0; k < A.cols; ++k) {
                float a = A.real[i][k], b = A.imag[i][k];
                float c = B.real[k][j], d = B.imag[k][j];
                realSum += a * c - b * d;
                imagSum += a * d + b * c;
            }
            if (!std::isfinite(realSum) || !std::isfinite(imagSum))
                return false;
            temp.real[i][j] = realSum;
            temp.imag[i][j] = imagSum;
        }
    }
    result = temp;
    return true;
}

// Member 5 should pass the whole exponent line here before calling powerMatrix.
bool readExponent(const std::string &line, int &exponent) {
    std::istringstream input(line);
    int value;
    char extra;
    if (!(input >> value) || value <= 0 || (input >> extra))
        return false;
    exponent = value;
    return true;
}

bool powerMatrix(const Matrix &A, int exponent, Matrix &result) {
    if (!validSize(A) || A.rows != A.cols || exponent <= 0)
        return false;

    // Copy only the cells populated by readMatrix.
    Matrix base = {};
    base.rows = A.rows;
    base.cols = A.cols;
    for (int i = 0; i < A.rows; ++i) {
        for (int j = 0; j < A.cols; ++j) {
            base.real[i][j] = A.real[i][j];
            base.imag[i][j] = A.imag[i][j];
        }
    }

    // Start with one factor. For each remaining odd power, take one
    // factor out, then square the base and halve the remaining power.
    Matrix product = base;
    int remaining = exponent - 1;
    while (remaining > 0) {
        if (remaining % 2 == 1 && !multiplyMatrix(product, base, product))
            return false;
        remaining /= 2;
        if (remaining > 0 && !multiplyMatrix(base, base, base))
            return false;
    }
    result = product;
    return true;
}

// 1. جمع مصفوفتين (+)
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

// 2. طرح مصفوفتين (-)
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

// 3. نقل المصفوفة / Transpose (T)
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

// 4. تنسيق رقم عشري (بحد أقصى 4 أرقام عشرية ومن غير أصفار زيادة)
string formatFloat(float val) {
    if (fabs(val) < 0.00005f) {
        val = 0.0f;
    }

    ostringstream ss;
    ss << fixed << setprecision(4) << val;
    string s = ss.str();

    while (s.length() > 1 && s[s.length() - 1] == '0') {
        s.pop_back();
    }
    if (s.length() > 1 && s[s.length() - 1] == '.') {
        s.pop_back();
    }
    return s;
}

// 5. تنسيق عنصر واحد (حقيقي أو تخيلي أو مركب)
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

// 6. تحويل المصفوفة لنص بالشكل المطلوب [a b;c d]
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

// 7. طباعة المصفوفة
void printMatrix(const Matrix &m) {
    cout << matrixToString(m) << endl;
}

// 8. طباعة قيمة واحدة (للمحدّد D)
void printValue(float r, float im) {
    cout << formatComplex(r, im) << endl;
}

const int MAX_N = 100;
using Number = complex<float>;
using Work = complex<double>;

inline bool solve(const Matrix& A, int rows, int cols, char op, Number& det, Matrix& inv) {
    if (rows != cols || rows < 1 || rows > MAX_N) return false;
    if (op != 'D' && op != 'I') return false;
    int n = rows;

    Work aug[MAX_N][2 * MAX_N] = {};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            aug[i][j] = Work(A.real[i][j], A.imag[i][j]);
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

    inv.rows = n;
    inv.cols = n;
    for (int i = 0; i < n; i++) {
        Work divisor = aug[i][i];
        for (int k = 0; k < 2 * n; k++)
            aug[i][k] /= divisor;
        for (int j = 0; j < n; j++) {
            inv.real[i][j] = Number(aug[i][n + j]).real();
            inv.imag[i][j] = Number(aug[i][n + j]).imag();
        }
    }
    return true;
}

int main(){
    string operation;
    static Matrix A;
    string input;
    getline(cin,input);
    if (!readMatrix(input,A)){
        cout<<"ERROR" ;
        return 0;
    }
    getline(cin,operation);
    if(operation!= "+" && operation!="-" && operation!="*" && operation!="/" && operation!="^" && operation!="T" && operation!="D" && operation!="I"){
        cout<<"ERROR";
        return 0 ;
    }
    if (operation=="*"){
        static Matrix B; 
        static Matrix R;
        string input_2;
        getline(cin,input_2);
        if(!readMatrix(input_2,B)){
            cout<<"ERROR";
            return 0; 
        }
        if(multiplyMatrix(A,B,R)){
            printMatrix(R);
        }
        else
        {
            cout<<"ERROR";
        }
    }
    if(operation=="^"){
        static Matrix R;
        int power;
        string input_2;
        getline(cin,input_2);
        if(!readExponent(input_2,power)){
            cout<<"ERROR";
            return 0;
        }   
        if (!powerMatrix(A,power,R)){
            cout<<"ERROR";
            return 0;
        }
        printMatrix(R);
    }
    if(operation=="+"){
        static Matrix B; 
        static Matrix R;
        string input_2;
        getline(cin,input_2);
        if(!readMatrix(input_2,B)){
            cout<<"ERROR";
            return 0; 
        }
        if(addMatrices(A,B,R)){
            printMatrix(R); 
        }
        else
        {
            cout<<"ERROR";
        }
    }
    if(operation=="-"){
        static Matrix B; 
        static Matrix R;
        string input_2;
        getline(cin,input_2);
        if(!readMatrix(input_2,B)){
            cout<<"ERROR";
            return 0; 
        }
        if(subtractMatrices(A,B,R)){
            printMatrix(R); 
        }
        else
        {
            cout<<"ERROR";
        }
    }
    if(operation=="T"){
        static Matrix R;
        transposeMatrix(A,R);
        printMatrix(R);
    }
    if (operation=="/"){
        static Matrix B;
        static Matrix INV;
        static Matrix R;
        Number det; 
        string input_2;
        getline(cin,input_2);
        if(!readMatrix(input_2,B)){
            cout<<"ERROR";
            return 0;
        }
        if(!solve(B,B.rows,B.cols,'I',det,INV)){
            cout<<"ERROR";
            return 0;
        }
        if(!multiplyMatrix(A,INV,R)){
            cout<<"ERROR";
            return 0;
        }
        printMatrix(R);
    }
    if (operation=="D"){
        static Matrix R;
        Number det;
        if(!solve(A,A.rows,A.cols,'D',det,R)){
            cout<<"ERROR";
            return 0;
        }
        printValue(det.real(),det.imag());
    }
    if (operation=="I"){
        static Matrix R;
        Number det;
        if(!solve(A,A.rows,A.cols,'I',det,R)){
            cout<<"ERROR";
            return 0;
        }else{
            printMatrix(R);
        }
    }
    return 0;
}
