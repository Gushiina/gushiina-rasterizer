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
    Flat,              // 平面着色
    Phong,             // Phong 着色
    Debug,              // 调试模式（法线着色）
    DepthDebug,         // 深度调试模式（黑白深度图）
    Gradient,           // 渐变模式（红绿顶点插值）
    WireframeDebug      // 线框调试模式（正面红色，背面蓝色）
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
            case ShadeMode::Debug:
                return shadeDebug(fragment, context);
            case ShadeMode::DepthDebug:
                return shadeDepthDebug(fragment, context);
            case ShadeMode::Gradient:
                return shadeGradient(fragment, context);
            case ShadeMode::WireframeDebug:  // 调试模式
                return shadeWireframeDebug(fragment, context);
            default:
                return fragment.color;
        }
    }

    /**
     * @brief 平面着色
     * @note TODO: 直接使用插值后的顶点颜色
     */
    static Color shadeFlat(const FragmentData& fragment, [[maybe_unused]] const RenderContext& context) {
        return fragment.color;
    }

    /**
     * @brief Phong 着色
     * @note 环境光 + 漫反射 + 高光
     */
    static Color shadePhong(const FragmentData& fragment, const RenderContext& context) {
        // 环境光分量
        float ambient_strength = 0.5f;
        Vector3f kd = fragment.color.value * (1.0f / 255.0f);
        Vector3f Ia = context.ambient_color.value * (1.0f / 255.0f);
        Vector3f ambient = kd.diagonal() * Ia * ambient_strength;

        // 漫反射分量
        Vector3f light_dir = (context.light_position - fragment.position).normalize();
        Vector3f normal = fragment.normal.normalize();
        float diff = std::max(0.0f, normal.dot(light_dir));
        Vector3f Id = context.light_color.value * (1.0f / 255.0f);
        Vector3f diffuse = kd.diagonal() * Id * diff;

        // 高光分量
        Vector3f view_dir = (context.camera_position - fragment.position).normalize();
        Vector3f reflect_dir = (2.0f * normal.dot(light_dir) * normal - light_dir).normalize();
        float spec = std::pow(std::max(0.0f, view_dir.dot(reflect_dir)), context.shininess);
        Vector3f Is = context.specular_color.value * (1.0f / 255.0f);
        Vector3f specular = Is * spec;

        Vector3f result = ambient + diffuse + specular;

        return Color{result * 255.0f};
    }

    /**
     * @brief 线框调试模式
     * @note 根据法线方向着色，用于调试渲染
     */
    static Color shadeWireframeDebug(const FragmentData& fragment, [[maybe_unused]] const RenderContext& context) {
        Vector3f normal = fragment.normal.normalize();

        // 根据法线的Y分量判断上下面
        // Y > 0.5 绿色（顶面）
        // Y < -0.5 蓝绿色（底面）
        // 中间根据X和Z分量着色
        float r = (normal.x() + 1.0f) * 0.5f;  // X分量 -> R
        float g = (normal.y() + 1.0f) * 0.5f;  // Y分量 -> G
        float b = (normal.z() + 1.0f) * 0.5f;  // Z分量 -> B

        return Color{Vector3f{r * 255.0f, g * 255.0f, b * 255.0f}};
    }

    /**
     * @brief 调试模式
     * @note 使用法线方向着色，不同面显示不同颜色
     * @note 用于调试模型的三角形面
     */
    static Color shadeDebug(const FragmentData& fragment, [[maybe_unused]] const RenderContext& context) {
        Vector3f normal = fragment.normal.normalize();

        // 根据法线方向给不同面着色
        float r = std::abs(normal.x()) * 255.0f;
        float g = std::abs(normal.y()) * 255.0f;
        float b = std::abs(normal.z()) * 255.0f;

        return Color{Vector3f{r, g, b}};
    }

    /**
     * @brief 深度调试模式
     * @note 输出黑白深度图，近处为白色，远处为黑色
     */
    static Color shadeDepthDebug(const FragmentData& fragment, [[maybe_unused]] const RenderContext& context) {
        // 深度值在屏幕空间
        float depth = fragment.depth;

        // 根据实际depth范围进行归一化
        static float minDepth = 1.0f;
        static float maxDepth = 0.0f;
        if (depth < minDepth) minDepth = depth;
        if (depth > maxDepth) maxDepth = depth;

        // 使用归一化的depth
        float normalizedDepth;
        if (maxDepth > minDepth) {
            normalizedDepth = (depth - minDepth) / (maxDepth - minDepth);
        } else {
            normalizedDepth = 0.5f;
        }

        normalizedDepth = std::max(0.0f, std::min(1.0f, normalizedDepth));

        // 反转：近处白色，远处黑色
        float gray = (1.0f - normalizedDepth) * 255.0f;

        return Color{Vector3f{gray, gray, gray}};
    }

    /**
     * @brief 渐变模式
     * @note 使用红色和绿色作为模型两端的颜色，观察顶点插值效果
     */
    static Color shadeGradient(const FragmentData& fragment, [[maybe_unused]] const RenderContext& context) {
        // 使用深度值作为渐变因子（近处红色，远处绿色）
        float depth = fragment.depth;

        // 根据实际depth范围进行归一化
        static float minDepth = 1.0f;
        static float maxDepth = 0.0f;
        if (depth < minDepth) minDepth = depth;
        if (depth > maxDepth) maxDepth = depth;

        float gradientFactor;
        if (maxDepth > minDepth) {
            gradientFactor = (depth - minDepth) / (maxDepth - minDepth);
        } else {
            gradientFactor = 0.5f;
        }

        gradientFactor = std::max(0.0f, std::min(1.0f, gradientFactor));

        // 红色 -> 绿色 渐变
        float r = (1.0f - gradientFactor) * 255.0f;  // 红色渐减
        float g = gradientFactor * 255.0f;             // 绿色渐增
        float b = 0.0f;                                // 蓝色为0

        return Color{Vector3f{r, g, b}};
    }
};

}  // namespace rasterizer
