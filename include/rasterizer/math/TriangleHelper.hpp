#include <tuple>
#include "rasterizer/math/Vector.hpp"
namespace rasterizer {
class TriangleHelper {
   public:
    static void orientTriangle(Vector2f& A, Vector2f& B, Vector2f& C) {
        float area = (B - A).cross(C - A);
        if (area < 0) {
            std::swap(B, C);  // 交换两个顶点，使三角形变为逆时针
        }
    }
    static float edgeFunc(Vector2f& A, Vector2f& B, Vector2f& P) {
        return (B - A).cross(P - A);
    }
    static auto barycentric(float e_ab, float e_bc, float e_ca, float area) {
        float gamma = e_ab / area;
        float beta = e_bc / area;
        float alpha = 1.0f - beta - gamma;
        return std::make_tuple(alpha, beta, gamma);
    }
};
}  // namespace rasterizer