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

#include <algorithm>
#include <array>
#include <functional>

#include "rasterizer/data/FragmentData.hpp"
#include "rasterizer/data/VertexOutput.hpp"
#include "rasterizer/math/TriangleHelper.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"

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
     * @note TODO: 计算三角形包-
     围盒
     * @note TODO: 遍历包围盒内像素
     * @note TODO: 计算重心坐标
     * @note TODO: 判断像素是否在三角形内
     * @note TODO: 插值顶点属性
     */
    static void rasterizeTriangle(
        const ScreenVertex& v0,
        const ScreenVertex& v1,
        const ScreenVertex& v2,
        const RenderContext& context,
        FragmentCallback callback) {
        const std::array<const ScreenVertex*, 3> verts{&v0, &v1, &v2};
        // AABB包围盒计算
        // - 1.求出坐标最值 -
        float x_min = std::min({v0.position.x(), v1.position.x(), v2.position.x()});
        float x_max = std::max({v0.position.x(), v1.position.x(), v2.position.x()});
        float y_min = std::min({v0.position.y(), v1.position.y(), v2.position.y()});
        float y_max = std::max({v0.position.y(), v1.position.y(), v2.position.y()});
        // - 2.计算出包围盒对应的像素索引 -
        int x_min_int = std::max(0, static_cast<int>(std::floor(x_min)));
        int x_max_int = std::min(context.viewport.width, static_cast<int>(std::ceil(x_max)));
        int y_min_int = std::max(0, static_cast<int>(std::floor(y_min)));
        int y_max_int = std::min(context.viewport.height, static_cast<int>(std::ceil(y_max)));
        // 像素判断与三角形与重心坐标计算
        // - 1.调整三角形顶点顺序用于重心坐标计算 -
        Vector2f A = {verts[0]->position.x(), verts[0]->position.y()};
        Vector2f B = {verts[1]->position.x(), verts[1]->position.y()};
        Vector2f C = {verts[2]->position.x(), verts[2]->position.y()};
        TriangleHelper::orientTriangle(A, B, C);
        //  - 2.计算三角形有向面积 -
        float area = TriangleHelper::edgeFunc(A, B, C);
        // - 3.判断像素中心是否在三角形内 -
        for (int y = y_min_int; y < y_max_int; ++y) {
            for (int x = x_min_int; x < x_max_int; ++x) {
                if (!isInsiderTriangle(static_cast<float>(x), static_cast<float>(y), verts)) {
                    continue;
                }
                // - 4.计算当前像素中心对应的重心坐标
                Vector2f P = {static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f};
                float e_ab = TriangleHelper::edgeFunc(A, B, P);
                float e_bc = TriangleHelper::edgeFunc(B, C, P);
                float e_ca = TriangleHelper::edgeFunc(C, A, P);
                auto [alpha, beta, gamma] = TriangleHelper::barycentric(e_ab, e_bc, e_ca, area);
                // 计算透视影响
                float w0 = alpha / v0.position.z();
                float w1 = beta / v1.position.z();
                float w2 = gamma / v2.position.z();
                // 归一化计算权重
                float invSum = 1.0f / (w0 + w1 + w2);
                float b0 = w0 * invSum;
                float b1 = w1 * invSum;
                float b2 = w2 * invSum;
                auto lerp = [&b0, &b1, &b2](const auto& v0_attr, const auto& v1_attr, const auto& v2_attr) {
                    return b0 * v0_attr + b1 * v1_attr + b2 * v2_attr;
                };

                auto depth = b0 * v0.position.z() + b1 * v1.position.z() + b2 * v2.position.z();
                FragmentData fragment{
                    lerp(v0.world_position, v1.world_position, v2.world_position),
                    lerp(v0.normal, v1.normal, v2.normal),
                    lerp(v0.texcoord, v1.texcoord, v2.texcoord),
                    lerp(v0.color, v1.color, v2.color),
                    depth,
                    1.0f
                };
                callback(x,y,fragment);
            }
        }
    }
    static bool isInsiderTriangle(float x, float y, const std::array<const ScreenVertex*, 3>& v) {
        int sign = 0;
        const float EPS = 1e-9f;
        Vector2f p = {
            x + 0.5f,
            y + 0.5f};

        for (int i = 0; i < 3; i++) {
            Vector2f edge_q = {
                v[(i + 1) % 3]->position.x(),
                v[(i + 1) % 3]->position.y()};
            Vector2f edge_p = {
                v[i % 3]->position.x(),
                v[i % 3]->position.y()};
            Vector2f directed_edge = (edge_q - edge_p);
            Vector2f d_p = p - edge_p;

            float r = directed_edge.x() * d_p.y() - directed_edge.y() * d_p.x();

            if (r > EPS) {
                if (sign == 0)
                    sign = 1;
                else if (sign == -1)
                    return false;
            } else if (r < -EPS) {
                if (sign == 0)
                    sign = -1;
                else if (sign == 1)
                    return false;
            }
        }
        return true;
    }
};

}  // namespace rasterizer
