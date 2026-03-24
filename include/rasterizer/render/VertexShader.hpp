/**
 * @file VertexShader.hpp
 * @brief 顶点着色器 - 负责顶点变换
 * @author Gushiina
 * @version 1.0
 *
 * @note 属于 render 渲染管线模块
 * @note 单一职责：仅负责顶点 MVP 变换
 * @note 变换矩阵从 RenderContext 获取
 */

#pragma once

#include "rasterizer/core/Color.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/data/VertexOutput.hpp"
#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/utils/RenderContext.hpp"

namespace rasterizer {

/**
 * @class VertexShader
 * @brief 顶点着色器
 * @details 负责将顶点从模型空间变换到裁剪空间
 */
class VertexShader {
   public:
    /**
     * @brief 处理单个顶点
     * @param position 顶点位置（模型空间）
     * @param normal 顶点法线（模型空间）
     * @param texcoord 纹理坐标
     * @param color 顶点颜色
     * @param context 渲染上下文（含 MVP 矩阵）
     * @return VertexOutput 变换后的顶点输出
     *
     * @note TODO: 实现 MVP 变换
     * @note TODO: 实现法线变换（Normal Matrix）
     * @note TODO: 计算深度值
     */
    static VertexOutput process(
        const Vector3f& position, const Vector3f& normal,
        const Vector2f& texcoord, const Color& color, const RenderContext& context) {
        Matrix4f mvp = context.mvp;

        VertexOutput out;
        out.clip_position = mvp * position.homogeneous();                               // 裁剪空间坐标
        out.depth = out.clip_position.z() / out.clip_position.w();                      // 深度记录
        out.world_position = (context.model * position.homogeneous()).dehomogeneous();  // 世界空间坐标
        Matrix4f normal_matrix = context.model.inverse().transpose();                   // 法线变换的矩阵是模型矩阵的逆转置矩阵
        out.normal = (normal_matrix * normal.homogeneous()).dehomogeneous();            // 法线
        out.texcoord = texcoord;                                                        // 纹理
        out.color = color;                                                              // 颜色
        return out;
    };

    /**
     * @brief 便捷重载：仅处理位置
     */
    static VertexOutput process(const Vector3f& position, const RenderContext& context) {
        Matrix4f mvp = context.mvp;
        VertexOutput out;
        out.clip_position = mvp * position.homogeneous();
        out.depth = out.clip_position.z() / out.clip_position.w();

        // 其他用默认值
        out.normal = Vector3f{0, 0, 1};
        out.world_position = (context.model * position.homogeneous()).dehomogeneous();
        out.texcoord = Vector2f{0, 0};
        out.color = Color::get_white();

        return out;
    };

    /**
     * @brief 便捷重载：处理位置和法线
     */
    static VertexOutput process(const Vector3f& position,
                                const Vector3f& normal, const RenderContext& context) {
        Matrix4f mvp = context.mvp;
        VertexOutput out;
        out.clip_position = mvp * position.homogeneous();
        out.depth = out.clip_position.z() / out.clip_position.w();
        Matrix4f normal_matrix = context.model.inverse().transpose();  // 法线变换的矩阵是模型矩阵的逆转置矩阵
        out.normal = (normal_matrix * normal.homogeneous()).dehomogeneous();

        // 默认值
        out.world_position = (context.model * position.homogeneous()).dehomogeneous();
        out.texcoord = Vector2f{0, 0};
        out.color = Color::get_white();
        return out;
    };
};

}  // namespace rasterizer
