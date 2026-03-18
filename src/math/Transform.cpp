#include "rasterizer/math/Transform.hpp"

#include <cmath>

#include "rasterizer/math/Matrix.hpp"

namespace rasterizer {
Matrix4f Transform::identity() {
    Matrix4f r;
    r << 1, 0, 0, 0,
        0, 1, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::translation(float tx, float ty, float tz) {
    Matrix4f r;
    r << 1, 0, 0, tx,
        0, 1, 0, ty,
        0, 0, 1, tz,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::scale(float sx, float sy, float sz) {
    Matrix4f r;
    r << sx, 0, 0, 0,
        0, sy, 0, 0,
        0, 0, sz, 0,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::scale(float s) {
    return scale(s, s, s);
}
Matrix4f Transform::scale_x(float sx) {
    return scale(sx, 1, 1);
}
Matrix4f Transform::scale_y(float sy) {
    return scale(1, sy, 1);
}
Matrix4f Transform::scale_z(float sz) {
    return scale(1, 1, sz);
}
Matrix4f Transform::rotation_x(float angle) {
    float c = std::cos(angle);
    float s = std::sin(angle);
    Matrix4f r;
    r << 1, 0, 0, 0,
        0, c, -s, 0,
        0, s, c, 0,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::rotation_y(float angle) {
    float c = std::cos(angle);
    float s = std::sin(angle);
    Matrix4f r;
    r << c, 0, s, 0,
        0, 1, 0, 0,
        -s, 0, c, 0,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::rotation_z(float angle) {
    float c = std::cos(angle);
    float s = std::sin(angle);
    Matrix4f r;
    r << c, -s, 0, 0,
        s, c, 0, 0,
        0, 0, 1, 0,
        0, 0, 0, 1;
    return r;
}
Matrix4f Transform::lookAt(const Vector3f& position, const Vector3f& target, const Vector3f& up) {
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

    // 移动到相机空间
    m(0, 3) = -r.dot(e);
    m(1, 3) = -t.dot(e);
    m(2, 3) = g.dot(e);
    // 一个矩阵附加上平移部分，让这一行的三维行向量点乘方向
    return m;
}
}  // namespace rasterizer