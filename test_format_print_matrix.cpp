// Member 3 test main: formatReal, formatComplex and printMatrix functions
#define main submitted_program_main
#include "main.cpp"
#undef main
#include "test_helpers.h"

int main() {
    TestResults tests;
    tests.check("Format integral real value", formatReal(3.0) == "3");
    tests.check("Format and round real value", formatReal(1.23456) == "1.2346");
    tests.check("Remove trailing decimal zeroes", formatReal(2.5000) == "2.5");
    tests.check("Normalize negative zero", formatReal(-0.0000001) == "0");

    tests.check("Format real complex value", formatComplex(Complex(2.5f, 0)) == "2.5");
    tests.check("Format positive imaginary unit", formatComplex(Complex(0, 1)) == "i");
    tests.check("Format negative imaginary unit", formatComplex(Complex(0, -1)) == "-i");
    tests.check("Format complex value", formatComplex(Complex(2, -3)) == "2-3i");

    Matrix matrix(2, 2);
    matrix.at(0, 0) = Complex(1, 0);
    matrix.at(0, 1) = Complex(2, 3);
    matrix.at(1, 0) = Complex(0, -1);
    matrix.at(1, 1) = Complex(0, 0);

    std::ostringstream captured;
    std::streambuf* previousOutput = std::cout.rdbuf(captured.rdbuf());
    printMatrix(matrix);
    std::cout.rdbuf(previousOutput);
    tests.check("Print matrix in required format", captured.str() == "[1 2+3i;-i 0]\n");

    return tests.finish();
}
