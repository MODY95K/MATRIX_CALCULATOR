// Member 1 test main: Matrix class and trim function
#define main submitted_program_main
#include "main.cpp"
#undef main
#include "test_helpers.h"

int main() {
    TestResults tests;

    Matrix matrix(2, 3);
    tests.check("Matrix row count", matrix.rows() == 2);
    tests.check("Matrix column count", matrix.cols() == 3);
    tests.checkScalar("Matrix values initialize to zero", matrix.at(0, 0), Complex(0, 0));

    matrix.at(0, 1) = Complex(2, 3);
    matrix.at(1, 1) = Complex(-4, 1);
    tests.checkScalar("Matrix element access", matrix.at(0, 1), Complex(2, 3));
    matrix.swapRows(0, 1);
    tests.checkScalar("Matrix row swap", matrix.at(0, 1), Complex(-4, 1));

    tests.check("Trim surrounding spaces", trim("  matrix  ") == "matrix");
    tests.check("Trim tabs and line breaks", trim("\t matrix \r\n") == "matrix");
    tests.check("Trim whitespace-only string", trim(" \t\r\n").empty());
    tests.check("Trim preserves interior spaces", trim(" first  second ") == "first  second");

    return tests.finish();
}
