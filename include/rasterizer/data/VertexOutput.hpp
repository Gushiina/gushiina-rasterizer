/**
 * @file VertexOutput.hpp
 * @brief 顶点着色器输出数据结构
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 data 数据结构模块
 * @note 定义顶点着色器处理后需要传递给后续阶段的数据
 */

#pragma once

#include "rasterizer/math/Vector.hpp"
#include "rasterizer/core/Color.hpp"

namespace rasterizer {

/**
 * @struct VertexOutput
 * @brief 顶点着色器输出结构
 * @details 包含顶点经过 MVP 变换后的裁剪空间坐标，以及需要插值传递的属性
 */
struct VertexOutput {
    Vector4f clip_position;   // 裁剪空间坐标（MVP变换后，透视除法前）
    Vector3f world_position;  // 世界空间坐标（用于光照计算）
    Vector3f normal;          // 世界空间法线（用于光照计算）
    Vector2f texcoord;        // 纹理坐标（用于纹理采样）
    Color color;              // 顶点颜色
    float depth = 0.0f;       // 深度值（NDC空间，用于深度测试）
    
    VertexOutput() = default;
};

/**
 * @struct ScreenVertex
 * @brief 屏幕空间顶点
 * @details 经过视口变换后的屏幕坐标顶点，用于光栅化阶段
 */
struct ScreenVertex {
    Vector3f position;        // 屏幕坐标 (x, y, depth)
    Vector3f world_position;  // 世界坐标（用于光照）
    Vector3f normal;          // 法线（用于光照）
    Vector2f texcoord;        // 纹理坐标
    Color color;              // 颜色
    
    ScreenVertex() = default;
};

}  // namespace rasterizer
