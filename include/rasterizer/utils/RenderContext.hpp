/**
 * @file RenderContext.hpp
 * @brief 渲染上下文 - 集中管理所有渲染状态
 * @author Gushiina
 * @version 1.0
 *
 * @note 属于 utils 工具类模块
 * @note 采用方案A：状态集中管理，各模块通过 RenderContext 获取状态
 */

#pragma once

#include "rasterizer/Viewport.hpp"
#include "rasterizer/core/Color.hpp"
#include "rasterizer/math/Matrix.hpp"

namespace rasterizer {

/**
 * @class RenderContext
 * @brief 渲染上下文类
 * @details 集中管理渲染所需的所有状态：矩阵变换、视口、光照、渲染选项等
 *
 * @note 各渲染模块（VertexShader, FragmentShader等）通过 RenderContext 获取状态
 * @note 避免了到处传参，同时保持模块间的松耦合
 */
class RenderContext {
   public:
    // ==================== 矩阵状态 ====================

    Matrix4f model;       // 模型矩阵

    Matrix4f view;        // 视图矩阵
    Matrix4f projection;  // 投影矩阵

    Matrix4f mvp;         // MVP矩阵  到裁剪空间（自动计算：projection * view * model）
 
    Matrix4f ortho;       // 正交矩阵 到NDC空间

    Matrix4f model_normoal_matrix;

    // ==================== 视口 ====================

    Viewport viewport;  // 视口参数

    // ==================== 清屏颜色 ====================

    Color clear_color{Vector3f{0, 0, 0}};  // 清屏颜色，默认黑色

    // ==================== 渲染状态开关 ====================

    bool depth_test_enabled = true;   // 深度测试开关

    bool depth_write_enabled = true;  // 深度写入开关

    bool blending_enabled = false;    // 混合开关

    bool cull_face_enabled = false;   // 面剔除开关

    // ==================== 相机状态 ====================

    Vector3f camera_position{0, 0, 5};  // 相机位置（世界空间）

    // ==================== 光照参数 ====================

    Color ambient_color{Vector3f{200, 200, 200}};      // 环境光颜色

    Color diffuse_color{Vector3f{200, 200, 200}};   // 漫反射颜色

    Color specular_color{Vector3f{255, 255, 255}};  // 镜面反射颜色

    Vector3f light_position{Vector3f{5, 5, 5}};  // 光源位置

    Color light_color{Vector3f{255, 255, 255}};  // 光源颜色

    float shininess = 32.0f;                     // 高光系数

    // ==================== 构造函数 ====================

    RenderContext();

    // ==================== 矩阵设置接口 ====================

    void setModel(const Matrix4f& m) {
        model = m;
        // 对于旋转矩阵，inverse().transpose()应该等于transpose()
        // 但inverse()有bug，临时用transpose()代替
        model_normoal_matrix = model.transpose();
        updateMVP();
    };
    void setView(const Matrix4f& m) {
        view = m;
        updateMVP();
    };
    void setCameraPosition(const Vector3f& pos) {
        camera_position = pos;
    };
    void setProjection(const Matrix4f& m) {
        projection = m;
        updateMVP();
    };
    void setMatrices(const Matrix4f& m, const Matrix4f& v, const Matrix4f& p) {
        model = m;
        model_normoal_matrix = model.inverse().transpose();
        view = v;
        projection = p;
        updateMVP();
    };

    // ==================== 视口设置 ====================

    void setViewport(int width, int height) {
        viewport = Viewport(width, height);
    };
    void setViewport(int x, int y, int width, int height) {
        viewport = Viewport(x, y, width, height);
    };

    // ==================== 颜色设置 ====================

    void setClearColor(const Color& color) { clear_color = color; };

    // ==================== 光照设置 ====================

    void setLightPosition(const Vector3f& pos) { light_position = pos; };
    void setLightColor(const Color& color) { light_color = color; };
    void setAmbientColor(const Color& color) { ambient_color = color; };
    void setShininess(float s) { shininess = s; };

    // ==================== 状态开关 ====================

    void enableDepthTest() { depth_test_enabled = true; };
    void disableDepthTest() { depth_test_enabled = false; };
    void enableDepthWrite() { depth_write_enabled = true; };
    void disableDepthWrite() { depth_write_enabled = false; };
    void enableBlending() { blending_enabled = true; };
    void disableBlending() { blending_enabled = false; };
    void enableCullFace() { cull_face_enabled = true; };
    void disableCullFace() { cull_face_enabled = false; };

    // ==================== Getter方法（供ImGui控制面板使用） ====================

    const Vector3f& getLightPosition() const { return light_position; };
    const Color& getLightColor() const { return light_color; };
    const Color& getAmbientColor() const { return ambient_color; };
    float getShininess() const { return shininess; };
    const Vector3f& getCameraPosition() const { return camera_position; };
    bool isCullFaceEnabled() const { return cull_face_enabled; };
    bool isDepthTestEnabled() const { return depth_test_enabled; };
    int getViewportWidth() const { return viewport.width; };
    int getViewportHeight() const { return viewport.height; };

    // ==================== 内部计算 ====================

    void updateMVP() {
        mvp = projection * view * model;
    };  // 更新 MVP 矩阵
};

}  // namespace rasterizer
