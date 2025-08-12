#include "CommandBuffer.h"
#include <iostream>

CommandBuffer::CommandBuffer(VkDevice device, VkCommandPool commandPool)
    : device(device), commandPool(commandPool), commandBuffer(VK_NULL_HANDLE) {}

CommandBuffer::~CommandBuffer() {
    // Command buffer explicit cleanup if needed
}

bool CommandBuffer::allocate() {
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = commandPool;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = 1;

    if (vkAllocateCommandBuffers(device, &allocInfo, &commandBuffer) != VK_SUCCESS) {
        std::cerr << "Failed to allocate command buffer!" << std::endl;
        return false;
    }
    return true;
}

VkCommandBuffer CommandBuffer::get() const {
    return commandBuffer;
}
