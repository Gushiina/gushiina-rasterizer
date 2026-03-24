#pragma once

#include "rasterizer/math/Vector.hpp"

namespace rasterizer {

class Color {
   public:
    Vector3f value;

    Color() : value{0, 0, 0} {}
    Color(Vector3f val) : value(val) {}

    // 近似计算灰度值 算数平均算法  算法
    auto get_gray() {
        return (value.x() + value.y() + value.z()) / 3;
    }

    static Color get_white() {
        return Color(Vector3f{255, 255, 255});
    }
    static Color get_black() {
        return Color(Vector3f{0, 0, 0});
    }
};

}  // namespace rasterizer