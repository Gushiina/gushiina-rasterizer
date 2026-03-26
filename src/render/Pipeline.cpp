#include "rasterizer/render/Pipeline.hpp"
#include "rasterizer/render/VertexShader.hpp"
#include "rasterizer/render/PrimitiveAssembly.hpp"
#include "rasterizer/render/Rasterizer.hpp"
#include "rasterizer/render/FragmentShader.hpp"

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

    for (const auto& face : mesh.faces) {
        if (face.size() < 3) {
            continue;
        }
        processTriangle(mesh, face, 0);
    }
}

void Pipeline::processTriangle(const Mesh& mesh, const std::vector<FaceIndex>& face, size_t offset) {
    if (face.size() < 3 || !context_ || !framebuffer_) {
        return;
    }

    const int idx0 = face[0].v - 1;
    const int idx1 = face[1].v - 1;
    const int idx2 = face[2].v - 1;

    Vector3f pos0 = mesh.verts[idx0];
    Vector3f pos1 = mesh.verts[idx1];
    Vector3f pos2 = mesh.verts[idx2];

    Vector3f normal0 = mesh.normals.empty() ? Vector3f{0, 0, 1} : mesh.normals[face[0].vn - 1];
    Vector3f normal1 = mesh.normals.empty() ? Vector3f{0, 0, 1} : mesh.normals[face[1].vn - 1];
    Vector3f normal2 = mesh.normals.empty() ? Vector3f{0, 0, 1} : mesh.normals[face[2].vn - 1];

    Vector2f texcoord0 = mesh.texcoords.empty() ? Vector2f{0, 0} : mesh.texcoords[face[0].vt - 1];
    Vector2f texcoord1 = mesh.texcoords.empty() ? Vector2f{0, 0} : mesh.texcoords[face[1].vt - 1];
    Vector2f texcoord2 = mesh.texcoords.empty() ? Vector2f{0, 0} : mesh.texcoords[face[2].vt - 1];

    Color color0{Vector3f{255, 255, 255}};
    Color color1{Vector3f{255, 255, 255}};
    Color color2{Vector3f{255, 255, 255}};

    VertexOutput vo0 = VertexShader::process(pos0, normal0, texcoord0, color0, *context_);
    VertexOutput vo1 = VertexShader::process(pos1, normal1, texcoord1, color1, *context_);
    VertexOutput vo2 = VertexShader::process(pos2, normal2, texcoord2, color2, *context_);

    if (!PrimitiveAssembly::frustumCull(vo0, vo1, vo2)) {
        return;
    }

    auto screenVerts = PrimitiveAssembly::assembleTriangle(vo0, vo1, vo2, *context_);

    if (screenVerts.size() < 3) {
        return;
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
                framebuffer_->writePixel(x, y, color);
            }
        });
}

}  // namespace rasterizer