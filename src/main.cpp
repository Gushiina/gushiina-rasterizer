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
#include <fstream>

#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/math/Transform.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/core/GLFW.hpp"
#include "rasterizer/buffer/Framebuffer.hpp"
#include "rasterizer/render/Pipeline.hpp"
#include "rasterizer/render/FragmentShader.hpp"

using namespace rasterizer;

const int WINDOW_WIDTH = 400;   // 窗口宽度
const int WINDOW_HEIGHT = 300; // 窗口高度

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
        mesh.load_obj("models/cube/cube_triangle.obj");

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

        // 设置着色模式：WireframeDebug（调试用）
        FragmentShader::setShadeMode(ShadeMode::WireframeDebug);

        // ==================== 设置变换矩阵 ====================
        // Model 矩阵：模型自身的变换（旋转、缩放、平移）
        Matrix4f model = Transform::rotation_y(3.14159f / 4);
        
        // View 矩阵：相机/观察者变换（决定从哪个角度看）
        // lookAt(相机位置, 观察目标, 上方向)
        Matrix4f view = Transform::lookAt({0, 0, 5}, {0, 0, 0}, {0, 1, 0});
        
        // Projection 矩阵：投影变换（透视或正交）
        // perspective(视野角度, 宽高比, 近裁剪面, 远裁剪面)
        float fov = 3.14159f / 3;
        float aspect = (float)WINDOW_WIDTH / WINDOW_HEIGHT;
        std::cout << "FOV=" << fov << ", Aspect=" << aspect << "\n";
        std::cout << "tan(FOV/2)=" << std::tan(fov/2) << "\n";
        std::cout << "1/tan(FOV/2)=" << 1.0f/std::tan(fov/2) << "\n";

        Matrix4f proj = Transform::perspective(fov, aspect, 0.1f, 100.0f);
        std::cout << "Projection matrix:\n";
        for (int i = 0; i < 4; i++) {
            std::cout << "  ";
            for (int j = 0; j < 4; j++) {
                std::cout << proj(i,j);
                if (j < 3) std::cout << ", ";
            }
            std::cout << "\n";
        }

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
        std::cout << "Model faces count: " << mesh.faces.size() << "\n";

        // 调试：统计模型顶点Y坐标范围
        float minY = 1e10, maxY = -1e10;
        for (const auto& v : mesh.verts) {
            if (v.y() < minY) minY = v.y();
            if (v.y() > maxY) maxY = v.y();
        }
        std::cout << "Model vertex Y range: [" << minY << ", " << maxY << "]\n";

        // 调试：计算MVP变换后的NDC坐标
        Vector4f testVert = Vector4f{1.0f, 1.0f, 1.0f, 1.0f};  // 立方体右上顶点
        Vector4f modelPos = context.model * testVert;
        std::cout << "After Model: (" << modelPos.x() << "," << modelPos.y()
                 << "," << modelPos.z() << "," << modelPos.w() << ")\n";
        Vector4f viewPos = context.view * modelPos;
        std::cout << "After View: (" << viewPos.x() << "," << viewPos.y()
                 << "," << viewPos.z() << "," << viewPos.w() << ")\n";
        Vector4f clipPos = context.projection * viewPos;
        std::cout << "After Projection: (" << clipPos.x() << "," << clipPos.y()
                 << "," << clipPos.z() << "," << clipPos.w() << ")\n";
        std::cout << "NDC_Y=" << clipPos.y()/clipPos.w() << "\n\n";

        testVert = Vector4f{-1.0f, 1.0f, 1.0f, 1.0f};  // 立方体左上顶点
        modelPos = context.model * testVert;
        std::cout << "Test vertex (-1,1,1) -> After Model: (" << modelPos.x() << "," << modelPos.y()
                 << "," << modelPos.z() << ")\n";
        viewPos = context.view * modelPos;
        std::cout << "After View: (" << viewPos.x() << "," << viewPos.y()
                 << "," << viewPos.z() << "," << viewPos.w() << ")\n";
        clipPos = context.projection * viewPos;
        std::cout << "After Projection: clipY=" << clipPos.y() << ", w=" << clipPos.w()
                 << ", NDC_Y=" << clipPos.y()/clipPos.w() << "\n";

        testVert = Vector4f{1.0f, -1.0f, 1.0f, 1.0f};  // 立方体右下面顶点
        modelPos = context.model * testVert;
        std::cout << "Test vertex (1,-1,1) -> After Model: (" << modelPos.x() << "," << modelPos.y()
                 << "," << modelPos.z() << ")\n";
        viewPos = context.view * modelPos;
        std::cout << "After View: (" << viewPos.x() << "," << viewPos.y()
                 << "," << viewPos.z() << "," << viewPos.w() << ")\n";
        clipPos = context.projection * viewPos;
        std::cout << "After Projection: clipY=" << clipPos.y() << ", w=" << clipPos.w()
                 << ", NDC_Y=" << clipPos.y()/clipPos.w() << "\n";

        testVert = Vector4f{-1.0f, -1.0f, 1.0f, 1.0f};  // 立方体左下面顶点
        modelPos = context.model * testVert;
        std::cout << "Test vertex (-1,-1,1) -> After Model: (" << modelPos.x() << "," << modelPos.y()
                 << "," << modelPos.z() << ")\n";
        viewPos = context.view * modelPos;
        std::cout << "After View: (" << viewPos.x() << "," << viewPos.y()
                 << "," << viewPos.z() << "," << viewPos.w() << ")\n";
        clipPos = context.projection * viewPos;
        std::cout << "After Projection: clipY=" << clipPos.y() << ", w=" << clipPos.w()
                 << ", NDC_Y=" << clipPos.y()/clipPos.w() << "\n";

        // 调试：统计非黑色像素
        bool debugPrinted = false;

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

            // 归一化颜色数据（从 0-255 转换到 0-1）
            static std::vector<Vector3f> normalizedColorBuf(WINDOW_WIDTH * WINDOW_HEIGHT);
            for (int i = 0; i < colorBuf.size(); ++i) {
                normalizedColorBuf[i] = Vector3f{
                    colorBuf[i].value.x() / 255.0f,
                    colorBuf[i].value.y() / 255.0f,
                    colorBuf[i].value.z() / 255.0f
                };
            }

            // 调试：统计非黑色像素
            if (!debugPrinted) {
                int nonBlackPixels = 0;
                int minY = WINDOW_HEIGHT, maxY = 0;
                for (int y = 0; y < WINDOW_HEIGHT; ++y) {
                    for (int x = 0; x < WINDOW_WIDTH; ++x) {
                        const auto& c = normalizedColorBuf[y * WINDOW_WIDTH + x];
                        if (c.x() > 0.01f || c.y() > 0.01f || c.z() > 0.01f) {
                            nonBlackPixels++;
                            if (y < minY) minY = y;
                            if (y > maxY) maxY = y;
                        }
                    }
                }
                std::cout << "Non-black pixels: " << nonBlackPixels
                         << ", Y range: [" << minY << ", " << maxY << "]\n";
                debugPrinted = true;

                // 记录所有像素数据到日志文件
                std::ofstream logFile("render_log.txt");
                if (logFile.is_open()) {
                    logFile << "Width: " << WINDOW_WIDTH << ", Height: " << WINDOW_HEIGHT << "\n";
                    logFile << "Non-black pixels: " << nonBlackPixels
                           << ", Y range: [" << minY << ", " << maxY << "]\n\n";

                    // 记录所有像素
                    for (int y = 0; y < WINDOW_HEIGHT; ++y) {
                        for (int x = 0; x < WINDOW_WIDTH; ++x) {
                            const auto& c = normalizedColorBuf[y * WINDOW_WIDTH + x];
                            logFile << x << "," << y << ":"
                                   << c.x() << "," << c.y() << "," << c.z() << "\n";
                        }
                    }
                    logFile.close();
                    std::cout << "All pixel data logged to render_log.txt\n";
                }
            }

            // glClear()：清空 OpenGL 的颜色缓冲
            // GL_COLOR_BUFFER_BIT 表示清空颜色缓冲
            glClear(GL_COLOR_BUFFER_BIT);

            // glDrawPixels()：将内存中的像素数据绘制到屏幕上
            // 参数：宽度、高度、格式、类型、数据指针
            // 这里把软件渲染的结果通过 OpenGL 显示出来
            glDrawPixels(WINDOW_WIDTH, WINDOW_HEIGHT, GL_RGB, GL_FLOAT, normalizedColorBuf.data());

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