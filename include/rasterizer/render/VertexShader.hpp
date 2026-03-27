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

#include <iostream>

#include "rasterizer/core/Color.hpp"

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
     */
    static VertexOutput process(
        const Vector3f& position, const Vector3f& normal,
        const Vector2f& texcoord, const Color& color, const RenderContext& context) {
        static int debugVertCount = 0;
        if (debugVertCount < 15) {
            std::cout << "Vertex " << debugVertCount << ": pos=(" << position.x()
                     << "," << position.y() << "," << position.z() << ")\n";
            std::cout << "  MVP:\n";
            for (int i = 0; i < 4; i++) {
                std::cout << "    ";
                for (int j = 0; j < 4; j++) {
                    std::cout << context.mvp(i,j);
                    if (j < 3) std::cout << ", ";
                }
                std::cout << "\n";
            }
            debugVertCount++;
        }

        Vector4f clip_pos = context.mvp * position.homogeneous();
        float depth = clip_pos.z() / clip_pos.w();
        Vector3f world_pos = (context.model * position.homogeneous()).dehomogeneous();
        Matrix4f normal_matrix = context.model_normoal_matrix;
        Vector3f transformed_normal = (normal_matrix * normal.homogeneous()).dehomogeneous();

        // 检查是否为0向量，避免normalize()抛出异常
        Vector3f world_normal;
        if (transformed_normal.length() > 1e-6f) {
            world_normal = transformed_normal.normalize();
        } else {
            world_normal = Vector3f{0, 0, 1};  // 默认朝向+Z
        }

        // 调试：打印法线变换
        static int debugNormTransCount = 0;
        if (debugNormTransCount < 15) {
            std::cout << "  normal_transform " << debugNormTransCount << ":\n";
            std::cout << "    input normal: (" << normal.x() << "," << normal.y() << "," << normal.z() << ")\n";
            std::cout << "    normal_matrix:\n";
            for (int i = 0; i < 3; i++) {
                std::cout << "      ";
                for (int j = 0; j < 3; j++) {
                    std::cout << normal_matrix(i,j);
                    if (j < 2) std::cout << ",";
                }
                std::cout << "\n";
            }
            std::cout << "    transformed: (" << transformed_normal.x() << "," << transformed_normal.y() << "," << transformed_normal.z() << ")\n";
            std::cout << "    world_normal: (" << world_normal.x() << "," << world_normal.y() << "," << world_normal.z() << ")\n";
            debugNormTransCount++;
        }

        return VertexOutput{
            clip_pos,
            world_pos,
            world_normal,
            texcoord,
            color,
            depth
        };
    };

    /**
     * @brief 便捷重载：仅处理位置
     */
    static VertexOutput process(const Vector3f& position, const RenderContext& context) {
        Vector4f clip_pos = context.mvp * position.homogeneous();
        float depth = clip_pos.z() / clip_pos.w();
        Vector3f world_pos = (context.model * position.homogeneous()).dehomogeneous();

        return VertexOutput{
            clip_pos,
            world_pos,
            Vector3f{0, 0, 1},
            Vector2f{0, 0},
            Color::get_white(),
            depth
        };
    };

    /**
     * @brief 便捷重载：处理位置和法线
     */
    static VertexOutput process(const Vector3f& position,
                                const Vector3f& normal, const RenderContext& context) {
        Vector4f clip_pos = context.mvp * position.homogeneous();
        float depth = clip_pos.z() / clip_pos.w();
        Vector3f world_pos = (context.model * position.homogeneous()).dehomogeneous();
        Matrix4f normal_matrix = context.model_normoal_matrix;
        Vector3f transformed_normal = (normal_matrix * normal.homogeneous()).dehomogeneous();

        // 检查是否为0向量，避免normalize()抛出异常
        Vector3f world_normal;
        if (transformed_normal.length() > 1e-6f) {
            world_normal = transformed_normal.normalize();
        } else {
            world_normal = Vector3f{0, 0, 1};  // 默认朝向+Z
        }

        return VertexOutput{
            clip_pos,
            world_pos,
            world_normal,
            Vector2f{0, 0},
            Color::get_white(),
            depth
        };
    };
};

}  // namespace rasterizer
