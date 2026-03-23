/**
 * @file FragmentData.hpp
 * @brief 片段数据结构
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 data 数据结构模块
 * @note 定义光栅化阶段插值后传递给片段着色器的数据
 */

#pragma once

#include "rasterizer/math/Vector.hpp"
#include "rasterizer/core/Color.hpp"

namespace rasterizer {

/**
 * @struct FragmentData
 * @brief 片段数据结构
 * @details 包含片段着色器计算最终颜色所需的所有插值属性
 * 
 * @note 由光栅化器通过重心坐标插值计算得到
 * @note 传递给 FragmentShader 进行着色
 */
struct FragmentData {
    Vector3f position;   // 屏幕/世界空间位置
    Vector3f normal;     // 插值后的法线
    Vector2f texcoord;   // 插值后的纹理坐标
    Color color;         // 插值后的颜色（来自顶点）
    float depth;        // 深度值（用于深度测试）
    float alpha;        // 透明度（用于混合）
    
    FragmentData();
};

}  // namespace rasterizer
