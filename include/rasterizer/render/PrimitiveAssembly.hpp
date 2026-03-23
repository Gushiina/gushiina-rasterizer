/**
 * @file PrimitiveAssembly.hpp
 * @brief 图元装配器 - 裁剪、透视除法、视口映射
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 render 渲染管线模块
 * @note 单一职责：图元装配（裁剪 + 透视除法 + 视口变换）
 */

#pragma once

#include <vector>
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"
#include "rasterizer/data/VertexOutput.hpp"

namespace rasterizer {

/**
 * @class PrimitiveAssembly
 * @brief 图元装配器
 * @details 负责将顶点着色器输出的裁剪空间坐标转换为屏幕空间坐标
 */
class PrimitiveAssembly {
public:
    /**
     * @brief 装配三角形
     * @param v0, v1, v2 三个顶点（裁剪空间）
     * @param context 渲染上下文（含视口参数）
     * @return std::vector<ScreenVertex> 屏幕空间顶点列表
     * 
     * @note TODO: 实现透视除法（裁剪坐标 → NDC 坐标）
     * @note TODO: 实现视锥体裁剪（可先用简化版本）
     * @note TODO: 实现背面剔除
     * @note TODO: 实现视口变换（NDC → 屏幕坐标）
     */
    static std::vector<ScreenVertex> assembleTriangle(
        const VertexOutput& v0,
        const VertexOutput& v1,
        const VertexOutput& v2,
        const RenderContext& context
    );
};

}  // namespace rasterizer
