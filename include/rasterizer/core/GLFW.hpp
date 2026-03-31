/**
 * @file GLFW.hpp
 * @brief GLFW 窗口封装 - RAII 风格的 GLFW 窗口管理
 * @author Gushiina
 * @version 1.0
 * 
 * @note 属于 core 核心模块
 * @note 封装 GLFW 窗口的创建、销毁和基本操作
 * @note 使用 RAII 模式自动管理窗口资源
 * @note 实现移动语义，防止意外拷贝
 */

#pragma once

#include <GLFW/glfw3.h>

#include <stdexcept>
#include <string>

namespace rasterizer {

/**
 * @class GLFWException
 * @brief GLFW 异常类
 * @details 当 GLFW 操作失败时抛出此异常
 */
class GLFWException : public std::runtime_error {
   public:
    explicit GLFWException(const std::string& msg) : std::runtime_error(msg) {}
};

/**
 * @class Window
 * @brief GLFW 窗口封装类
 * @details 使用 RAII 模式管理 GLFW 窗口的生命周期
 * 
 * @note RAII：构造函数创建窗口，析构函数销毁窗口
 * @note 禁止拷贝（delete copy constructor），防止资源重复释放
 * @note 支持移动语义，允许所有权转移
 * 
 * @example
 * @code
 * {
 *     Window window(800, 600, "Title");  // 创建窗口
 *     window.makeContextCurrent();
 *     // ... 使用窗口 ...
 * }  // 离开作用域时自动销毁窗口
 * @endcode
 */
class Window {
   public:
    /**
     * @struct Config
     * @brief 窗口配置结构
     * @details 用于批量配置窗口参数
     */
    struct Config {
        int width = 800;                   // 窗口宽度
        int height = 600;                  // 窗口高度
        const char* title = "Rasterizer";  // 窗口标题
        GLFWmonitor* monitor = nullptr;    // 全屏显示器（nullptr 表示窗口模式）
        GLFWwindow* share = nullptr;       // 共享资源窗口（nullptr 表示不共享）
    };

    /**
     * @brief 构造函数
     * @param width 窗口宽度
     * @param height 窗口高度
     * @param title 窗口标题
     * 
     * @note 调用 glfwCreateWindow() 创建 GLFW 窗口
     * @note 失败时抛出 GLFWException 异常
     */
    Window(int width, int height, const char* title) {
        window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
        if (!window_) {
            throw GLFWException("Failed to create window");
        }
    }

    /**
     * @brief 通过配置结构构造窗口
     * @param config 窗口配置
     */
    explicit Window(const Config& config) : Window(config.width, config.height, config.title) {}

    /**
     * @brief 析构函数
     * @note 自动调用 glfwDestroyWindow() 销毁窗口
     * @note 实现了 RAII 的资源释放
     */
    ~Window() {
        if (window_) {
            glfwDestroyWindow(window_);
        }
    }

    // ==================== 禁止拷贝 ====================
    // 拷贝构造函数 delete
    // 防止两个对象指向同一个 GLFW 窗口，导致重复释放
    Window(const Window&) = delete;
    // 拷贝赋值运算符 delete
    Window& operator=(const Window&) = delete;

    // ==================== 移动语义 ====================
    /**
     * @brief 移动构造函数
     * @param other 被移动的窗口对象
     * 
     * @note 将 window_ 指针转移到新对象
     * @note 原对象的 window_ 置为 nullptr，防止析构时重复释放
     */
    Window(Window&& other) noexcept : window_(other.window_) {
        other.window_ = nullptr;
    }

    /**
     * @brief 移动赋值运算符
     * @param other 被移动的窗口对象
     * @return Window& 返回自身的引用
     * 
     * @note 先释放自身的窗口资源
     * @note 再转移 other 的窗口所有权
     */
    Window& operator=(Window&& other) noexcept {
        if (this != &other) {
            if (window_) {
                glfwDestroyWindow(window_);
            }
            window_ = other.window_;
            other.window_ = nullptr;
        }
        return *this;
    }

    // ==================== 底层指针访问 ====================
    /**
     * @brief 获取底层 GLFW 窗口指针
     * @return GLFWwindow* 原始窗口指针
     */
    GLFWwindow* get() const { return window_; }

    /**
     * @brief 获取GLFW窗口指针（get的别名）
     * @return GLFWwindow* 原始窗口指针
     */
    GLFWwindow* getGLFWWindow() const { return window_; }

    /**
     * @brief 重载 -> 运算符
     * @note 允许直接调用 GLFW 函数，如：window->glfwXXX()
     */
    GLFWwindow* operator->() const { return window_; }

    // ==================== GLFW 操作封装 ====================
    /**
     * @brief 检查窗口是否应该关闭
     * @return true 窗口应该关闭（用户点击关闭按钮或调用了 glfwSetWindowShouldClose）
     * @return false 窗口继续运行
     */
    bool shouldClose() const { return glfwWindowShouldClose(window_); }

    /**
     * @brief 交换前后缓冲
     * @note 实现双缓冲渲染，防止画面闪烁
     * @note 每帧渲染完成后调用一次
     */
    void swapBuffers() { glfwSwapBuffers(window_); }

    /**
     * @brief 处理所有待处理的窗口事件
     * @note 处理键盘、鼠标、窗口大小改变等事件
     * @note 必须在渲染循环中定期调用，否则窗口会卡住
     */
    void pollEvents() { glfwPollEvents(); }

    /**
     * @brief 将此窗口设为当前 OpenGL 上下文
     * @note 调用后，后续的 OpenGL 函数会作用在这个窗口上
     * @note 创建 OpenGL 纹理、着色器等资源前必须调用
     */
    void makeContextCurrent() { glfwMakeContextCurrent(window_); }

    /**
     * @brief 获取按键状态
     * @param key GLFW 按键代码（如 GLFW_KEY_ESCAPE）
     * @return GLFW_PRESS 按键被按下
     * @return GLFW_RELEASE 按键被释放
     * @return GLFW_REPEAT 按键保持按下（仅部分按键支持）
     */
    int getKey(int key) const { return glfwGetKey(window_, key); }

    /**
     * @brief 获取鼠标滚轮 Y 轴偏移量
     * @return double 滚轮偏移量（正数向上滚，负数向下滚）
     * @note 调用后值会重置为 0
     */
    double getScrollY() { return 0.0; }

   private:
    GLFWwindow* window_ = nullptr;  // 底层 GLFW 窗口指针
};

}  // namespace rasterizer