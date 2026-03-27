/**
 * @file main.cpp
 * @brief 软件光栅化渲染器 - 入口程序
 * @author Gushiina
 * @version 1.0
 * 
 * @note 使用 GLFW 创建窗口
 * @note 使用软件光栅化管线渲染立方体
 * @note 使用 OpenGL glDrawPixels 显示渲染结果
 */

#include <GLFW/glfw3.h>

#include <fstream>
#include <iostream>

#include "rasterizer/buffer/Framebuffer.hpp"
#include "rasterizer/core/GLFW.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Transform.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/render/FragmentShader.hpp"
#include "rasterizer/render/Pipeline.hpp"

using namespace rasterizer;

const int WINDOW_WIDTH = 400;   // 窗口宽度
const int WINDOW_HEIGHT = 300;  // 窗口高度

int main() {
    // ==================== GLFW 初始化 ====================
    // glfwInit() 是 GLFW 库的初始化函数
    // 必须先调用才能使用 GLFW 的其他功能
    // 如果初始化失败返回 false
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    try {
        // ==================== 创建窗口 ====================
        // Window 类是项目封装的 GLFW 窗口包装器
        // 参数：宽度、高度、窗口标题
        Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Software Rasterizer");

        // makeContextCurrent() 让这个窗口成为当前上下文
        // 之后的 OpenGL 调用都会作用在这个窗口上
        window.makeContextCurrent();

        // ==================== 加载模型 ====================
        // Mesh 类用于存储 3D 模型数据（顶点、面、法线等）
        // load_obj() 从 OBJ 文件加载模型
        Mesh mesh;
        mesh.load_obj("models/rock/rock.obj");

        // ==================== 初始化渲染组件 ====================
        // Framebuffer：帧缓冲，存储渲染结果（颜色缓冲 + 深度缓冲）
        Framebuffer framebuffer(WINDOW_WIDTH, WINDOW_HEIGHT);

        // RenderContext：渲染上下文，存储所有渲染状态
        // 包括：变换矩阵、光照参数、视口、渲染开关等
        RenderContext context;

        // Pipeline：渲染管线，协调整个渲染流程
        Pipeline pipeline;

        // ==================== 设置渲染状态 ====================
        // 设置视口（屏幕坐标范围）
        // 参数：左下角 x, 左下角 y, 宽度, 高度
        context.setViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

        // 设置着色模式：Phong
        FragmentShader::setShadeMode(ShadeMode::Phong);

        // 启用背面剔除
        context.enableCullFace();

        // ==================== 设置变换矩阵 ====================
        // Model 矩阵：模型自身的变换（旋转、缩放，平移）
        Matrix4f model = Transform::identity();

        // 环绕相机参数（球坐标系）
        float cameraRadius = 5.0f;
        float cameraTheta = 0.0f;           // 水平角度（弧度）
        float cameraPhi = 0.0f;             // 垂直角度（弧度）
        float rotationSensitivity = 0.02f;  // 默认灵敏度

        // 相机目标点（环绕的中心）
        Vector3f target{0, 0, 0};

        // 计算相机位置（球坐标转笛卡尔坐标）
        auto calculateCameraPosition = [&]() {
            float x = cameraRadius * std::cos(cameraPhi) * std::sin(cameraTheta);
            float y = cameraRadius * std::sin(cameraPhi);
            float z = cameraRadius * std::cos(cameraPhi) * std::cos(cameraTheta);
            return Vector3f{x, y, z};
        };

        Vector3f cameraPos = calculateCameraPosition();

        // View 矩阵：相机/观察者变换（决定从哪个角度看）
        Matrix4f view = Transform::lookAt(cameraPos, target, {0, 1, 0});

        // Projection 矩阵：投影变换（透视或正交）
        float fov = 3.14159f / 3;
        float aspect = (float)WINDOW_WIDTH / WINDOW_HEIGHT;
        Matrix4f proj = Transform::perspective(fov, aspect, 0.1f, 100.0f);

        // 将矩阵设置到渲染上下文
        context.setModel(model);
        context.setView(view);
        context.setProjection(proj);
        context.setCameraPosition(cameraPos);

        // ==================== 注入依赖 ====================
        // Pipeline 需要 RenderContext 和 Framebuffer 来执行渲染
        pipeline.setContext(context);
        pipeline.setFramebuffer(framebuffer);

        std::cout << "Render loop started. Press ESC to exit.\n";
        std::cout << "Model faces count: " << mesh.faces.size() << "\n";
        std::cout << "Controls:\n";
        std::cout << "  WASD - Rotate camera (continuous)\n";
        std::cout << "  +/- - Adjust rotation sensitivity\n";
        std::cout << "  Current sensitivity: " << rotationSensitivity << "\n";

        bool debugPrinted = false;

        // 按键状态用于灵敏度调节
        bool plusPressed = false;
        bool minusPressed = false;

        // ==================== 渲染循环 ====================
        // 渲染循环：每帧执行一次，直到用户关闭窗口
        while (!window.shouldClose()) {
            // ==================== 键盘输入处理（连续旋转）====================
            // W/S: 上下旋转（改变 phi 角度）
            // A/D: 左右旋转（改变 theta 角度）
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

            // +/- 调节灵敏度
            bool currentPlus = window.getKey(GLFW_KEY_EQUAL) == GLFW_PRESS || window.getKey(GLFW_KEY_KP_ADD) == GLFW_PRESS;
            bool currentMinus = window.getKey(GLFW_KEY_MINUS) == GLFW_PRESS || window.getKey(GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS;

            if (currentPlus && !plusPressed) {
                rotationSensitivity *= 1.5f;
                if (rotationSensitivity > 0.2f) rotationSensitivity = 0.2f;
                std::cout << "Sensitivity: " << rotationSensitivity << "\n";
            }
            if (currentMinus && !minusPressed) {
                rotationSensitivity *= 0.67f;
                if (rotationSensitivity < 0.001f) rotationSensitivity = 0.001f;
                std::cout << "Sensitivity: " << rotationSensitivity << "\n";
            }
            plusPressed = currentPlus;
            minusPressed = currentMinus;

            // 更新相机位置
            cameraPos = calculateCameraPosition();

            // 更新 View 矩阵
            view = Transform::lookAt(cameraPos, target, {0, 1, 0});
            context.setView(view);
            context.setCameraPosition(cameraPos);

            // 1. begin()：清空帧缓冲，准备开始新一帧
            pipeline.begin();

            // 2. drawMesh()：执行完整的渲染管线
            //    遍历模型每个三角形，经过 VS → PA → Rasterizer → FS → Framebuffer
            pipeline.drawMesh(mesh);

            // 3. end()：标记帧结束（当前为空实现）
            pipeline.end();

            // ==================== 显示结果 ====================
            // 获取软件渲染的颜色缓冲数据
            const auto& colorBuf = framebuffer.getColorBuffer();

            // 归一化颜色数据（从 0-255 转换到 0-1）
            static std::vector<Vector3f> normalizedColorBuf(WINDOW_WIDTH * WINDOW_HEIGHT);
            for (size_t i = 0; i < colorBuf.size(); ++i) {
                normalizedColorBuf[i] = Vector3f{
                    colorBuf[i].value.x() / 255.0f,
                    colorBuf[i].value.y() / 255.0f,
                    colorBuf[i].value.z() / 255.0f};
            }

            // glClear()：清空 OpenGL 的颜色缓冲
            glClear(GL_COLOR_BUFFER_BIT);

            // glDrawPixels()：将内存中的像素数据绘制到屏幕上
            glDrawPixels(WINDOW_WIDTH, WINDOW_HEIGHT, GL_RGB, GL_FLOAT, normalizedColorBuf.data());

            // ==================== GLFW 事件处理 ====================
            window.swapBuffers();
            window.pollEvents();

            if (window.getKey(GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window.get(), GL_TRUE);
            }
        }
    } catch (const GLFWException& e) {
        // 捕获 GLFW 相关错误
        std::cerr << "GLFW Error: " << e.what() << "\n";
        glfwTerminate();
        return -1;
    } catch (const std::exception& e) {
        // 捕获其他异常（如文件读取失败）
        std::cerr << "Error: " << e.what() << "\n";
        glfwTerminate();
        return -1;
    }

    // ==================== 清理退出 ====================
    // glfwTerminate()：关闭 GLFW，释放所有资源
    glfwTerminate();
    return 0;
}