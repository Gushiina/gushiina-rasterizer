/**
 * @file RenderControlsPanel.hpp
 * @brief 渲染控制面板
 */

#ifndef RASTERIZER_GUI_RENDER_CONTROLS_PANEL_HPP
#define RASTERIZER_GUI_RENDER_CONTROLS_PANEL_HPP

#include "rasterizer/utils/RenderContext.hpp"
#include "rasterizer/gui/ImGuiHelper.hpp"
#include "rasterizer/render/FragmentShader.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/core/Color.hpp"
#include <string>
#include <vector>

namespace rasterizer {

class RenderControlsPanel {
public:
    static void show(RenderContext& context, std::string& selectedModel) {
        // 创建置顶窗口
        ImGuiWindowFlags flags = ImGuiWindowFlags_AlwaysAutoResize |
                                ImGuiWindowFlags_NoMove;
        ImGui::SetNextWindowBgAlpha(0.9f);

        if (!ImGui::Begin("Render Controls", nullptr, flags)) {
            ImGui::End();
            return;
        }

        // ========== 分辨率信息 ==========
        ImGui::Text("Resolution: %d x %d",
                   context.getViewportWidth(),
                   context.getViewportHeight());

        ImGui::Separator();

        // ========== 模型选择 ==========
        if (ImGui::CollapsingHeader("Model Selection", ImGuiTreeNodeFlags_DefaultOpen)) {
            // 动态获取models目录下的模型列表
            static std::vector<std::string> modelList = ImGuiHelper::getAvailableModels();

            ImGui::Text("Select Model:");
            if (modelList.empty()) {
                ImGui::TextColored(ImVec4(1, 0, 0, 1), "No models found!");
            } else {
                for (const auto& model : modelList) {
                    bool isSelected = (selectedModel == model);
                    // 显示不带models/前缀的路径
                    if (ImGui::Selectable(model.c_str(), isSelected)) {
                        selectedModel = model;
                    }
                    if (isSelected) {
                        ImGui::SetItemDefaultFocus();
                    }
                }
            }

            ImGui::Spacing();
            ImGui::Text("Current: %s", selectedModel.c_str());
        }

        ImGui::Spacing();

        // ========== 光照参数 ==========
        if (ImGui::CollapsingHeader("Lighting", ImGuiTreeNodeFlags_DefaultOpen)) {
            // 光源位置
            float lightPos[3] = {
                context.getLightPosition().x(),
                context.getLightPosition().y(),
                context.getLightPosition().z()
            };
            if (ImGui::DragFloat3("Light Position", lightPos, 0.1f, -20.0f, 20.0f)) {
                context.setLightPosition(Vector3f{lightPos[0], lightPos[1], lightPos[2]});
            }

            ImGui::Spacing();

            // 光源颜色
            float lightColor[3] = {
                context.getLightColor().value.x() / 255.0f,
                context.getLightColor().value.y() / 255.0f,
                context.getLightColor().value.z() / 255.0f
            };
            if (ImGui::ColorEdit3("Light Color", lightColor)) {
                context.setLightColor(Color{Vector3f{
                    lightColor[0] * 255.0f,
                    lightColor[1] * 255.0f,
                    lightColor[2] * 255.0f
                }});
            }

            ImGui::Spacing();

            // 环境光
            float ambient[3] = {
                context.getAmbientColor().value.x() / 255.0f,
                context.getAmbientColor().value.y() / 255.0f,
                context.getAmbientColor().value.z() / 255.0f
            };
            if (ImGui::ColorEdit3("Ambient Light", ambient)) {
                context.setAmbientColor(Color{Vector3f{
                    ambient[0] * 255.0f,
                    ambient[1] * 255.0f,
                    ambient[2] * 255.0f
                }});
            }

            ImGui::Spacing();

            // 高光系数
            float shininess = context.getShininess();
            if (ImGui::SliderFloat("Shininess", &shininess, 1.0f, 128.0f)) {
                context.setShininess(shininess);
            }
        }

        ImGui::Spacing();

        // ========== 渲染选项 ==========
        if (ImGui::CollapsingHeader("Render Options", ImGuiTreeNodeFlags_DefaultOpen)) {
            // 背面剔除 - 直接修改成员变量
            bool cullFace = context.isCullFaceEnabled();
            if (ImGui::Checkbox("Backface Culling", &cullFace)) {
                // 直接修改成员变量而不是调用enable/disable方法
                if (cullFace) {
                    context.cull_face_enabled = true;
                } else {
                    context.cull_face_enabled = false;
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Toggle##Cull")) {
                context.cull_face_enabled = !context.cull_face_enabled;
            }

            // 深度测试 - 直接修改成员变量
            bool depthTest = context.isDepthTestEnabled();
            if (ImGui::Checkbox("Depth Test", &depthTest)) {
                // 直接修改成员变量
                if (depthTest) {
                    context.depth_test_enabled = true;
                } else {
                    context.depth_test_enabled = false;
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Toggle##Depth")) {
                context.depth_test_enabled = !context.depth_test_enabled;
            }

            // 显示当前状态（实时读取）
            ImGui::Text("Status:");
            ImGui::SameLine();
            ImGui::TextColored(context.isCullFaceEnabled() ? ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1),
                             "Cull: %s", context.isCullFaceEnabled() ? "ON" : "OFF");
            ImGui::SameLine();
            ImGui::TextColored(context.isDepthTestEnabled() ? ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1),
                             "Depth: %s", context.isDepthTestEnabled() ? "ON" : "OFF");

            // 着色模式选择
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Text("Shade Mode:");

            const char* shadeModeNames[] = {
                "Flat",
                "Phong",
                "Debug",
                "Depth Debug",
                "Gradient"
            };

            // 获取当前着色模式
            int currentMode = static_cast<int>(FragmentShader::shade_mode);

            ImGui::PushItemWidth(150);
            if (ImGui::Combo("##ShadeMode", &currentMode, shadeModeNames, IM_ARRAYSIZE(shadeModeNames))) {
                FragmentShader::setShadeMode(static_cast<ShadeMode>(currentMode));
            }
            ImGui::PopItemWidth();
        }

        ImGui::Spacing();

        // ========== 相机信息 ==========
        if (ImGui::CollapsingHeader("Camera Info")) {
            ImGui::Text("Position: (%.2f, %.2f, %.2f)",
                       context.getCameraPosition().x(),
                       context.getCameraPosition().y(),
                       context.getCameraPosition().z());

            ImGui::Text("\nControls:");
            ImGui::Text("  W/S - Rotate Up/Down");
            ImGui::Text("  A/D - Rotate Left/Right");
            ImGui::Text("  +/- - Adjust sensitivity");
            ImGui::Text("  ESC - Exit");
        }

        ImGui::End();
    }
};

}  // namespace rasterizer

#endif  // RASTERIZER_GUI_RENDER_CONTROLS_PANEL_HPP
