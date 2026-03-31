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
     */
    static void rasterizeTriangle(
        const ScreenVertex& v0,
        const ScreenVertex& v1,
        const ScreenVertex& v2,
        const RenderContext& context,
        FragmentCallback callback) {
        const std::array<const ScreenVertex*, 3> verts{&v0, &v1, &v2};

        // AABB 包围盒计算
        float x_min = std::min({v0.position.x(), v1.position.x(), v2.position.x()});
        float x_max = std::max({v0.position.x(), v1.position.x(), v2.position.x()});
        float y_min = std::min({v0.position.y(), v1.position.y(), v2.position.y()});
        float y_max = std::max({v0.position.y(), v1.position.y(), v2.position.y()});

        int x_min_int = std::max(0, static_cast<int>(std::floor(x_min)));
        int x_max_int = std::min(context.viewport.width, static_cast<int>(std::ceil(x_max)));
        int y_min_int = std::max(0, static_cast<int>(std::floor(y_min)));
        int y_max_int = std::min(context.viewport.height, static_cast<int>(std::ceil(y_max)));

        // 构建排序后的顶点数组 A, B, C（确保逆时针）
        Vector2f A = {verts[0]->position.x(), verts[0]->position.y()};
        Vector2f B = {verts[1]->position.x(), verts[1]->position.y()};
        Vector2f C = {verts[2]->position.x(), verts[2]->position.y()};
        TriangleHelper::orientTriangle(A, B, C);

        // 通过坐标比较找到排序后 A, B, C 对应的原始顶点
        const ScreenVertex* sortedVerts[3] = {nullptr, nullptr, nullptr};
        for (int i = 0; i < 3; ++i) {
            if (std::abs(verts[i]->position.x() - A.x()) < 1e-5 &&
                std::abs(verts[i]->position.y() - A.y()) < 1e-5) {
                sortedVerts[0] = verts[i];
            } else if (std::abs(verts[i]->position.x() - B.x()) < 1e-5 &&
                       std::abs(verts[i]->position.y() - B.y()) < 1e-5) {
                sortedVerts[1] = verts[i];
            } else if (std::abs(verts[i]->position.x() - C.x()) < 1e-5 &&
                       std::abs(verts[i]->position.y() - C.y()) < 1e-5) {
                sortedVerts[2] = verts[i];
            }
        }

        // 计算三角形有向面积
        float area = TriangleHelper::edgeFunc(A, B, C);

        // 遍历包围盒内像素
        for (int y = y_min_int; y < y_max_int; ++y) {
            for (int x = x_min_int; x < x_max_int; ++x) {
                if (!isInsideTriangle(static_cast<float>(x), static_cast<float>(y), verts)) {
                    continue;
                }

                // 计算重心坐标
                Vector2f P = {static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f};
                float e_ab = TriangleHelper::edgeFunc(A, B, P);
                float e_bc = TriangleHelper::edgeFunc(B, C, P);
                float e_ca = TriangleHelper::edgeFunc(C, A, P);
                auto [alpha, beta, gamma] = TriangleHelper::barycentric(e_ab, e_bc, e_ca, area);

                // 透视校正插值
                float w0 = alpha / sortedVerts[0]->clip_w;
                float w1 = beta / sortedVerts[1]->clip_w;
                float w2 = gamma / sortedVerts[2]->clip_w;
                float invSum = 1.0f / (w0 + w1 + w2);
                float b0 = w0 * invSum;
                float b1 = w1 * invSum;
                float b2 = w2 * invSum;

                // 插值属性
                auto lerp = [&b0, &b1, &b2](const auto& v0_attr, const auto& v1_attr, const auto& v2_attr) {
                    return b0 * v0_attr + b1 * v1_attr + b2 * v2_attr;
                };

                // 直接使用屏幕空间z坐标（已经是[0,1]范围）
                float depth = b0 * sortedVerts[0]->position.z() + b1 * sortedVerts[1]->position.z() + b2 * sortedVerts[2]->position.z();
                FragmentData fragment{
                    lerp(sortedVerts[0]->world_position, sortedVerts[1]->world_position, sortedVerts[2]->world_position),
                    lerp(sortedVerts[0]->normal, sortedVerts[1]->normal, sortedVerts[2]->normal),
                    lerp(sortedVerts[0]->texcoord, sortedVerts[1]->texcoord, sortedVerts[2]->texcoord),
                    lerp(sortedVerts[0]->color, sortedVerts[1]->color, sortedVerts[2]->color),
                    depth,
                    1.0f};
                callback(x, y, fragment);
            }
        }
    }

    /**
     * @brief 判断像素是否在三角形内
     * @param x, y 像素坐标
     * @param v 三角形顶点数组
     * @return true 在三角形内
     */
    static bool isInsideTriangle(float x, float y, const std::array<const ScreenVertex*, 3>& v) {
        int sign = 0;
        const float EPS = 1e-9f;
        Vector2f p = {x + 0.5f, y + 0.5f};

        for (int i = 0; i < 3; i++) {
            Vector2f edge_q = {v[(i + 1) % 3]->position.x(), v[(i + 1) % 3]->position.y()};
            Vector2f edge_p = {v[i % 3]->position.x(), v[i % 3]->position.y()};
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
