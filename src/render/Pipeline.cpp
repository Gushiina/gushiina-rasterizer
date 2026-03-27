#include "rasterizer/render/Pipeline.hpp"

#include <fstream>
#include <iostream>

#include "rasterizer/render/FragmentShader.hpp"
#include "rasterizer/render/PrimitiveAssembly.hpp"
#include "rasterizer/render/Rasterizer.hpp"
#include "rasterizer/render/VertexShader.hpp"

namespace {
std::ofstream* g_debugLog = nullptr;
}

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
        statsPrinted = true;
    }
}

void Pipeline::processTriangle(const Mesh& mesh, const std::vector<FaceIndex>& face, size_t offset,
                               int* culledCount, int* processedCount) {
    if (face.size() < 3 || !context_ || !framebuffer_) {
        return;
    }

    static int triangleCounter = 0;
    static bool debugLogged = false;

    const int idx0 = face[0].v;
    const int idx1 = face[1].v;
    const int idx2 = face[2].v;

    Vector3f pos0 = mesh.verts[idx0];
    Vector3f pos1 = mesh.verts[idx1];
    Vector3f pos2 = mesh.verts[idx2];

    Vector3f normal0 = (face[0].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[0].vn];
    Vector3f normal1 = (face[1].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[1].vn];
    Vector3f normal2 = (face[2].vn < 0 || mesh.normals.empty()) ? Vector3f{0, 0, 1} : mesh.normals[face[2].vn];

    Vector2f texcoord0 = (face[0].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[0].vt];
    Vector2f texcoord1 = (face[1].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[1].vt];
    Vector2f texcoord2 = (face[2].vt < 0 || mesh.texcoords.empty()) ? Vector2f{0, 0} : mesh.texcoords[face[2].vt];

    // 根据顶点Y坐标设置颜色：上方为红色，下方为绿色
    Color color0{Vector3f{255, 255, 255}};   // 白色
    Color color1{Vector3f{255, 255, 255}};   // 白色
    Color color2{Vector3f{255, 255, 255}};   // 白色

    VertexOutput vo0 = VertexShader::process(pos0, normal0, texcoord0, color0, *context_);
    VertexOutput vo1 = VertexShader::process(pos1, normal1, texcoord1, color1, *context_);
    VertexOutput vo2 = VertexShader::process(pos2, normal2, texcoord2, color2, *context_);

    if (!PrimitiveAssembly::frustumCull(vo0, vo1, vo2)) {
        if (culledCount) (*culledCount)++;
        return;
    }

    if (processedCount) (*processedCount)++;

    auto screenVerts = PrimitiveAssembly::assembleTriangle(vo0, vo1, vo2, *context_);

    if (screenVerts.size() < 3) {
        return;
    }

    // 调试日志：记录每个三角形的顶点信息
    // REMOVED FOR DEBUG

    if (context_->cull_face_enabled) {
        if (!PrimitiveAssembly::backfaceCull(screenVerts[0], screenVerts[1], screenVerts[2])) {
            if (culledCount) (*culledCount)++;
            return;
        }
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