// Member 4 test main: addMatrix, multiplyMatrix, transposeMatrix and determinant
#define main submitted_program_main
#include "main.cpp"
#undef main
#include "test_helpers.h"

int main() {
    TestResults tests;
    Matrix first, second;
    bool firstParsed = parseMatrix("[1 2;3 4]", first);
    bool secondParsed = parseMatrix("[5 6;7 8]", second);
    tests.check("Prepare arithmetic test matrices", firstParsed && secondParsed);
    if (!firstParsed || !secondParsed) return tests.finish();

    tests.checkMatrix("Add matrices", addMatrix(first, second, 1), "[6 8;10 12]");
    tests.checkMatrix("Subtract matrices", addMatrix(second, first, -1), "[4 4;4 4]");
    tests.checkMatrix("Multiply matrices", multiplyMatrix(first, second), "[19 22;43 50]");
    tests.checkMatrix("Transpose matrix", transposeMatrix(first), "[1 3;2 4]");
    tests.checkScalar("Determinant", determinant(first), Complex(-2, 0));
    tests.checkError("Reject addition with mismatched dimensions", [&] {
        addMatrix(first, Matrix(1, 2), 1);
    });
    tests.checkError("Reject multiplication with incompatible dimensions", [&] {
        multiplyMatrix(first, Matrix(1, 2));
    });

    Matrix complexFirst, complexSecond;
    parseMatrix("[1+i 2]", complexFirst);
    parseMatrix("[2-i;3i]", complexSecond);
    tests.checkMatrix("Multiply complex matrices", multiplyMatrix(complexFirst, complexSecond), "[3+7i]");
    Matrix complexSquare;
    parseMatrix("[1+i 2;3 4-i]", complexSquare);
    tests.checkScalar("Complex determinant", determinant(complexSquare), Complex(-1, 3));
    tests.checkError("Reject determinant of a non-square matrix", [&] {
        determinant(Matrix(2, 3));
    });
    return tests.finish();
}
