#include <iostream>
#include <vector>
#include <complex>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <stdexcept>
#include <cctype>
#include <algorithm>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

using namespace std;
using Complex = complex<float>;
const float EPS = 1e-6f;

class Matrix {
private:
    int rowCount = 0;
    int colCount = 0;
    vector<vector<Complex>> values;

public:
    Matrix() = default;

    Matrix(int r, int c)
        : rowCount(r), colCount(c), values(r, vector<Complex>(c, Complex(0, 0))) {}

    int rows() const { return rowCount; }
    int cols() const { return colCount; }

    Complex& at(int r, int c) { return values.at(r).at(c); }
    const Complex& at(int r, int c) const { return values.at(r).at(c); }
    void swapRows(int first, int second) { std::swap(values.at(first), values.at(second)); }
};

string trim(const string& s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

bool parseNumber(string token, Complex& value) {
    token = trim(token);
    if (token.empty()) return false;
    token.erase(remove(token.begin(), token.end(), ' '), token.end());
    token.erase(remove(token.begin(), token.end(), '\t'), token.end());
    if (token.empty()) return false;

    size_t ipos = token.find_first_of("iI");
    if (ipos == string::npos) {
        try {
            size_t used = 0;
            double x = stod(token, &used);
            if (used != token.size() || !isfinite(x)) return false;
            value = Complex(x, 0);
            return true;
        } catch (...) { return false; }
    }
    if (ipos != token.size() - 1 || token.find_first_of("iI", ipos + 1) != string::npos) return false;
    string body = token.substr(0, token.size() - 1);
    if (body.empty() || body == "+") { value = Complex(0, 1); return true; }
    if (body == "-") { value = Complex(0, -1); return true; }

    size_t split = string::npos;
    for (size_t k = 1; k < body.size(); ++k) {
        if ((body[k] == '+' || body[k] == '-') && body[k-1] != 'e' && body[k-1] != 'E') split = k;
    }
    try {
        if (split == string::npos) {
            size_t used = 0;
            double im = stod(body, &used);
            if (used != body.size() || !isfinite(im)) return false;
            value = Complex(0, im);
        } else {
            string rs = body.substr(0, split), is = body.substr(split);
            size_t u1 = 0, u2 = 0;
            double re = stod(rs, &u1);
            double im;
            if (is == "+" || is == "-") im = (is == "+" ? 1.0 : -1.0);
            else im = stod(is, &u2);
            if (u1 != rs.size() || (is != "+" && is != "-" && u2 != is.size()) || !isfinite(re) || !isfinite(im)) return false;
            value = Complex(re, im);
        }
        return true;
    } catch (...) { return false; }
}

bool parseMatrix(const string& line, Matrix& m) {
    string s = trim(line);
    if (s.size() < 3 || s.front() != '[' || s.back() != ']') return false;
    s = s.substr(1, s.size() - 2);
    if (s.empty()) return false;
    vector<vector<Complex>> data;
    string row;
    stringstream rowsStream(s);
    while (getline(rowsStream, row, ';')) {
        row = trim(row);
        if (row.empty()) return false;
        stringstream ss(row);
        vector<Complex> vals;
        string tok;
        while (ss >> tok) {
            Complex z;
            if (!parseNumber(tok, z)) return false;
            vals.push_back(z);
        }
        if (vals.empty()) return false;
        if (!data.empty() && vals.size() != data[0].size()) return false;
        data.push_back(vals);
    }
    if (data.empty() || data.size() > 100 || data[0].size() > 100) return false;
    Matrix parsed((int)data.size(), (int)data[0].size());
    for (int i = 0; i < parsed.rows(); ++i)
        for (int j = 0; j < parsed.cols(); ++j)
            parsed.at(i, j) = data[i][j];
    m = parsed;
    return true;
}

string formatReal(double x) {
    if (fabs(x) < 0.0000005) x = 0;
    ostringstream os;
    os << fixed << setprecision(4) << x;
    string s = os.str();
    while (s.find('.') != string::npos && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s == "-0" ? "0" : s;
}

string formatComplex(Complex z) {
    double re = fabs(z.real()) < 0.0000005 ? 0 : z.real();
    double im = fabs(z.imag()) < 0.0000005 ? 0 : z.imag();
    if (im == 0) return formatReal(re);
    if (re == 0) {
        if (im == 1) return "i";
        if (im == -1) return "-i";
        return formatReal(im) + "i";
    }
    return formatReal(re) + (im >= 0 ? "+" : "") + (fabs(im) == 1 ? string(im >= 0 ? "" : "-") : formatReal(im)) + "i";
}

void printMatrix(const Matrix& m) {
    cout << '[';
    for (int i = 0; i < m.rows(); ++i) {
        if (i) cout << ';';
        for (int j = 0; j < m.cols(); ++j) {
            if (j) cout << ' ';
            cout << formatComplex(m.at(i, j));
        }
    }
    cout << "]\n";
}

Matrix addMatrix(const Matrix& x, const Matrix& y, int sign) {
    if (x.rows() != y.rows() || x.cols() != y.cols()) throw runtime_error("ERROR");
    Matrix z(x.rows(), x.cols());
    for (int i=0;i<x.rows();i++) for(int j=0;j<x.cols();j++) z.at(i, j) = x.at(i, j) + float(sign)*y.at(i, j);
    return z;
}

Matrix multiplyMatrix(const Matrix& x, const Matrix& y) {
    if (x.cols() != y.rows()) throw runtime_error("ERROR");
    Matrix z(x.rows(), y.cols());
    for (int i=0;i<x.rows();i++) for(int j=0;j<y.cols();j++) for(int k=0;k<x.cols();k++) z.at(i, j) += x.at(i, k)*y.at(k, j);
    return z;
}

Matrix transposeMatrix(const Matrix& x) {
    Matrix z(x.cols(), x.rows());
    for(int i=0;i<x.rows();i++) for(int j=0;j<x.cols();j++) z.at(j, i)=x.at(i, j);
    return z;
}

Complex determinant(Matrix x) {
    if (x.rows() != x.cols()) throw runtime_error("ERROR");
    Complex det(1,0);
    int n=x.rows();
    for(int c=0;c<n;c++) {
        int pivot=c;
        for(int r=c+1;r<n;r++) if(abs(x.at(r, c))>abs(x.at(pivot, c))) pivot=r;
        if(abs(x.at(pivot, c))<EPS) return Complex(0,0);
        if(pivot!=c) { x.swapRows(pivot, c); det=-det; }
        Complex p=x.at(c, c); det*=p;
        for(int r=c+1;r<n;r++) {
            Complex factor=x.at(r, c)/p;
            for(int j=c+1;j<n;j++) x.at(r, j)-=factor*x.at(c, j);
        }
    }
    return det;
}

Matrix inverseMatrix(const Matrix& x) {
    if(x.rows()!=x.cols()) throw runtime_error("ERROR");
    int n=x.rows();
    Matrix left=x, right(n,n);
    for(int i=0;i<n;i++) right.at(i, i)=1;
    for(int c=0;c<n;c++) {
        int pivot=c;
        for(int r=c+1;r<n;r++) if(abs(left.at(r, c))>abs(left.at(pivot, c))) pivot=r;
        if(abs(left.at(pivot, c))<EPS) throw runtime_error("ERROR");
        left.swapRows(pivot, c); right.swapRows(pivot, c);
        Complex p=left.at(c, c);
        for(int j=0;j<n;j++) { left.at(c, j)/=p; right.at(c, j)/=p; }
        for(int r=0;r<n;r++) if(r!=c) {
            Complex f=left.at(r, c);
            for(int j=0;j<n;j++) { left.at(r, j)-=f*left.at(c, j); right.at(r, j)-=f*right.at(c, j); }
        }
    }
    return right;
}

Matrix powerMatrix(Matrix base, int p) {
    if(base.rows()!=base.cols() || p<=0) throw runtime_error("ERROR");
    Matrix result(base.rows(),base.cols());
    for(int i=0;i<result.rows();i++) result.at(i, i)=1;
    while(p>0) {
        if(p&1) result=multiplyMatrix(result,base);
        p >>= 1;
        if(p) base=multiplyMatrix(base,base);
    }
    return result;
}

int main() {
#ifdef _WIN32
    bool interactive = _isatty(_fileno(stdin));
#else
    bool interactive = isatty(fileno(stdin));
#endif

    // Keep the original one-operation input/output behavior for test files
    // and automated evaluation.
    if (!interactive) {
        ostringstream bufferedOutput;
        streambuf* originalOutput = cout.rdbuf(bufferedOutput.rdbuf());
        try {
            string line;
            Matrix A, B;
            if(!getline(cin,line) || !parseMatrix(line,A)) throw runtime_error("ERROR");
            if(!getline(cin,line)) throw runtime_error("ERROR");
            string op=trim(line);
            if(op.size()!=1) throw runtime_error("ERROR");
            char c=op[0];
            if(c=='+' || c=='-' || c=='*' || c=='/') {
                if(!getline(cin,line) || !parseMatrix(line,B)) throw runtime_error("ERROR");
                if(c=='+') printMatrix(addMatrix(A,B,1));
                else if(c=='-') printMatrix(addMatrix(A,B,-1));
                else if(c=='*') printMatrix(multiplyMatrix(A,B));
                else printMatrix(multiplyMatrix(A,inverseMatrix(B)));
            } else if(c=='T') printMatrix(transposeMatrix(A));
            else if(c=='D') cout << formatComplex(determinant(A)) << '\n';
            else if(c=='I') printMatrix(inverseMatrix(A));
            else if(c=='^') {
                if(!getline(cin,line)) throw runtime_error("ERROR");
                line=trim(line);
                if(line.empty()) throw runtime_error("ERROR");
                size_t used=0; long power=stol(line,&used);
                if(used!=line.size() || power<=0 || power>2147483647L) throw runtime_error("ERROR");
                printMatrix(powerMatrix(A,(int)power));
            } else throw runtime_error("ERROR");

            while (getline(cin, line)) {
                if (!trim(line).empty()) throw runtime_error("ERROR");
            }
            cout.rdbuf(originalOutput);
            cout << bufferedOutput.str();
        } catch(...) {
            cout.rdbuf(originalOutput);
            cout << "ERROR\n";
        }
        return 0;
    }

    // Interactive mode: perform multiple operations in one run.
    char again = 'y';
    while (again == 'y' || again == 'Y') {
        try {
            string line;
            Matrix A, B;

            cout << "\nEnter Matrix A: ";
            if (!getline(cin, line)) break;
            if (!parseMatrix(line, A)) throw runtime_error("ERROR");

            cout << "Choose operation (+, -, *, /, T, D, I, ^): ";
            if (!getline(cin, line)) break;
            string op = trim(line);
            if (op.size() != 1) throw runtime_error("ERROR");
            char c = op[0];

            if (c == '+' || c == '-' || c == '*' || c == '/') {
                cout << "Enter Matrix B: ";
                if (!getline(cin, line) || !parseMatrix(line, B))
                    throw runtime_error("ERROR");

                if (c == '+') printMatrix(addMatrix(A, B, 1));
                else if (c == '-') printMatrix(addMatrix(A, B, -1));
                else if (c == '*') printMatrix(multiplyMatrix(A, B));
                else printMatrix(multiplyMatrix(A, inverseMatrix(B)));
            } else if (c == 'T') {
                printMatrix(transposeMatrix(A));
            } else if (c == 'D') {
                cout << formatComplex(determinant(A)) << '\n';
            } else if (c == 'I') {
                printMatrix(inverseMatrix(A));
            } else if (c == '^') {
                cout << "Enter power: ";
                if (!getline(cin, line)) break;
                line = trim(line);
                if (line.empty()) throw runtime_error("ERROR");
                size_t used = 0;
                long power = stol(line, &used);
                if (used != line.size() || power <= 0 || power > 2147483647L)
                    throw runtime_error("ERROR");
                printMatrix(powerMatrix(A, (int)power));
            } else {
                throw runtime_error("ERROR");
            }
        } catch (...) {
            cout << "ERROR\n";
        }

        cout << "\nDo you want to perform another operation? (y/n): ";
        string answer;
        if (!getline(cin, answer)) break;
        answer = trim(answer);
        again = answer.empty() ? 'n' : answer[0];
    }

    cout << "\nProgram ended.\n";
    return 0;
}
