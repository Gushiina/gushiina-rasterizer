#pragma once
#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"

namespace rasterizer {

class Transform {
   public:
    // Model
    static Matrix4f identity();
    static Matrix4f translation(float x, float y, float z);
    static Matrix4f scale(float s);
    static Matrix4f scale(float x, float y, float z);
    static Matrix4f scale_x(float sx);
    static Matrix4f scale_y(float sy);
    static Matrix4f scale_z(float sz);
    static Matrix4f rotation_x(float angle);
    static Matrix4f rotation_y(float angle);
    static Matrix4f rotation_z(float angle);
    // View
    static Matrix4f lookAt(const Vector3f& position,
                           const Vector3f& target,
                           const Vector3f& up);
    // Projection
    static Matrix4f perspective(float fov, float aspect, float near, float far);
};

}  // namespace rasterizer
