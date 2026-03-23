#pragma once

#include <GLFW/glfw3.h>
#include <stdexcept>
#include <string>

namespace rasterizer {

class GLFWException : public std::runtime_error {
public:
    explicit GLFWException(const std::string& msg) : std::runtime_error(msg) {}
};

class Window {
public:
    struct Config {
        int width = 800;
        int height = 600;
        const char* title = "Rasterizer";
        GLFWmonitor* monitor = nullptr;
        GLFWwindow* share = nullptr;
    };

    Window(int width, int height, const char* title) {
        window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
        if (!window_) {
            throw GLFWException("Failed to create window");
        }
    }

    explicit Window(const Config& config) : Window(config.width, config.height, config.title) {}

    ~Window() {
        if (window_) {
            glfwDestroyWindow(window_);
        }
    }

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    Window(Window&& other) noexcept : window_(other.window_) {
        other.window_ = nullptr;
    }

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

    GLFWwindow* get() const { return window_; }
    GLFWwindow* operator->() const { return window_; }

    bool shouldClose() const { return glfwWindowShouldClose(window_); }
    void swapBuffers() { glfwSwapBuffers(window_); }
    void pollEvents() { glfwPollEvents(); }
    void makeContextCurrent() { glfwMakeContextCurrent(window_); }

    int getKey(int key) const { return glfwGetKey(window_, key); }

private:
    GLFWwindow* window_ = nullptr;
};

}  // namespace rasterizer
