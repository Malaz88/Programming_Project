#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <cctype>

using namespace std;

class Complex {
private:
    float real;
    float imaginary;
public:
    Complex() : real(0), imaginary(0) {}
    Complex(float x, float y) : real(x), imaginary(y) {}
    void setValue(float r, float i) { real = r; imaginary = i; }
    float getReal() const { return real; }
    float getImaginary() const { return imaginary; }
};

ostream& operator<<(ostream& out, const Complex& z) {
    float realPart = z.getReal();
    float imaginaryPart = z.getImaginary();
    if (std::abs(realPart) < 1e-6) realPart = 0;
    if (std::abs(imaginaryPart) < 1e-6) imaginaryPart = 0;
    if (imaginaryPart == 0) return out << realPart;
    if (realPart == 0) {
        if (imaginaryPart > 0) return out << "i" << imaginaryPart;
        else return out << "-i" << std::abs(imaginaryPart);
    }
    if (imaginaryPart > 0) return out << realPart << "+i" << imaginaryPart;
    else return out << realPart << "-i" << std::abs(imaginaryPart);
}

bool parse_float(const string& str, float& value) {
    if (str.empty() || isspace(static_cast<unsigned char>(str[0]))) return false;
    if (str == "+" || str == "-") return false;
    if (str.find_first_not_of("0123456789+-.eE") != string::npos) return false;
    try {
        size_t position = 0;
        value = std::stof(str, &position);
        return position == str.length();
    } catch (...) {
        return false;
    }
}

bool parse_Complex(const string& token, Complex& result) {
    if (token.empty()) return false;
    size_t i_position = token.find('i');
    if (i_position == string::npos) {
        float r = 0;
        if (!parse_float(token, r)) return false;
        result.setValue(r, 0);
        return true;
    }
    if (token.find('i', i_position + 1) != string::npos) return false;
    string real_number = token.substr(0, i_position);
    string imaginary_number = token.substr(i_position + 1);
    if (imaginary_number.empty() || imaginary_number[0] == '+' || imaginary_number[0] == '-') return false;
    float imaginary_magnitude = 0;
    if (!parse_float(imaginary_number, imaginary_magnitude)) return false;
    if (real_number.empty() || real_number == "+" || real_number == "-") {
        float sign = (real_number == "-") ? -1.0f : 1.0f;
        result.setValue(0, sign * imaginary_magnitude);
        return true;
    }
    char signChar = real_number.back();
    if (signChar != '+' && signChar != '-') return false;
    string realString = real_number.substr(0, real_number.length() - 1);
    float realValue = 0;
    if (!parse_float(realString, realValue)) return false;
    float sign = (signChar == '-') ? -1.0f : 1.0f;
    result.setValue(realValue, sign * imaginary_magnitude);
    return true;
}

bool read_matrix(Complex M[100][100], int& rows, int& cols) {
    string s;
    getline(cin, s);
    if (s.length() < 3) return false;
    if (s[0] != '[' || s[s.length() - 1] != ']') return false;
    for (int i = 1; i < (int)s.length() - 1; i++) {
        if (s[i] == '[' || s[i] == ']') return false;
    }
    string inner_part = s.substr(1, s.length() - 2);
    if (inner_part[0] == ';' || inner_part[inner_part.length() - 1] == ';') return false;
    stringstream rowSplitter(inner_part);
    string row;
    int rowCount = 0;
    int expected_column_count = -1;
    while (getline(rowSplitter, row, ';')) {
        if (rowCount >= 100) return false;
        stringstream tokenSplitter(row);
        string token;
        int columnCount = 0;
        while (tokenSplitter >> token) {
            if (columnCount >= 100) return false;
            Complex value;
            if (!parse_Complex(token, value)) return false;
            M[rowCount][columnCount] = value;
            columnCount++;
        }
        if (columnCount == 0) return false;
        if (expected_column_count == -1) {
            expected_column_count = columnCount;
        } else if (columnCount != expected_column_count) {
            return false;
        }
        rowCount++;
    }
    rows = rowCount;
    cols = expected_column_count;
    return true;
}


int main() {
    static Complex M[100][100];
    int rows = 0, cols = 0;

    istringstream Input(
        "[1 2;3 4]\n"                 // Valid 2x2 all real
        "[3+i4 -i2.5; i0.5 -7]\n"     // Valid 2x2 complex
        "[1 2; 3]\n"                  // jagged rows: should print error
        "1 2; 3 4\n"                  // missing brackets: should print error
        "[1 2; 3 4;]\n"               // trailing semicolon: should print error
        "[1 2+3i]\n"                  // incorrect format:'i' after magnitude: should print error
        "[]\n"                        // empty matrix: should print error
    );

    streambuf* origCin = cin.rdbuf(Input.rdbuf());

    for (int test = 1; test <= 7; test++) {
        cout << "Test " << test << ": ";
        if (read_matrix(M, rows, cols)) {
            cout << "VALID (" << rows << "x" << cols << ")\n";
            for (int r = 0; r < rows; r++) {
                for (int c = 0; c < cols; c++) {
                    cout << "  " << M[r][c];
                }
                cout << "\n";
            }
        } else {
            cout << "ERROR (rejected)\n";
        }
    }

    cin.rdbuf(origCin);
    return 0;
}
