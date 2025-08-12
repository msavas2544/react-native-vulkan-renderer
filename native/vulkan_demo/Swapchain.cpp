#include "Swapchain.h"
#include <iostream>

Swapchain::Swapchain(VkInstance instance, GLFWwindow* window) : surface(VK_NULL_HANDLE), swapchain(VK_NULL_HANDLE) {
    if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS) {
        std::cerr << "Failed to create window surface!" << std::endl;
    }
}

Swapchain::~Swapchain() {
    // cleanup is called explicitly
}

bool Swapchain::create(VkPhysicalDevice physicalDevice, VkDevice device) {
    // Swapchain oluşturma kodu burada olacak (örnek için boş)
    return true;
}

void Swapchain::cleanup(VkDevice device) {
    if (swapchain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(device, swapchain, nullptr);
        swapchain = VK_NULL_HANDLE;
    }
    // Surface instance ile yok edilmeli, device ile değil
}
