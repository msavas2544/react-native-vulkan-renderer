#pragma once
#include <vulkan/vulkan.h>

class CommandBuffer {
public:
    CommandBuffer(VkDevice device, VkCommandPool commandPool);
    ~CommandBuffer();
    bool allocate();
    VkCommandBuffer get() const;
private:
    VkDevice device;
    VkCommandPool commandPool;
    VkCommandBuffer commandBuffer;
};
