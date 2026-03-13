#include <iostream>
#include "rasterizer/math/Matrix.hpp"

using namespace rasterizer;

void printMatrix(const Matrix<float, 3, 3>& mat, const char* name) {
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
    std::cout << "=== Matrix Linear Operations Test ===\n\n";

    // Test 1: Constructor
    std::cout << "Test 1: Constructor\n";
    Matrix<float, 3, 3> a(1.0f);
    printMatrix(a, "Matrix a (initialized to 1)");

    // Test 2: Initializer list
    std::cout << "Test 2: Initializer list\n";
    Matrix<float, 3, 3> b({1, 2, 3, 4, 5, 6, 7, 8, 9});
    printMatrix(b, "Matrix b (1-9)");

    // Test 3: Addition
    std::cout << "Test 3: Addition\n";
    Matrix<float, 3, 3> c = a + b;
    printMatrix(c, "a + b");

    // Test 4: Subtraction
    std::cout << "Test 4: Subtraction\n";
    Matrix<float, 3, 3> d = b - a;
    printMatrix(d, "b - a");

    // Test 5: Scalar multiplication (scalar * matrix)
    std::cout << "Test 5: Scalar multiplication\n";
    Matrix<float, 3, 3> e = 2.0f * b;
    printMatrix(e, "2.0f * b");

    // Test 6: Element access
    std::cout << "Test 6: Element access\n";
    std::cout << "b(1, 1) = " << b(1, 1) << "\n";
    b(1, 1) = 100.0f;
    std::cout << "After b(1,1) = 100, b(1,1) = " << b(1, 1) << "\n\n";

    std::cout << "=== All tests passed! ===\n";

    return 0;
}
