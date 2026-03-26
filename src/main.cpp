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
#include <iostream>

#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/math/Transform.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/core/GLFW.hpp"
#include "rasterizer/buffer/Framebuffer.hpp"
#include "rasterizer/render/Pipeline.hpp"
#include "rasterizer/render/FragmentShader.hpp"

using namespace rasterizer;

const int WINDOW_WIDTH = 800;   // 窗口宽度
const int WINDOW_HEIGHT = 600; // 窗口高度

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
        
        // 设置着色模式：Flat（平面着色）或 Phong（Phong 光照）
        FragmentShader::setShadeMode(ShadeMode::Phong);

        // ==================== 设置变换矩阵 ====================
        // Model 矩阵：模型自身的变换（旋转、缩放、平移）
        Matrix4f model = Transform::rotation_y(3.14159f / 4);
        
        // View 矩阵：相机/观察者变换（决定从哪个角度看）
        // lookAt(相机位置, 观察目标, 上方向)
        Matrix4f view = Transform::lookAt({0, 0, 5}, {0, 0, 0}, {0, 1, 0});
        
        // Projection 矩阵：投影变换（透视或正交）
        // perspective(视野角度, 宽高比, 近裁剪面, 远裁剪面)
        Matrix4f proj = Transform::perspective(3.14159f / 3, (float)WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);
        
        // 将矩阵设置到渲染上下文
        context.setModel(model);
        context.setView(view);
        context.setProjection(proj);
        
        // 设置相机位置（用于 Phong 光照计算视线方向）
        context.setCameraPosition({0, 0, 5});

        // ==================== 注入依赖 ====================
        // Pipeline 需要 RenderContext 和 Framebuffer 来执行渲染
        pipeline.setContext(context);
        pipeline.setFramebuffer(framebuffer);

        std::cout << "Render loop started. Press ESC to exit.\n";

        // ==================== 渲染循环 ====================
        // 渲染循环：每帧执行一次，直到用户关闭窗口
        while (!window.shouldClose()) {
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

            // glClear()：清空 OpenGL 的颜色缓冲
            // GL_COLOR_BUFFER_BIT 表示清空颜色缓冲
            glClear(GL_COLOR_BUFFER_BIT);

            // glDrawPixels()：将内存中的像素数据绘制到屏幕上
            // 参数：宽度、高度、格式、类型、数据指针
            // 这里把软件渲染的结果通过 OpenGL 显示出来
            glDrawPixels(WINDOW_WIDTH, WINDOW_HEIGHT, GL_RGB, GL_FLOAT, colorBuf.data());

            // ==================== GLFW 事件处理 ====================
            // swapBuffers()：交换前后缓冲（双缓冲技术）
            // 防止闪烁，让渲染更流畅
            window.swapBuffers();

            // pollEvents()：处理所有待处理的窗口事件
            // 如：键盘输入、鼠标移动、窗口大小改变等
            // 必须定期调用，否则窗口会卡住无响应
            window.pollEvents();

            // 检查用户是否按下了 ESC 键
            // getKey() 返回按键状态：GLFW_PRESS（按下）或 GLFW_RELEASE（松开）
            if (window.getKey(GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                // 设置窗口应该关闭，渲染循环会退出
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