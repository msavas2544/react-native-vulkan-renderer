#include "Framebuffer.h"
#include <iostream>

Framebuffer::Framebuffer(VkDevice device) : device(device), framebuffer(VK_NULL_HANDLE) {}

Framebuffer::~Framebuffer() {
    cleanup();
}

bool Framebuffer::create(VkRenderPass renderPass, VkImageView imageView, uint32_t width, uint32_t height) {
    VkFramebufferCreateInfo framebufferInfo{};
    framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebufferInfo.renderPass = renderPass;
    framebufferInfo.attachmentCount = 1;
    framebufferInfo.pAttachments = &imageView;
    framebufferInfo.width = width;
    framebufferInfo.height = height;
    framebufferInfo.layers = 1;

    if (vkCreateFramebuffer(device, &framebufferInfo, nullptr, &framebuffer) != VK_SUCCESS) {
        std::cerr << "Failed to create framebuffer!" << std::endl;
        return false;
    }
    return true;
}

void Framebuffer::cleanup() {
    if (framebuffer != VK_NULL_HANDLE) {
        vkDestroyFramebuffer(device, framebuffer, nullptr);
        framebuffer = VK_NULL_HANDLE;
    }
}

VkFramebuffer Framebuffer::get() const {
    return framebuffer;
}
