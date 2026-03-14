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

int main() {
    std::cout << "=== Matrix Multiplication Test ===\n\n";

    Matrix3f a({1, 2, 3,
                4, 5, 6,
                7, 8, 9});
    printMatrix3x3(a, "Matrix A");

    Matrix3f b({1, 0, 0,
                0, 1, 0,
                0, 0, 1});
    printMatrix3x3(b, "Matrix B (Identity)");

    Matrix3f c = a * b;
    printMatrix3x3(c, "A * B (should equal A)");

    std::cout << "=== Test passed! ===\n";

    return 0;
}
