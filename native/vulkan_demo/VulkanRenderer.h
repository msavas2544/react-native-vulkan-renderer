#pragma once
#include <vulkan/vulkan.h>
#include <vector>


class VulkanRenderer {
public:
    VulkanRenderer();
    ~VulkanRenderer();
    bool init();
    void cleanup();
    VkInstance getInstance() const { return instance; }
    VkDevice getDevice() const { return device; }
    VkPhysicalDevice getPhysicalDevice() const { return physicalDevice; }
private:
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
};
