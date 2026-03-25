/**
 * @file Framebuffer.hpp
 * @brief 帧缓冲 - 像素存储与深度测试
 * @author Gushiina
 * @version 1.0
 *
 * @note 属于 buffer 缓冲区模块
 * @note 单一职责：管理颜色缓冲和深度缓冲
 */

#pragma once

#include <limits>
#include <vector>

#include "rasterizer/core/Color.hpp"

namespace rasterizer {

class Framebuffer {
   private:
    int width_;
    int height_;
    std::vector<Color> color_buf_;
    std::vector<float> depth_buf_;

    int getIndex(int x, int y) const {
        return (height_ - 1 - y) * width_ + x;
    }

   public:
    Framebuffer(int width, int height)
        : width_(width),
          height_(height),
          color_buf_(width_ * height_, Color{Vector3f{0, 0, 0}}),
          depth_buf_(width_ * height_, std::numeric_limits<float>::infinity()) {}

    void clear() {
        color_buf_.assign(width_ * height_, Color{Vector3f{0, 0, 0}});
        depth_buf_.assign(width_ * height_, std::numeric_limits<float>::infinity());
    }

    void writePixel(int x, int y, const Color& color) {
        int index = getIndex(x, y);
        color_buf_[index] = color;
    }

    Color readPixel(int x, int y) const {
        int index = getIndex(x, y);
        return color_buf_[index];
    }

    void writeDepth(int x, int y, float depth) {
        int index = getIndex(x, y);
        depth_buf_[index] = depth;
    }

    float readDepth(int x, int y) const {
        int index = getIndex(x, y);
        return depth_buf_[index];
    }

    bool testDepth(int x, int y, float depth) {
        int index = getIndex(x, y);
        if (depth <= depth_buf_[index]) {
            depth_buf_[index] = depth;
            return true;
        }
        return false;
    }

    const std::vector<Color>& getColorBuffer() const {
        return color_buf_;
    }

    const std::vector<float>& getDepthBuffer() const {
        return depth_buf_;
    }

    int getWidth() const {
        return width_;
    }

    int getHeight() const {
        return height_;
    }
};

}  // namespace rasterizer
