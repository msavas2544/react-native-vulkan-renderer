#pragma once
#include "../vulkan_demo/VulkanRenderer.h"
#include "../vulkan_demo/VertexBuffer.h"
#include "../vulkan_demo/GraphicsPipeline.h"
#include "ReactNativeBridge.h"
#include "YogaLayoutEngine.h"
#include "TouchEventManager.h"
#include <memory>
#include <vector>

// React Native - Vulkan Integration Manager
class ReactVulkanIntegration {
public:
    ReactVulkanIntegration(VulkanRenderer& renderer, GLFWwindow* window);
    ~ReactVulkanIntegration();
    
    // React component'i Vulkan'da render et
    void renderReactComponent(const std::string& componentId, 
                            float x, float y, float width, float height,
                            glm::vec3 color = glm::vec3(1.0f, 0.5f, 0.2f));
    
    // Yoga layout'u Vulkan geometrisine dönüştür
    void updateVulkanGeometry();
    
    // React Native bridge'den gelen güncellemeleri işle
    void handleLayoutUpdate(const std::string& componentId, 
                          const std::string& styles);
    
    // Touch event'leri handle et
    void handleTouchEvent(const TouchEvent& event);
    
    // Render frame
    void renderFrame(VkCommandBuffer commandBuffer);
    
    // Hot reload support
    void reloadComponent(const std::string& componentId, const std::string& newStyles);
    
private:
    VulkanRenderer& vulkanRenderer;
    GLFWwindow* window;
    std::unique_ptr<ReactNativeBridge> bridge;
    std::unique_ptr<YogaLayoutEngine> yogaEngine;
    std::unique_ptr<TouchEventManager> touchManager;
    
    // Vulkan render objeler
    std::vector<std::unique_ptr<VertexBuffer>> componentBuffers;
    std::unique_ptr<GraphicsPipeline> pipeline;
    
    struct ComponentRenderData {
        std::string id;
        std::unique_ptr<VertexBuffer> vertexBuffer;
        glm::vec3 color;
        float x, y, width, height;
    };
    std::vector<ComponentRenderData> renderComponents;
    
    // Vulkan render objelerini oluştur
    void createVulkanRenderObjects();
    void createComponentGeometry(const std::string& componentId, 
                               float x, float y, float width, float height, glm::vec3 color);
};
