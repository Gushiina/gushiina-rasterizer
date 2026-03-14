#include <iostream>
#include "rasterizer/math/Matrix.hpp"

using namespace rasterizer;

void printMatrix3x3(const Matrix3f& mat, const char* name) {
    std::cout << name << ":\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << mat(i, j) << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void printMatrix3x3t(const Matrix<float, 3, 3>& mat, const char* name) {
    std::cout << name << ":\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << mat(i, j) << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

int main() {
    std::cout << "=== Matrix Transpose Test ===\n\n";

    Matrix3f a({1, 2, 3,
                4, 5, 6,
                7, 8, 9});
    printMatrix3x3(a, "Matrix A");

    auto at = a.transpose();
    printMatrix3x3t(at, "A.transpose()");

    std::cout << "=== Test passed! ===\n";

    return 0;
}
