#pragma once

#include <string>
#include <vector>

#include "rasterizer/math/Vector.hpp"

using Vector3f = rasterizer::Vector3f;
using Vector2f = rasterizer::Vector2f;

namespace rasterizer {

struct FaceIndex {
    int v;   // 顶点索引
    int vt;  // 纹理坐标索引（-1表示没有）
    int vn;  // 法线索引（-1表示没有）
};

class Mesh {
   public:

    // 结构定义

    std::vector<rasterizer::Vector3f> verts;      // 顶点位置
    std::vector<rasterizer::Vector3f> normals;    // 法线
    std::vector<rasterizer::Vector2f> texcoords;  // 纹理坐标
    std::vector<std::vector<FaceIndex>> faces;    // 面（带索引）

    // 默认构造

    Mesh() = default;

    // load_obj实现

    void load_obj(const std::string& file_path);
};

}  // namespace rasterizer
