// Member 2 test main: parseNumber and parseMatrix functions
#define main submitted_program_main
#include "main.cpp"
#undef main
#include "test_helpers.h"

int main() {
    TestResults tests;
    Complex value;

    tests.check("Parse real number", parseNumber("-2.5", value));
    tests.checkScalar("Parsed real value", value, Complex(-2.5f, 0));
    tests.check("Parse imaginary number", parseNumber("-i", value));
    tests.checkScalar("Parsed imaginary value", value, Complex(0, -1));
    tests.check("Parse complex number", parseNumber("2+3i", value));
    tests.checkScalar("Parsed complex value", value, Complex(2, 3));
    tests.check("Parse exponent-form complex number", parseNumber("1e-2-3e+1i", value));
    tests.checkScalar("Parsed exponent-form complex value", value, Complex(0.01f, -30));
    tests.check("Reject malformed number", !parseNumber("2x", value));

    Matrix matrix;
    bool parsed = parseMatrix("[1 -2.5;4 5.2]", matrix);
    tests.check("Parse matrix from project document", parsed);
    if (parsed) {
        tests.check("Parsed matrix dimensions", matrix.rows() == 2 && matrix.cols() == 2);
        tests.checkScalar("Parsed matrix element", matrix.at(1, 0), Complex(4, 0));
    }

    parsed = parseMatrix("[1+i -2i;3 4-5i]", matrix);
    tests.check("Parse complex matrix", parsed);
    if (parsed) {
        tests.checkScalar("Parsed complex matrix element", matrix.at(0, 0), Complex(1, 1));
        tests.checkScalar("Parsed pure imaginary matrix element", matrix.at(0, 1), Complex(0, -2));
    }

    tests.check("Reject inconsistent row lengths", !parseMatrix("[1 2;3]", matrix));
    tests.check("Reject invalid matrix element", !parseMatrix("[1 nope]", matrix));
    tests.check("Reject missing brackets", !parseMatrix("1 2;3 4", matrix));
    return tests.finish();
}
