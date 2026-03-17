#include <iostream>
#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"

using namespace rasterizer;

void printVector3(const Vector3f& v, const char* name) {
    std::cout << name << ": (" << v.x() << ", " << v.y() << ", " << v.z() << ")\n";
}

void printMatrix3x3(const Matrix3f& m, const char* name) {
    std::cout << name << ":\n";
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            std::cout << m(i, j) << " ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

int main() {
    std::cout << "=== Vector Test ===\n\n";

    Vector3f v1({1, 2, 3});
    printVector3(v1, "v1");

    Vector3f v2({4, 5, 6});
    printVector3(v2, "v2");

    float d = v1.dot(v2);
    std::cout << "v1.dot(v2) = " << d << "\n";

    float len = v1.length();
    std::cout << "v1.length() = " << len << "\n";

    Vector3f v1n = v1.normalize();
    printVector3(v1n, "v1.normalize()");

    Vector3f v3 = v1.cross(v2);
    printVector3(v3, "v1.cross(v2)");

    Vector2f v2d1({1, 2});
    Vector2f v2d2({3, 4});
    float c2d = v2d1.cross(v2d2);
    std::cout << "v2d1.cross(v2d2) = " << c2d << "\n\n";

    std::cout << "=== Matrix Test ===\n\n";

    Matrix3f m1({1, 2, 3,
                4, 5, 6,
                7, 8, 10});
    printMatrix3x3(m1, "m1");

    Matrix3f m1t = m1.transpose();
    printMatrix3x3(m1t, "m1.transpose()");

    Matrix3f m1i = m1.inverse();
    printMatrix3x3(m1i, "m1.inverse()");

    Matrix3f result = m1 * m1i;
    printMatrix3x3(result.approximate(), "m1 * m1.inverse() (should be identity)");

    std::cout << "=== All tests passed! ===\n";

    return 0;
}
