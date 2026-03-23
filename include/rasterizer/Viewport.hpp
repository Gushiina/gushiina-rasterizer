/**
 * @file Viewport.hpp
 * @brief 视口数据结构
 * @author Gushiina
 * @version 1.0
 * 
 * @note 视口定义了渲染区域到屏幕的映射
 */

#pragma once

namespace rasterizer {

/**
 * @struct Viewport
 * @brief 视口结构体
 * @details 描述渲染区域到屏幕的映射关系，用于NDC到屏幕坐标的转换
 * 
 * NDC到屏幕坐标的转换公式：
 * screen_x = (ndc_x + 1) * width / 2 + x
 * screen_y = (1 - ndc_y) * height / 2 + y
 * depth     = ndc_z * (max_depth - min_depth) / 2 + (max_depth + min_depth) / 2
 */
struct Viewport {
    int x = 0;           // 视口左下角X坐标
    int y = 0;           // 视口左下角Y坐标
    int width = 800;     // 视口宽度
    int height = 600;    // 视口高度
    float min_depth = 0.0f;   // 深度范围最小值
    float max_depth = 1.0f;   // 深度范围最大值
    
    Viewport() = default;
    
    Viewport(int w, int h) 
        : width(w), height(h) {}
    
    Viewport(int x, int y, int w, int h) 
        : x(x), y(y), width(w), height(h) {}
};

}  // namespace rasterizer
