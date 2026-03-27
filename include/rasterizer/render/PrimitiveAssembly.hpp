/**
 * @file PrimitiveAssembly.hpp
 * @brief 图元装配器 - 视锥剔除、透视除法、视口映射
 * @author Gushiina
 * @version 1.0
 *
 * @note 属于 render 渲染管线模块
 * @note 职责：视锥剔除 + 透视除法 + 视口变换
 *
 * @note 渲染流程中的位置：
 *       VertexShader → frustumCull → assembleTriangle → Rasterizer
 */

#pragma once

#include <tuple>
#include <vector>

#include "rasterizer/data/VertexOutput.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"

namespace rasterizer {

/**
 * @class PrimitiveAssembly
 * @brief 图元装配器
 * @details 负责将顶点着色器输出的裁剪空间坐标转换为屏幕空间坐标
 */
class PrimitiveAssembly {
   public:
    /**
     * @brief 简易视锥剔除
     * @param v0, v1, v2 裁剪空间顶点
     * @return true 三角形在视锥内（或部分在视锥内）
     * @return false 三角形完全在视锥外
     *
     * @note 原理：将裁剪空间坐标转换为 NDC 坐标（除以 w），检查是否在 [-1, 1] 范围内
     * @note 顶点部分在空间内的三角形保留 三个顶点完全在外的情况用AABB判断是否剔除
     * @note 注意：这是简化版，可能漏检部分在视锥内但三个顶点都在外的情况
     * @note 优化：使用 lambda 避免重复代码，按引用捕获计数器
     */
    static bool frustumCull(
        const VertexOutput& v0,
        const VertexOutput& v1,
        const VertexOutput& v2) {
        int outside_count = 0;
        auto cal = [&outside_count](const VertexOutput& v) {
            float w = v.clip_position.w();
            float ndc_x = v.clip_position.x() / w;
            float ndc_y = v.clip_position.y() / w;
            float ndc_z = v.clip_position.z() / w;
            if (std::abs(ndc_x) > 1 || std::abs(ndc_y) > 1 || std::abs(ndc_z) > 1) {
                outside_count++;
            }
            return std::make_tuple(ndc_x, ndc_y, ndc_z);
        };
        auto [ndc_x0, ndc_y0, ndc_z0] = cal(v0);
        auto [ndc_x1, ndc_y1, ndc_z1] = cal(v1);
        auto [ndc_x2, ndc_y2, ndc_z2] = cal(v2);
        if (outside_count < 3) {
            return true;
        }

        float min_x = std::min({ndc_x0, ndc_x1, ndc_x2});
        float max_x = std::max({ndc_x0, ndc_x1, ndc_x2});
        float min_y = std::min({ndc_y0, ndc_y1, ndc_y2});
        float max_y = std::max({ndc_y0, ndc_y1, ndc_y2});

        bool aabb_outside = (max_x < -1 || min_x > 1 || max_y < -1 || min_y > 1);
        return !aabb_outside;
    }

    /**
     * @brief 背面剔除
     * @param v0, v1, v2 屏幕空间顶点
     * @return true 正面，保留
     * @return false 背面，剔除
     *
     * @note 原理：屏幕空间计算三角形有向面积
     * @note 屏幕坐标系：左下角为原点，y 向上
     * @note 由于视口变换有 y 轴翻转，原来的逆时针在屏幕空间变成顺时针
     * @note 屏幕空间：x向右，y向上，摄像机看向-Z
     * @note 逆时针 → 叉乘结果朝向摄像机(-Z) → 负数 → 正面 → 保留
     * @brief 背面剔除
     * @param v0, v1, v2 屏幕空间顶点
     * @return true 正面，保留
     * @return false 背面，剔除
     *
     * @note 算法：屏幕空间有向面积法
     * @note 屏幕坐标系：原点左上角，X向右，Y向下，摄像机看向-Z
     *
     * @note 原理：
     *       使用 2D 叉积（只保留 Z 分量）计算三角形有向面积
     *       area = (v1.x - v0.x) * (v2.y - v0.y) - (v2.x - v0.x) * (v1.y - v0.y)
     *
     *       在 Y-向下 的屏幕坐标系中：
     *       - 逆时针绕序（CCW，从相机视角看）→ 负面积
     *       - 顺时针绕序（CW，从相机视角看）→ 正面积
     *
     *       相机看向 -Z，逆时针绕序的三角形正面朝向我们
     *       所以：area < 0 是正面（保留），area > 0 是背面（剔除）
     */
    static bool backfaceCull(
        const ScreenVertex& v0,
        const ScreenVertex& v1,
        const ScreenVertex& v2) {
        float area = (v1.position.x() - v0.position.x()) * (v2.position.y() - v0.position.y()) -
                     (v2.position.x() - v0.position.x()) * (v1.position.y() - v0.position.y());
        return area < 0;
    }

    /**
     * @brief 三角形装配 - 视口变换
     * @param v0, v1, v2 裁剪空间顶点
     * @param context 渲染上下文（含视口参数）
     * @return std::vector<ScreenVertex> 屏幕空间顶点
     *
     * @note 流程：
     *       1. 透视除法：将裁剪空间坐标转换为 NDC 坐标（除以 w）
     *       2. 视口映射：将 NDC 坐标映射到屏幕坐标
     *
     * @note 性能优化：
     *       - 参数使用 const 引用，避免拷贝
     *       - 使用 reserve(3) 预分配空间，避免 vector 扩容
     *       - 使用 lambda 封装变换逻辑，避免重复代码
     *       - lambda 捕获引用，避免捕获大对象
     */
    static std::vector<ScreenVertex> assembleTriangle(
        const VertexOutput& v0,
        const VertexOutput& v1,
        const VertexOutput& v2,
        const RenderContext& context) {
        std::vector<ScreenVertex> outs;
        outs.reserve(3);

        auto transform = [&outs, &context](const VertexOutput& vert) {
            Vector4f ndc = (1 / vert.clip_position.w()) * vert.clip_position;
            float screen_depth = (ndc.z() + 1.0f) * 0.5f;
            Vector3f screen_pos{
                ((ndc.x() + 1.0f) * context.viewport.width / 2.0f) + static_cast<float>(context.viewport.x),
                ((1.0f - ndc.y()) * context.viewport.height / 2.0f) + static_cast<float>(context.viewport.y),
                screen_depth};

            outs.push_back(ScreenVertex{
                screen_pos,
                vert.world_position,
                vert.normal,
                vert.texcoord,
                vert.color,
                vert.clip_position.w()});
        };
        transform(v0);
        transform(v1);
        transform(v2);
        return outs;
    }
};

}  // namespace rasterizer
