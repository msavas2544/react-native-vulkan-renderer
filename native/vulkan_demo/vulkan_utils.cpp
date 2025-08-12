#include "vulkan_utils.h"
#include <iostream>

std::vector<const char*> getRequiredExtensions() {
    // Sadece temel örnek için boş dönüyor
    return {};
}

void printVulkanVersion() {
    uint32_t version = 0;
    vkEnumerateInstanceVersion(&version);
    std::cout << "Vulkan API Version: "
              << VK_VERSION_MAJOR(version) << "."
              << VK_VERSION_MINOR(version) << "."
              << VK_VERSION_PATCH(version) << std::endl;
}
