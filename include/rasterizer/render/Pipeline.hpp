/**
 * @file Pipeline.hpp
 * @brief 渲染管线 - 协调渲染流程
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 render 渲染管线模块
 * @note 单一职责：协调各渲染阶段，按顺序执行
 * @note 不做具体计算，只负责调度
 */

#pragma once

#include "rasterizer/utils/RenderContext.hpp"
#include "rasterizer/buffer/Framebuffer.hpp"
#include "rasterizer/render/VertexShader.hpp"
#include "rasterizer/render/PrimitiveAssembly.hpp"
#include "rasterizer/render/Rasterizer.hpp"
#include "rasterizer/render/FragmentShader.hpp"
#include "rasterizer/core/Mesh.hpp"

namespace rasterizer {

/**
 * @class Pipeline
 * @brief 渲染管线
 * @details 协调整个渲染流程的类
 */
class Pipeline {
public:
    Pipeline();
    
    void setContext(RenderContext& context);
    void setFramebuffer(Framebuffer& framebuffer);
    
    /**
     * @brief 开始渲染
     * @note 清空帧缓冲
     */
    void begin();
    
    /**
     * @brief 绘制网格
     * @param mesh 要绘制的网格
     */
    void drawMesh(const Mesh& mesh);
    
    /**
     * @brief 结束渲染
     */
    void end();
    
    /**
     * @brief 清空帧缓冲
     */
    void clear();
    
private:
    RenderContext* context_ = nullptr;
    Framebuffer* framebuffer_ = nullptr;
    
    void processTriangle(const Mesh& mesh, const std::vector<FaceIndex>& face, size_t offset);
};

}  // namespace rasterizer
