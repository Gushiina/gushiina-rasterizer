#include <GLFW/glfw3.h>
#include <iostream>

#include "rasterizer/math/Matrix.hpp"
#include "rasterizer/math/Vector.hpp"
#include "rasterizer/math/Transform.hpp"
#include "rasterizer/core/Mesh.hpp"
#include "rasterizer/core/GLFW.hpp"

using namespace rasterizer;

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

struct Vertex {
    float x, y, z;
};

Vertex transformVertex(const Vector3f& v, const Matrix4f& mvp, int width, int height) {
    Vector4f v_h = v.homogeneous();
    Vector4f clip = mvp * v_h;

    float w = clip.w();
    if (w == 0) w = 1;

    float ndc_x = clip.x() / w;
    float ndc_y = clip.y() / w;
    float ndc_z = clip.z() / w;

    float screen_x = (ndc_x + 1.0f) * width / 2.0f;
    float screen_y = (1.0f - ndc_y) * height / 2.0f;

    return {screen_x, screen_y, ndc_z};
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    try {
        Window window(WINDOW_WIDTH, WINDOW_HEIGHT, "Wireframe Renderer");
        window.makeContextCurrent();

        Mesh mesh;
        mesh.load_obj("cube.obj");

        Matrix4f model = Transform::translation(0, 0, 0) * Transform::rotation_y(3.14159f / 4);
        Matrix4f view = Transform::lookAt({0, 0, 5}, {0, 0, 0}, {0, 1, 0});
        Matrix4f proj = Transform::perspective(3.14159f / 3, (float)WINDOW_WIDTH / WINDOW_HEIGHT, 0.1f, 100.0f);
        Matrix4f mvp = proj * view * model;

        std::cout << "Render loop started. Press ESC to exit.\n";

        while (!window.shouldClose()) {
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glOrtho(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT, -1, 1);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();

            glColor3f(1.0f, 1.0f, 1.0f);
            glBegin(GL_LINES);

            for (auto& face : mesh.faces) {
                if (face.size() < 3) continue;

                Vector3f v0 = mesh.verts[face[0].v];
                Vector3f v1 = mesh.verts[face[1].v];
                Vector3f v2 = mesh.verts[face[2].v];

                Vertex s0 = transformVertex(v0, mvp, WINDOW_WIDTH, WINDOW_HEIGHT);
                Vertex s1 = transformVertex(v1, mvp, WINDOW_WIDTH, WINDOW_HEIGHT);
                Vertex s2 = transformVertex(v2, mvp, WINDOW_WIDTH, WINDOW_HEIGHT);

                glVertex2f(s0.x, s0.y);
                glVertex2f(s1.x, s1.y);

                glVertex2f(s1.x, s1.y);
                glVertex2f(s2.x, s2.y);

                glVertex2f(s2.x, s2.y);
                glVertex2f(s0.x, s0.y);
            }

            glEnd();

            window.swapBuffers();
            window.pollEvents();

            if (window.getKey(GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window.get(), GL_TRUE);
            }
        }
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
