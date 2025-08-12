#pragma once
#include <vulkan/vulkan.h>
#include <vector>

class Framebuffer {
public:
    Framebuffer(VkDevice device);
    ~Framebuffer();
    bool create(VkRenderPass renderPass, VkImageView imageView, uint32_t width, uint32_t height);
    void cleanup();
    VkFramebuffer get() const;
private:
    VkDevice device;
    VkFramebuffer framebuffer;
};
