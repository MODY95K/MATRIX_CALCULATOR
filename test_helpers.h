#pragma once
#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

class TestResults {
    int passed = 0;
    int failed = 0;

    std::string matrixText(const Matrix& matrix) const {
        std::ostringstream output;
        output << '[';
        for (int row = 0; row < matrix.rows(); ++row) {
            if (row != 0) output << ';';
            for (int column = 0; column < matrix.cols(); ++column) {
                if (column != 0) output << ' ';
                output << formatComplex(matrix.at(row, column));
            }
        }
        output << ']';
        return output.str();
    }

public:
    bool check(const std::string& name, bool success) {
        std::cout << name << ": " << (success ? "PASS" : "FAIL") << '\n';
        if (success) ++passed;
        else ++failed;
        return success;
    }

    bool checkMatrix(const std::string& name, const Matrix& actual, const std::string& expectedText) {
        Matrix expected;
        bool success = parseMatrix(expectedText, expected)
            && actual.rows() == expected.rows()
            && actual.cols() == expected.cols();
        if (success) {
            for (int row = 0; row < actual.rows() && success; ++row) {
                for (int column = 0; column < actual.cols(); ++column) {
                    if (std::abs(actual.at(row, column) - expected.at(row, column)) > 0.0001f) {
                        success = false;
                        break;
                    }
                }
            }
        }
        std::cout << name << "\n  Expected: " << expectedText
                  << "\n  Actual:   " << matrixText(actual)
                  << "\n  Result:   " << (success ? "PASS" : "FAIL") << '\n';
        if (success) ++passed;
        else ++failed;
        return success;
    }

    bool checkScalar(const std::string& name, Complex actual, Complex expected) {
        bool success = std::abs(actual - expected) <= 0.0001f;
        std::cout << name << "\n  Expected: " << formatComplex(expected)
                  << "\n  Actual:   " << formatComplex(actual)
                  << "\n  Result:   " << (success ? "PASS" : "FAIL") << '\n';
        if (success) ++passed;
        else ++failed;
        return success;
    }

    template <typename Operation>
    bool checkError(const std::string& name, Operation operation) {
        bool raisedError = false;
        try {
            operation();
        } catch (const std::runtime_error&) {
            raisedError = true;
        }
        return check(name, raisedError);
    }

    int finish() const {
        std::cout << "Summary: " << passed << " passed, " << failed << " failed\n";
        return failed == 0 ? 0 : 1;
    }
};
