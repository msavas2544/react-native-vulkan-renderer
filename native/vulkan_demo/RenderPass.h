#pragma once
#include <vulkan/vulkan.h>

class RenderPass {
public:
    RenderPass(VkDevice device);
    ~RenderPass();
    bool create(VkFormat imageFormat);
    void cleanup();
    VkRenderPass get() const;
private:
    VkDevice device;
    VkRenderPass renderPass;
};
