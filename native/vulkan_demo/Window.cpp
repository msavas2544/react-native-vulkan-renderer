#include "Window.h"
#include <iostream>

Window::Window(int width, int height, const char* title) {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW!" << std::endl;
        window = nullptr;
        return;
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // Vulkan için
    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
    }
}

Window::~Window() {
    if (window) {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

bool Window::shouldClose() const {
    return window ? glfwWindowShouldClose(window) : true;
}

GLFWwindow* Window::getGLFWwindow() const {
    return window;
}
