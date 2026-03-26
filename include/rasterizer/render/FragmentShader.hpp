/**
 * @file FragmentShader.hpp
 * @brief 片段着色器 - 像素着色
 * @author Gushiina
 * @version 1.0
 *
 * @note 属于 render 渲染管线模块
 * @note 单一职责：接收片段数据，计算最终颜色
 */

#pragma once

#include <algorithm>
#include <cmath>

#include "rasterizer/core/Color.hpp"
#include "rasterizer/data/FragmentData.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"

namespace rasterizer {

/**
 * @enum ShadeMode
 * @brief 着色模式枚举
 */
enum class ShadeMode {
    Flat,  // 平面着色
    Phong  // Phong 着色
};

/**
 * @class FragmentShader
 * @brief 片段着色器
 * @details 负责计算每个像素的最终颜色
 */
class FragmentShader {
   public:
    static inline ShadeMode shade_mode = ShadeMode::Flat;

    /**
     * @brief 设置着色模式
     */
    static void setShadeMode(ShadeMode mode) {
        shade_mode = mode;
    }

    /**
     * @brief 主着色入口
     * @param fragment 片段数据
     * @param context 渲染上下文
     * @return Color 最终颜色
     */
    static Color shade(const FragmentData& fragment, const RenderContext& context) {
        switch (shade_mode) {
            case ShadeMode::Flat:
                return shadeFlat(fragment, context);
            case ShadeMode::Phong:
                return shadePhong(fragment, context);
            default:
                return fragment.color;
        }
    }

    /**
     * @brief 平面着色
     * @note TODO: 直接使用插值后的顶点颜色
     */
    static Color shadeFlat(const FragmentData& fragment, const RenderContext& context) {
        return fragment.color;
    }

    /**
     * @brief Phong 着色
     * @note TODO: 实现 Phong 光照模型
     */
    static Color shadePhong(const FragmentData& fragment, const RenderContext& context) {
        const float eps = 1e-6f;

        Vector3f ka = fragment.color.value * 0.1f;
        const Vector3f& kd = fragment.color.value;
        const Vector3f ks = Color::get_white().value;

        const Vector3f& Ia = context.ambient_color.value;
        const Vector3f& Id = context.diffuse_color.value;
        const Vector3f& Is = context.specular_color.value;

        const Vector3f& light_position = context.light_position;
        const Vector3f& light_color = context.light_color.value;
        const float& shininess = context.shininess;

        Vector3f vert_normal = fragment.normal.normalize();
        Vector3f direction_light = (light_position - fragment.position).normalize();
        Vector3f direction_view = (context.camera_position - fragment.position).normalize();

        Vector3f half_vector = (direction_light + direction_view).normalize();

        float r = (light_position - fragment.position).length();

        Vector3f La = ka.diagonal() * Ia;

        Vector3f Ld;
        Vector3f Ls;

        if (r < eps && r > -eps) {
            Ld = light_color;
            Ls = light_color;
        } else {
            float diff = std::max(0.0f, vert_normal.dot(direction_light));
            float spec = std::pow(std::max(0.0f, vert_normal.dot(half_vector)), shininess);
            float attenuation = 1.0f / (1.0f + r * r);

            Ld = kd.diagonal() * (attenuation * Id) * diff;
            Ls = ks.diagonal() * (attenuation * Is) * spec;
        }

        return Color{La + Ld + Ls};
    }
};

}  // namespace rasterizer
