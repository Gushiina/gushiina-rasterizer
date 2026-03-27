#pragma once

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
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

    void load_obj(const std::string& file_path) {
        std::ifstream file(file_path);
        // 异常处理 使用throw可以强制调用者处理异常问题
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + file_path);
        }
        // 为复用对象的情况做清空处理
        verts.clear();
        normals.clear();
        texcoords.clear();
        faces.clear();

        std::string line;
        while (std::getline(file, line)) {
            // 空格作为分割符 可以把读来得字符串转为流处理逐个处理字符
            std::istringstream iss(line);
            std::string cmd;
            iss >> cmd;

            // 顶点x
            if (cmd == "v") {
                float x, y, z;
                iss >> x >> y >> z;
                verts.push_back(Vector3f({x, y, z}));
            }
            // 法线
            else if (cmd == "vn") {
                float nx, ny, nz;
                iss >> nx >> ny >> nz;
                normals.push_back(Vector3f({nx, ny, nz}));
            }
            // 纹理坐标
            else if (cmd == "vt") {
                float u, v;
                iss >> u >> v;
                texcoords.push_back(Vector2f({u, v}));
            }

            /*================ 面 ================ */
            //  f 1 2 3              # 3个顶点 = 三角形
            //  f 1/2 3/4 5/6       # 顶点+纹理 = 三角形
            //  f 1//3 4//6 7//9    # 顶点+法线 = 三角形
            //  f 1/2/3 4/5/6 7/8/9 # 全部 = 三角形
            //  f 1 2 3 4 5          # 5个顶点 = 五边形（要转三角形）
            //  先忽略顶点个数，统一解析成实体

            else if (cmd == "f") {
                std::vector<FaceIndex> face;  // 解析出来的f实体 一个面的含义是一个面索引的数组
                std::string elem_temp;        // 暂存的信息字符串
                while (iss >> elem_temp) {    // iss>>elem_temp elem_temp此时就是 1//3这样的串
                    // elem_temp这里可能的情况
                    // 1 or 1/2 or 1//2 or 1/2/3

                    // 查找'/'的位置 , 利用 find 查询失败会返回-1
                    size_t pos1 = elem_temp.find('/');
                    size_t pos2 = elem_temp.find('/', pos1 + 1);

                    // 没有'/':
                    if (pos1 == std::string::npos) {
                        int v = std::stoi(elem_temp) - 1;  // obj的索引都是1开头
                        FaceIndex f_idx{v, -1, -1};
                        face.push_back(f_idx);
                    }
                    // 一个'/':
                    if (pos1 != std::string::npos && pos2 == std::string::npos) {
                        std::replace(elem_temp.begin(), elem_temp.end(), '/', ' ');
                        int v, vt;
                        std::istringstream idx_iss(elem_temp);
                        idx_iss >> v >> vt;
                        FaceIndex f_idx{v - 1, vt - 1, -1};
                        face.push_back(f_idx);
                    }
                    // 两个'/':
                    if (pos1 != std::string::npos && pos2 != std::string::npos) {
                        if (pos2 - pos1 == 1) {
                            std::replace(elem_temp.begin(), elem_temp.end(), '/', ' ');
                            int v, vn;
                            std::istringstream idx_iss(elem_temp);
                            idx_iss >> v >> vn;
                            FaceIndex f_idx{v - 1, -1, vn - 1};
                            face.push_back(f_idx);
                        }
                        else {
                            std::replace(elem_temp.begin(), elem_temp.end(), '/', ' ');
                            int v, vt, vn;
                            std::istringstream idx_iss(elem_temp);
                            idx_iss >> v >> vt >> vn;
                            FaceIndex f_idx{v - 1, vt - 1, vn - 1};
                            face.push_back(f_idx);
                        }
                    }
                }

                // 计量处理
                size_t size = face.size();

                if (size < 3) {
                    // 除去不合法情况(跳过这个点的存储)
                    continue;
                }
                else if (size > 3) {
                    // 多边面 三角形分割后存储
                    for (size_t i = 1; i < size - 1; ++i) {
                        faces.push_back({face[0], face[i], face[i + 1]});
                    }
                }
                else {
                    // 符合条件直接存储
                    faces.push_back(face);
                }
            }
            /*================================== */
        }
    }
};

}  // namespace rasterizer
