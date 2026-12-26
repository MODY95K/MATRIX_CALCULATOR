// Member 5 test main: inverseMatrix and powerMatrix functions
#define main submitted_program_main
#include "main.cpp"
#undef main
#include "test_helpers.h"

int main() {
    TestResults tests;
    Matrix matrix;
    bool parsed = parseMatrix("[1 -2.5;4 5.2]", matrix);
    tests.check("Prepare inverse and power test matrix", parsed);
    if (!parsed) return tests.finish();

    tests.checkMatrix("Inverse from project document", inverseMatrix(matrix), "[0.3421 0.1645;-0.2632 0.0658]");
    tests.checkMatrix("Matrix power 2", powerMatrix(matrix, 2), "[-9 -15.5;24.8 17.04]");
    tests.checkMatrix("Matrix power 1", powerMatrix(matrix, 1), "[1 -2.5;4 5.2]");

    Matrix complexMatrix;
    parseMatrix("[i 0;0 2]", complexMatrix);
    tests.checkMatrix("Inverse of complex matrix", inverseMatrix(complexMatrix), "[-i 0;0 0.5]");
    tests.checkError("Reject inverse of singular matrix", [&] {
        Matrix singular;
        parseMatrix("[1 2;2 4]", singular);
        inverseMatrix(singular);
    });
    tests.checkError("Reject inverse of non-square matrix", [&] {
        inverseMatrix(Matrix(2, 3));
    });
    tests.checkError("Reject power of non-square matrix", [&] {
        powerMatrix(Matrix(2, 3), 2);
    });
    tests.checkError("Reject non-positive power", [&] {
        powerMatrix(matrix, 0);
    });
    return tests.finish();
}
