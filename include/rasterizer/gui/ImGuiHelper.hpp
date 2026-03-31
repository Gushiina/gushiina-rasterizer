/**
 * @file ImGuiHelper.hpp
 * @brief ImGui控制面板辅助类
 * @author Gushiina
 * @version 1.0
 */

#ifndef RASTERIZER_GUI_IMGUI_HELPER_HPP
#define RASTERIZER_GUI_IMGUI_HELPER_HPP

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <functional>
#include <string>
#include <vector>

namespace rasterizer {

/**
 * @brief 预设分辨率结构
 */
struct Resolution {
    std::string name;
    int width;
    int height;

    Resolution(const std::string& n, int w, int h) : name(n), width(w), height(h) {}
};

/**
 * @brief ImGui控制面板类
 */
class ImGuiHelper {
public:
    /**
     * @brief 初始化ImGui
     * @param window GLFW窗口指针
     */
    static void init(GLFWwindow* window);

    /**
     * @brief 关闭ImGui
     */
    static void shutdown();

    /**
     * @brief 开始新的一帧
     */
    static void newFrame();

    /**
     * @brief 渲染ImGui
     */
    static void render();

    /**
     * @brief 获取预设分辨率列表
     */
    static const std::vector<Resolution>& getResolutions();

    /**
     * @brief 扫描models目录获取可用模型列表
     * @return 模型路径列表（相对于models目录）
     */
    static std::vector<std::string> getAvailableModels();

    /**
     * @brief 显示启动分辨率选择对话框
     * @return 选择的分辨率索引，-1表示取消
     */
    static int showResolutionDialog();

private:
    static bool s_initialized;
};

}  // namespace rasterizer

#endif  // RASTERIZER_GUI_IMGUI_HELPER_HPP
