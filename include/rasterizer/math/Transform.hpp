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
        m << 1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1;
        return m;
        /*
        | 1  0  0  0 |
        | 0  1  0  0 |
        | 0  0  1  0 |
        | 0  0  0  1 |
        */
    }

    static Matrix4f translation(float tx, float ty, float tz) {
        Matrix4f m;
        m << 1, 0, 0, tx,
            0, 1, 0, ty,
            0, 0, 1, tz,
            0, 0, 0, 1;
        return m;
        /*
        | 1  0  0  tx |
        | 0  1  0  ty |
        | 0  0  1  tz |
        | 0  0  0  1  |
        */
    }

    static Matrix4f scale(float sx, float sy, float sz) {
        Matrix4f m;
        m << sx, 0, 0, 0,
            0, sy, 0, 0,
            0, 0, sz, 0,
            0, 0, 0, 1;
        return m;
        /*
        | sx  0  0  0 |
        | 0  sy  0  0 |
        | 0   0  sz 0 |
        | 0   0   0  1 |
        */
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
        m << 1, 0, 0, 0,
            0, c, -s, 0,
            0, s, c, 0,
            0, 0, 0, 1;
        return m;
        /*
        | 1   0    0   0 |
        | 0  cos -sin  0 |
        | 0  sin  cos  0 |
        | 0   0    0   1 |
        */
    }

    static Matrix4f rotation_y(float angle) {
        float c = std::cos(angle);
        float s = std::sin(angle);
        Matrix4f m;
        m << c, 0, s, 0,
            0, 1, 0, 0,
            -s, 0, c, 0,
            0, 0, 0, 1;
        return m;
        /*
        |  cos  0  sin  0 |
        |   0   1   0   0 |
        | -sin  0  cos  0 |
        |   0   0   0   1 |
        */
    }

    static Matrix4f rotation_z(float angle) {
        float c = std::cos(angle);
        float s = std::sin(angle);
        Matrix4f m;
        m << c, -s, 0, 0,
            s, c, 0, 0,
            0, 0, 1, 0,
            0, 0, 0, 1;
        return m;
        /*
        |  cos  -sin  0  0 |
        |  sin   cos  0  0 |
        |   0    0   1  0 |
        |   0    0   0  1 |
        */
    }

    // View
    static Matrix4f lookAt(const Vector3f& position,
                           const Vector3f& target,
                           const Vector3f& up) {
        Vector3f e = position;
        Vector3f g = (target - position).normalize();
        Vector3f t = up;
        Vector3f r = g.cross(t).normalize();
        // 用户输入up不是真正的top值，所以需要修正出top
        t = r.cross(g);

        Matrix4f m;
        m << r.x(), r.y(), r.z(), 0,
            t.x(), t.y(), t.z(), 0,
            -g.x(), -g.y(), -g.z(), 0,
            0, 0, 0, 1;

        m(0, 3) = -r.dot(e);
        m(1, 3) = -t.dot(e);
        m(2, 3) = g.dot(e);
        // 转换为相机视图
        return m;
        /*
        |  rx  ry  rz  -r·e |
        |  tx  ty  tz  -t·e |
        | -gx -gy -gz   g·e |
        |  0   0   0    1  |
        */
    }

    // Projection
    static Matrix4f perspective(float fov, float aspect, float near, float far) {
        float tan_half_fov = std::tan(fov / 2.0f);

        Matrix4f m;
        m << 1.0f / (aspect * tan_half_fov), 0, 0, 0,
            0, 1.0f / tan_half_fov, 0, 0,
            0, 0, (far + near) / (near - far), (2.0f * far * near) / (near - far),
            0, 0, -1.0f, 0;

        return m;
        /*
        | 1/(a·tan)     0              0                0 |
        |     0      1/tan(f/2)          0                0 |
        |     0           0    (f+n)/(n-f)  2fn/(n-f)      0 |
        |     0           0             -1                0 |
        */
    }
};

}  // namespace rasterizer
