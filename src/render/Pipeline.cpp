#include "rasterizer/render/Pipeline.hpp"
#include "rasterizer/render/VertexShader.hpp"
#include "rasterizer/render/PrimitiveAssembly.hpp"
#include "rasterizer/render/Rasterizer.hpp"
#include "rasterizer/render/FragmentShader.hpp"

#include <iostream>

namespace rasterizer {

Pipeline::Pipeline() = default;

void Pipeline::setContext(RenderContext& context) {
    context_ = &context;
}

void Pipeline::setFramebuffer(Framebuffer& framebuffer) {
    framebuffer_ = &framebuffer;
}

void Pipeline::begin() {
    if (framebuffer_) {
        framebuffer_->clear();
    }
}

void Pipeline::end() {
}

void Pipeline::clear() {
    if (framebuffer_) {
        framebuffer_->clear();
    }
}

void Pipeline::drawMesh(const Mesh& mesh) {
    if (!context_ || !framebuffer_) {
        return;
    }

    static bool statsPrinted = false;
    int totalFaces = 0;
    int culledFaces = 0;
    int processedFaces = 0;

    for (const auto& face : mesh.faces) {
        if (face.size() < 3) {
            continue;
        }
        totalFaces++;
        processTriangle(mesh, face, 0, &culledFaces, &processedFaces);
    }

    if (!statsPrinted) {
        std::cout << "Total faces: " << totalFaces
                 << ", Culled: " << culledFaces
                 << ", Processed: " << processedFaces << "\n";
        statsPrinted = true;
    }
}

void Pipeline::processTriangle(const Mesh& mesh, const std::vector<FaceIndex>& face, size_t offset,
                              int* culledCount, int* processedCount) {
    if (face.size() < 3 || !context_ || !framebuffer_) {
        return;
    }

    const int idx0 = face[0].v;
    const int idx1 = face[1].v;
    const int idx2 = face[2].v;

    // 调试：输出索引和顶点
    static int debugIdxCount = 0;
    if (debugIdxCount < 3) {
        std::cout << "Triangle " << debugIdxCount << " indices: " << face[0].v << ", " << face[1].v << ", " << face[2].v << "\n";
        std::cout << "  Vertices: (" << idx0 << "), (" << idx1 << "), (" << idx2 << ")\n";
        debugIdxCount++;
    }

    Vector3f pos0 = mesh.verts[idx0];
    Vector3f pos1 = mesh.verts[idx1];
    Vector3f pos2 = mesh.verts[idx2];

    Vector3f normal0 = (face[0].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[0].vn];
    Vector3f normal1 = (face[1].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[1].vn];
    Vector3f normal2 = (face[2].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[2].vn];

    Vector2f texcoord0 = (face[0].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[0].vt];
    Vector2f texcoord1 = (face[1].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[1].vt];
    Vector2f texcoord2 = (face[2].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[2].vt];

    Color color0{Vector3f{0, 255, 0}};   // 绿色
    Color color1{Vector3f{0, 255, 0}};   // 绿色
    Color color2{Vector3f{0, 255, 0}};   // 绿色

    VertexOutput vo0 = VertexShader::process(pos0, normal0, texcoord0, color0, *context_);
    VertexOutput vo1 = VertexShader::process(pos1, normal1, texcoord1, color1, *context_);
    VertexOutput vo2 = VertexShader::process(pos2, normal2, texcoord2, color2, *context_);

    // 调试：输出顶点的clip_position
    static int debugCount2 = 0;
    if (debugCount2 < 3) {
        std::cout << "Triangle " << debugCount2 << " clip_positions:\n";
        std::cout << "  v0: (" << vo0.clip_position.x() << ", " << vo0.clip_position.y()
                 << ", " << vo0.clip_position.z() << ", " << vo0.clip_position.w() << ") depth=" << vo0.depth << "\n";
        std::cout << "  v1: (" << vo1.clip_position.x() << ", " << vo1.clip_position.y()
                 << ", " << vo1.clip_position.z() << ", " << vo1.clip_position.w() << ") depth=" << vo1.depth << "\n";
        std::cout << "  v2: (" << vo2.clip_position.x() << ", " << vo2.clip_position.y()
                 << ", " << vo2.clip_position.z() << ", " << vo2.clip_position.w() << ") depth=" << vo2.depth << "\n";
        debugCount2++;
    }

    if (!PrimitiveAssembly::frustumCull(vo0, vo1, vo2)) {
        if (culledCount) (*culledCount)++;
        return;
    }

    if (processedCount) (*processedCount)++;

    auto screenVerts = PrimitiveAssembly::assembleTriangle(vo0, vo1, vo2, *context_);

    if (screenVerts.size() < 3) {
        return;
    }

    // 调试：输出前3个三角形的屏幕坐标
    static int debugCount = 0;
    if (debugCount < 3) {
        std::cout << "Triangle " << debugCount << ":\n";
        for (int i = 0; i < 3; i++) {
            std::cout << "  v" << i << ": (" << screenVerts[i].position.x()
                     << ", " << screenVerts[i].position.y() << ")\n";
        }
        debugCount++;
    }

    Rasterizer::rasterizeTriangle(
        screenVerts[0],
        screenVerts[1],
        screenVerts[2],
        *context_,
        [this](int x, int y, const FragmentData& fragment) {
            Color color = FragmentShader::shade(fragment, *context_);

            bool passDepthTest = true;
            if (context_->depth_test_enabled) {
                passDepthTest = framebuffer_->testDepth(x, y, fragment.depth);
            }

            if (passDepthTest) {
                framebuffer_->writeDepth(x, y, fragment.depth);
                framebuffer_->writePixel(x, y, color);
            }
        });
}

}  // namespace rasterizer