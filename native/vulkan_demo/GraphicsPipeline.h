#pragma once
#include <vulkan/vulkan.h>
#include "VertexBuffer.h"
#include "ShaderManager.h"

class GraphicsPipeline {
public:
    GraphicsPipeline(VkDevice device);
    ~GraphicsPipeline();
    
    bool create(VkRenderPass renderPass, VkExtent2D swapChainExtent);
    void cleanup();
    
    VkPipeline getPipeline() const { return graphicsPipeline; }
    VkPipelineLayout getPipelineLayout() const { return pipelineLayout; }
    
private:
    VkDevice device;
    VkPipeline graphicsPipeline;
    VkPipelineLayout pipelineLayout;
    
    VkVertexInputBindingDescription getBindingDescription();
    std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();
};
