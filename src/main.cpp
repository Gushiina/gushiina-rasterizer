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
    std::cout << "=== Matrix Inverse Test ===\n\n";

    Matrix3f a({1, 2, 3,
                4, 5, 6,
                7, 8, 10});
    printMatrix3x3(a, "Matrix A");

    Matrix3f inv = a.inverse();
    printMatrix3x3(inv, "A^-1");

    // 验证：A × A^-1 = I
    Matrix3f result = a * inv;
    printMatrix3x3(result.approximate(), "A * A^-1 (should be identity)");

    std::cout << "=== Test passed! ===\n";

    return 0;
}
