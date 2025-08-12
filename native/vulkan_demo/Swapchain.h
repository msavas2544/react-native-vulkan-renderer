#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

class Swapchain {
public:
    Swapchain(VkInstance instance, GLFWwindow* window);
    ~Swapchain();
    bool create(VkPhysicalDevice physicalDevice, VkDevice device);
    void cleanup(VkDevice device);
private:
    VkSurfaceKHR surface;
    VkSwapchainKHR swapchain;
};
