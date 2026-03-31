/**
 * @file ImGuiHelper.cpp
 * @brief ImGui控制面板辅助类实现
 */

#include "rasterizer/gui/ImGuiHelper.hpp"

#ifdef _WIN32
#include <windows.h>
#endif

namespace rasterizer {

bool ImGuiHelper::s_initialized = false;

// 预设分辨率列表
static std::vector<Resolution> s_resolutions = {
    {"800 x 600", 800, 600},
    {"1024 x 768", 1024, 768},
    {"1280 x 720 (720p)", 1280, 720},
    {"1280 x 800", 1280, 800},
    {"1280 x 1024", 1280, 1024},
    {"1366 x 768", 1366, 768},
    {"1600 x 900", 1600, 900},
    {"1920 x 1080 (1080p)", 1920, 1080},
    {"2560 x 1440 (1440p)", 2560, 1440},
    {"3840 x 2160 (4K)", 3840, 2160},
};

void ImGuiHelper::init(GLFWwindow* window) {
    if (s_initialized) return;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    // DPI缩放 - 自适应显示器DPI
    float dpiScale = 1.0f;
    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    if (primaryMonitor) {
        float xscale, yscale;
        glfwGetMonitorContentScale(primaryMonitor, &xscale, &yscale);
        dpiScale = xscale;
    }
    io.FontGlobalScale = dpiScale;

    // 设置ImGui样式
    ImGui::StyleColorsDark();

    // 初始化OpenGL/GLFW绑定
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    s_initialized = true;
}

void ImGuiHelper::shutdown() {
    if (!s_initialized) return;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    s_initialized = false;
}

void ImGuiHelper::newFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGuiHelper::render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

const std::vector<Resolution>& ImGuiHelper::getResolutions() {
    return s_resolutions;
}

std::vector<std::string> ImGuiHelper::getAvailableModels() {
    std::vector<std::string> models;
    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFile("models/*", &findData);

    if (hFind == INVALID_HANDLE_VALUE) {
        return models;
    }

    do {
        std::string folderName = findData.cFileName;
        if (folderName != "." && folderName != ".." && (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            // 扫描该文件夹下的所有.obj文件
            std::string searchPath = "models/" + folderName + "/*.obj";
            WIN32_FIND_DATA objFindData;
            HANDLE objFind = FindFirstFile(searchPath.c_str(), &objFindData);

            if (objFind != INVALID_HANDLE_VALUE) {
                do {
                    std::string objFileName = objFindData.cFileName;
                    if (objFileName.find(".obj") != std::string::npos) {
                        // 移除.obj扩展名
                        std::string objName = objFileName.substr(0, objFileName.length() - 4);
                        // 返回 folderName/objName 格式
                        std::string modelPath = folderName + "/" + objName;
                        models.push_back(modelPath);
                    }
                } while (FindNextFile(objFind, &objFindData));
                FindClose(objFind);
            }
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);
    return models;
}

int ImGuiHelper::showResolutionDialog() {
    ImGuiIO& io = ImGui::GetIO();

    // 创建全屏居中的窗口
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f),
                           ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(400, 500));

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                            ImGuiWindowFlags_NoResize |
                            ImGuiWindowFlags_NoMove |
                            ImGuiWindowFlags_NoCollapse;

    if (!ImGui::Begin("Select Resolution", nullptr, flags)) {
        ImGui::End();
        return -1;
    }

    ImGui::Text("Select Window Resolution");
    ImGui::Separator();
    ImGui::Spacing();

    static int selected = 0;

    // 显示分辨率列表
    for (int i = 0; i < s_resolutions.size(); i++) {
        std::string label = s_resolutions[i].name;
        if (ImGui::Selectable(label.c_str(), selected == i, 0, ImVec2(350, 0))) {
            selected = i;
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // 确认按钮
    if (ImGui::Button("Start", ImVec2(180, 40))) {
        ImGui::End();
        return selected;
    }

    ImGui::SameLine();

    // 取消按钮
    if (ImGui::Button("Cancel", ImVec2(180, 40))) {
        ImGui::End();
        return -1;
    }

    ImGui::End();

    return -1;  // 继续显示
}

}  // namespace rasterizer
