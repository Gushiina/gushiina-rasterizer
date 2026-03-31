/**
 * @file main.cpp
 * @brief 软件光栅化渲染器 - 入口程序
 * @author Gushiina
 * @version 1.0
 */

#include <GLFW/glfw3.h>

#include <fstream>
#include <iostream>

#include "rasterizer/buffer/Framebuffer.hpp"
#include "rasterizer/core/GLFW.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/gui/ImGuiHelper.hpp"
#include "rasterizer/gui/RenderControlsPanel.hpp"
#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Transform.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/render/FragmentShader.hpp"
#include "rasterizer/render/Pipeline.hpp"

using namespace rasterizer;

int main() {
    // ==================== 窗口分辨率（全局）====================
    int WINDOW_WIDTH = 800;   // 默认值
    int WINDOW_HEIGHT = 600;  // 默认值

    // ==================== GLFW 初始化 ====================
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    try {
        // ==================== 创建启动窗口（用于分辨率选择）====================
        const int START_WIDTH = 640;
        const int START_HEIGHT = 480;
        Window startWindow(START_WIDTH, START_HEIGHT, "Software Rasterizer - Select Resolution");
        startWindow.makeContextCurrent();

        // 初始化ImGui
        ImGuiHelper::init(startWindow.getGLFWWindow());

        // 显示分辨率选择对话框
        int selectedResolution = -1;
        std::cout << "Select resolution from the dialog window...\n";

        while (!startWindow.shouldClose() && selectedResolution == -1) {
            ImGuiHelper::newFrame();

            selectedResolution = ImGuiHelper::showResolutionDialog();

            ImGuiHelper::render();

            startWindow.swapBuffers();
            startWindow.pollEvents();
        }

        ImGuiHelper::shutdown();

        // 如果用户取消，退出程序
        if (selectedResolution == -1) {
            glfwTerminate();
            return 0;
        }

        // 获取选择的分辨率
        const auto& resolutions = ImGuiHelper::getResolutions();
        WINDOW_WIDTH = resolutions[selectedResolution].width;
        WINDOW_HEIGHT = resolutions[selectedResolution].height;

        std::cout << "Selected resolution: " << WINDOW_WIDTH << " x " << WINDOW_HEIGHT << "\n";

    } catch (const GLFWException& e) {
        std::cerr << "GLFW Error: " << e.what() << "\n";
        glfwTerminate();
        return -1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        ImGuiHelper::shutdown();
        glfwTerminate();
        return -1;
    }

    // ==================== 创建主渲染窗口 ====================
    try {
        Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Software Rasterizer");
        window.makeContextCurrent();

        // 初始化ImGui
        ImGuiHelper::init(window.getGLFWWindow());

        // 加载模型
        Mesh mesh;
        std::string selectedModel = "cube/cube_triangle";
        mesh.load_obj("models/" + selectedModel + ".obj");

        // 初始化渲染组件
        Framebuffer framebuffer(WINDOW_WIDTH, WINDOW_HEIGHT);
        RenderContext context;
        Pipeline pipeline;

        // 设置渲染状态
        context.setViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        FragmentShader::setShadeMode(ShadeMode::Phong);
        context.enableCullFace();

        // 相机参数
        Matrix4f model = Transform::identity();
        float cameraRadius = 5.0f;
        float cameraTheta = 0.0f;
        float cameraPhi = 0.0f;
        float rotationSensitivity = 0.02f;
        Vector3f target{0, 0, 0};

        auto calculateCameraPosition = [&]() {
            float x = cameraRadius * std::cos(cameraPhi) * std::sin(cameraTheta);
            float y = cameraRadius * std::sin(cameraPhi);
            float z = cameraRadius * std::cos(cameraPhi) * std::cos(cameraTheta);
            return Vector3f{x, y, z};
        };

        Vector3f cameraPos = calculateCameraPosition();
        Matrix4f view = Transform::lookAt(cameraPos, target, {0, 1, 0});
        float fov = 3.14159f / 3;
        float aspect = (float)WINDOW_WIDTH / WINDOW_HEIGHT;
        Matrix4f proj = Transform::perspective(fov, aspect, 0.1f, 100.0f);

        context.setModel(model);
        context.setView(view);
        context.setProjection(proj);
        context.setCameraPosition(cameraPos);

        pipeline.setContext(context);
        pipeline.setFramebuffer(framebuffer);

        std::cout << "Render loop started. Press ESC to exit.\n";
        std::cout << "Controls:\n";
        std::cout << "  W/S - Rotate camera up/down\n";
        std::cout << "  A/D - Rotate camera left/right\n";
        std::cout << "  +/- - Adjust sensitivity\n";

        bool plusPressed = false;
        bool minusPressed = false;

        // ==================== 渲染循环 ====================
        while (!window.shouldClose()) {
            // 键盘输入
            if (window.getKey(GLFW_KEY_W) == GLFW_PRESS) {
                cameraPhi += rotationSensitivity;
                if (cameraPhi > 3.14159f / 2.0f) cameraPhi = 3.14159f / 2.0f;
            }
            if (window.getKey(GLFW_KEY_S) == GLFW_PRESS) {
                cameraPhi -= rotationSensitivity;
                if (cameraPhi < -3.14159f / 2.0f) cameraPhi = -3.14159f / 2.0f;
            }
            if (window.getKey(GLFW_KEY_A) == GLFW_PRESS) {
                cameraTheta -= rotationSensitivity;
            }
            if (window.getKey(GLFW_KEY_D) == GLFW_PRESS) {
                cameraTheta += rotationSensitivity;
            }

            bool currentPlus = window.getKey(GLFW_KEY_EQUAL) == GLFW_PRESS || window.getKey(GLFW_KEY_KP_ADD) == GLFW_PRESS;
            bool currentMinus = window.getKey(GLFW_KEY_MINUS) == GLFW_PRESS || window.getKey(GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS;

            if (currentPlus && !plusPressed) {
                rotationSensitivity *= 1.5f;
                if (rotationSensitivity > 0.2f) rotationSensitivity = 0.2f;
            }
            if (currentMinus && !minusPressed) {
                rotationSensitivity *= 0.67f;
                if (rotationSensitivity < 0.001f) rotationSensitivity = 0.001f;
            }
            plusPressed = currentPlus;
            minusPressed = currentMinus;

            // 更新相机
            cameraPos = calculateCameraPosition();
            view = Transform::lookAt(cameraPos, target, {0, 1, 0});
            context.setView(view);
            context.setCameraPosition(cameraPos);

            // 渲染
            pipeline.begin();
            pipeline.drawMesh(mesh);
            pipeline.end();

            // 获取颜色缓冲
            const auto& colorBuf = framebuffer.getColorBuffer();
            static std::vector<Vector3f> normalizedColorBuf;
            normalizedColorBuf.resize(WINDOW_WIDTH * WINDOW_HEIGHT);
            for (size_t i = 0; i < colorBuf.size(); ++i) {
                normalizedColorBuf[i] = Vector3f{
                    colorBuf[i].value.x() / 255.0f,
                    colorBuf[i].value.y() / 255.0f,
                    colorBuf[i].value.z() / 255.0f};
            }

            // 渲染到屏幕
            glClear(GL_COLOR_BUFFER_BIT);
            glDrawPixels(WINDOW_WIDTH, WINDOW_HEIGHT, GL_RGB, GL_FLOAT, normalizedColorBuf.data());

            // ImGui渲染
            ImGuiHelper::newFrame();
            RenderControlsPanel::show(context, selectedModel);

            // 检查是否需要重新加载模型
            static std::string lastSelectedModel = selectedModel;
            if (selectedModel != lastSelectedModel) {
                std::cout << "Loading model: " << selectedModel << "\n";
                mesh.load_obj("models/" + selectedModel + ".obj");
                std::cout << "Model faces count: " << mesh.faces.size() << "\n";
                lastSelectedModel = selectedModel;
            }

            ImGuiHelper::render();

            // 交换缓冲和处理事件
            window.swapBuffers();
            window.pollEvents();

            if (window.getKey(GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window.get(), GL_TRUE);
            }
        }

        ImGuiHelper::shutdown();

    } catch (const GLFWException& e) {
        std::cerr << "GLFW Error: " << e.what() << "\n";
        glfwTerminate();
        return -1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        glfwTerminate();
        return -1;
    }

    glfwTerminate();
    return 0;
}
