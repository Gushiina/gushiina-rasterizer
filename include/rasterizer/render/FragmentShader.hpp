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

#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"
#include "rasterizer/data/FragmentData.hpp"
#include "rasterizer/core/Color.hpp"

namespace rasterizer {

/**
 * @enum ShadeMode
 * @brief 着色模式枚举
 */
enum class ShadeMode {
    Flat,    // 平面着色
    Gouraud,  // Gouraud 着色
    Phong     // Phong 着色
};

/**
 * @class FragmentShader
 * @brief 片段着色器
 * @details 负责计算每个像素的最终颜色
 */
class FragmentShader {
public:
    static ShadeMode shade_mode;
    
    /**
     * @brief 设置着色模式
     */
    static void setShadeMode(ShadeMode mode);
    
    /**
     * @brief 主着色入口
     * @param fragment 片段数据
     * @param context 渲染上下文
     * @return Color 最终颜色
     */
    static Color shade(const FragmentData& fragment, const RenderContext& context);
    
    /**
     * @brief 平面着色
     * @note TODO: 直接使用插值后的顶点颜色
     */
    static Color shadeFlat(const FragmentData& fragment, const RenderContext& context);
    
    /**
     * @brief Gouraud 着色
     * @note TODO: 使用顶点着色器计算的光照颜色
     */
    static Color shadeGouraud(const FragmentData& fragment, const RenderContext& context);
    
    /**
     * @brief Phong 着色
     * @note TODO: 实现 Phong 光照模型
     */
    static Color shadePhong(const FragmentData& fragment, const RenderContext& context){
        // 初始化环境光 漫反射 镜面反射参数
        const auto& ka = context.ambient_color.value;
        const auto& kd = context.diffuse_color.value;
        const auto& ks = context.specular_color.value;
        // 初始化光位置 光色 高光系数
        const auto& light_position = context.light_position;
        const auto& light_color = context.light_color.value;
        const auto& shininess = context.shininess;


        return Color{};
    }
};

}  // namespace rasterizer
