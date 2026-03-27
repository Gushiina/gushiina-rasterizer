#pragma once

#include <cmath>

#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"

namespace rasterizer {

class Transform {
   public:
    // Model
    static Matrix4f identity() {
        Matrix4f m;
        m(0, 0) = 1;  m(0, 1) = 0;  m(0, 2) = 0;  m(0, 3) = 0;
        m(1, 0) = 0;  m(1, 1) = 1;  m(1, 2) = 0;  m(1, 3) = 0;
        m(2, 0) = 0;  m(2, 1) = 0;  m(2, 2) = 1;  m(2, 3) = 0;
        m(3, 0) = 0;  m(3, 1) = 0;  m(3, 2) = 0;  m(3, 3) = 1;
        return m;
    }

    static Matrix4f translation(float tx, float ty, float tz) {
        Matrix4f m;
        m(0, 0) = 1;  m(0, 1) = 0;  m(0, 2) = 0;  m(0, 3) = tx;
        m(1, 0) = 0;  m(1, 1) = 1;  m(1, 2) = 0;  m(1, 3) = ty;
        m(2, 0) = 0;  m(2, 1) = 0;  m(2, 2) = 1;  m(2, 3) = tz;
        m(3, 0) = 0;  m(3, 1) = 0;  m(3, 2) = 0;  m(3, 3) = 1;
        return m;
    }

    static Matrix4f scale(float sx, float sy, float sz) {
        Matrix4f m;
        m(0, 0) = sx;  m(0, 1) = 0;   m(0, 2) = 0;   m(0, 3) = 0;
        m(1, 0) = 0;   m(1, 1) = sy;  m(1, 2) = 0;   m(1, 3) = 0;
        m(2, 0) = 0;   m(2, 1) = 0;   m(2, 2) = sz;  m(2, 3) = 0;
        m(3, 0) = 0;   m(3, 1) = 0;   m(3, 2) = 0;   m(3, 3) = 1;
        return m;
    }

    static Matrix4f scale(float s) {
        return scale(s, s, s);
    }

    static Matrix4f scale_x(float sx) {
        return scale(sx, 1, 1);
    }

    static Matrix4f scale_y(float sy) {
        return scale(1, sy, 1);
    }

    static Matrix4f scale_z(float sz) {
        return scale(1, 1, sz);
    }

    static Matrix4f rotation_x(float angle) {
        float c = std::cos(angle);
        float s = std::sin(angle);
        Matrix4f m;
        m(0, 0) = 1;  m(0, 1) = 0;   m(0, 2) = 0;   m(0, 3) = 0;
        m(1, 0) = 0;  m(1, 1) = c;   m(1, 2) = -s;  m(1, 3) = 0;
        m(2, 0) = 0;  m(2, 1) = s;   m(2, 2) = c;   m(2, 3) = 0;
        m(3, 0) = 0;  m(3, 1) = 0;   m(3, 2) = 0;   m(3, 3) = 1;
        return m;
    }

    static Matrix4f rotation_y(float angle) {
        float c = std::cos(angle);
        float s = std::sin(angle);
        Matrix4f m;
        m(0, 0) = c;   m(0, 1) = 0;  m(0, 2) = s;   m(0, 3) = 0;
        m(1, 0) = 0;   m(1, 1) = 1;  m(1, 2) = 0;   m(1, 3) = 0;
        m(2, 0) = -s;  m(2, 1) = 0;  m(2, 2) = c;   m(2, 3) = 0;
        m(3, 0) = 0;   m(3, 1) = 0;  m(3, 2) = 0;   m(3, 3) = 1;
        return m;
    }

    static Matrix4f rotation_z(float angle) {
        float c = std::cos(angle);
        float s = std::sin(angle);
        Matrix4f m;
        m(0, 0) = c;   m(0, 1) = -s;  m(0, 2) = 0;  m(0, 3) = 0;
        m(1, 0) = s;   m(1, 1) = c;   m(1, 2) = 0;  m(1, 3) = 0;
        m(2, 0) = 0;   m(2, 1) = 0;   m(2, 2) = 1;  m(2, 3) = 0;
        m(3, 0) = 0;   m(3, 1) = 0;   m(3, 2) = 0;  m(3, 3) = 1;
        return m;
    }

    // View
    static Matrix4f lookAt(const Vector3f& position,
                           const Vector3f& target,
                           const Vector3f& up) {
        Vector3f e = position;
        Vector3f g = (target - position).normalize();
        Vector3f t = up;
        Vector3f r = g.cross(t).normalize();
        t = r.cross(g);

        Matrix4f m;
        m(0, 0) = r.x();   m(0, 1) = r.y();   m(0, 2) = r.z();   m(0, 3) = -r.dot(e);
        m(1, 0) = t.x();   m(1, 1) = t.y();   m(1, 2) = t.z();   m(1, 3) = -t.dot(e);
        m(2, 0) = -g.x();  m(2, 1) = -g.y();  m(2, 2) = -g.z();  m(2, 3) = g.dot(e);
        m(3, 0) = 0;       m(3, 1) = 0;       m(3, 2) = 0;       m(3, 3) = 1;
        return m;
    }

    // Projection
    static Matrix4f perspective(float fov, float aspect, float near, float far) {
        float tan_half_fov = std::tan(fov / 2.0f);

        Matrix4f m;
        m(0, 0) = 1.0f / (aspect * tan_half_fov);
        m(0, 1) = 0;  m(0, 2) = 0;  m(0, 3) = 0;
        m(1, 0) = 0;  m(1, 1) = 1.0f / tan_half_fov;
        m(1, 2) = 0;  m(1, 3) = 0;
        m(2, 0) = 0;  m(2, 1) = 0;
        m(2, 2) = (far + near) / (near - far);
        m(2, 3) = (2.0f * far * near) / (near - far);
        m(3, 0) = 0;  m(3, 1) = 0;  m(3, 2) = -1.0f;  m(3, 3) = 0;
        return m;
    }
};

}  // namespace rasterizer
