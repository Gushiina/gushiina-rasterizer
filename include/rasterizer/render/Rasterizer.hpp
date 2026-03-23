/**
 * @file Rasterizer.hpp
 * @brief 光栅化器 - 图元遍历与重心坐标插值
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 render 渲染管线模块
 * @note 单一职责：将图元（三角形）光栅化为片段
 * @note 使用回调机制与 FragmentShader 解耦
 */

#pragma once

#include <functional>
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/data/VertexOutput.hpp"
#include "rasterizer/data/FragmentData.hpp"

namespace rasterizer {

/**
 * @class Rasterizer
 * @brief 光栅化器
 * @details 将屏幕空间的三角形光栅化为片段
 */
class Rasterizer {
public:
    /**
     * @brief 片段回调函数类型
     * @param x 屏幕 x 坐标
     * @param y 屏幕 y 坐标
     * @param fragment 插值后的片段数据
     */
    using FragmentCallback = std::function<void(int x, int y, const FragmentData& fragment)>;
    
    /**
     * @brief 光栅化三角形
     * @param v0, v1, v2 屏幕空间顶点
     * @param callback 片段回调函数
     * 
     * @note TODO: 计算三角形包围盒
     * @note TODO: 遍历包围盒内像素
     * @note TODO: 计算重心坐标
     * @note TODO: 判断像素是否在三角形内
     * @note TODO: 插值顶点属性
     */
    static void rasterizeTriangle(
        const ScreenVertex& v0,
        const ScreenVertex& v1,
        const ScreenVertex& v2,
        FragmentCallback callback
    );
};

}  // namespace rasterizer
