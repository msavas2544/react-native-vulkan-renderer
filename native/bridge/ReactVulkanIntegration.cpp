#include "ReactVulkanIntegration.h"
#include <iostream>

ReactVulkanIntegration::ReactVulkanIntegration(VulkanRenderer& renderer, GLFWwindow* window) 
    : vulkanRenderer(renderer), window(window) {
    
    bridge = std::make_unique<ReactNativeBridge>();
    yogaEngine = std::make_unique<YogaLayoutEngine>();
    touchManager = std::make_unique<TouchEventManager>(window);
    
    // Touch event callback'ini ayarla
    touchManager->setTouchCallback([this](const TouchEvent& event) {
        handleTouchEvent(event);
    });
    
    createVulkanRenderObjects();
    std::cout << "React-Vulkan Integration initialized with touch support." << std::endl;
}

ReactVulkanIntegration::~ReactVulkanIntegration() {
    // Unique_ptr otomatik cleanup yapacak
    renderComponents.clear();
}

void ReactVulkanIntegration::renderReactComponent(const std::string& componentId, 
                                                float x, float y, float width, float height, glm::vec3 color) {
    std::cout << "Rendering React component '" << componentId 
              << "' at (" << x << "," << y << ") size " 
              << width << "x" << height << std::endl;
    
    // Bridge'e layout bilgisini aktar
    bridge->processLayoutUpdate(componentId, x, y, width, height);
    
    // Touch manager'a component bounds'unu kaydet
    touchManager->registerComponent(componentId, x, y, width, height);
    
    // Vulkan geometry oluştur
    createComponentGeometry(componentId, x, y, width, height, color);
}

void ReactVulkanIntegration::createComponentGeometry(const std::string& componentId, 
                                                   float x, float y, float width, float height, glm::vec3 color) {
    // Component için vertex buffer oluştur
    auto vertexBuffer = std::make_unique<VertexBuffer>(vulkanRenderer.getDevice(), vulkanRenderer.getPhysicalDevice());
    
    // Rectangle vertex'leri oluştur
    auto vertices = VertexBuffer::createRectangle(x, y, width, height, color);
    auto indices = VertexBuffer::createRectangleIndices();
    
    if (vertexBuffer->createBuffer(vertices) && vertexBuffer->createIndexBuffer(indices)) {
        // Render component listesine ekle
        ComponentRenderData renderData;
        renderData.id = componentId;
        renderData.vertexBuffer = std::move(vertexBuffer);
        renderData.color = color;
        renderData.x = x;
        renderData.y = y;
        renderData.width = width;
        renderData.height = height;
        
        renderComponents.push_back(std::move(renderData));
        std::cout << "Component geometry created for: " << componentId << std::endl;
    }
}

void ReactVulkanIntegration::updateVulkanGeometry() {
    std::cout << "Updating Vulkan geometry from Yoga layout..." << std::endl;
    bridge->transferToVulkan();
}

void ReactVulkanIntegration::handleLayoutUpdate(const std::string& componentId, 
                                              const std::string& styles) {
    std::cout << "Handling layout update for " << componentId << std::endl;
    
    // Yoga node oluştur ve style'ları uygula
    YGNodeRef node = yogaEngine->createNode();
    yogaEngine->applyReactStyles(node, styles);
    
    // Layout'u hesapla
    yogaEngine->calculateLayout(node, 800, 600); // Window size
    
    // Layout sonuçlarını al
    auto layout = yogaEngine->getLayout(node);
    
    // Vulkan renderer'a aktar
    renderReactComponent(componentId, layout.x, layout.y, layout.width, layout.height);
}

void ReactVulkanIntegration::handleTouchEvent(const TouchEvent& event) {
    std::cout << "Touch event: " << event.type << " at (" << event.x << "," << event.y << ")" << std::endl;
    
    // Hit test yap
    std::string hitComponent = touchManager->hitTest(event.x, event.y);
    if (!hitComponent.empty()) {
        std::cout << "Touch event on component: " << hitComponent << std::endl;
        
        // React Native'e event gönder (gerçek implementasyonda)
        // bridge->sendTouchEvent(hitComponent, event);
    }
}

void ReactVulkanIntegration::renderFrame(VkCommandBuffer commandBuffer) {
    // Tüm component'lerin vertex buffer'larını render et
    if (pipeline && pipeline->getPipeline() != VK_NULL_HANDLE) {
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline->getPipeline());
        
        for (const auto& component : renderComponents) {
            if (component.vertexBuffer) {
                VkBuffer vertexBuffers[] = {component.vertexBuffer->getVertexBuffer()};
                VkDeviceSize offsets[] = {0};
                vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);
                
                vkCmdBindIndexBuffer(commandBuffer, component.vertexBuffer->getIndexBuffer(), 0, VK_INDEX_TYPE_UINT16);
                vkCmdDrawIndexed(commandBuffer, component.vertexBuffer->getIndexCount(), 1, 0, 0, 0);
            }
        }
    }
}

void ReactVulkanIntegration::reloadComponent(const std::string& componentId, const std::string& newStyles) {
    std::cout << "Hot reloading component: " << componentId << std::endl;
    
    // Eski component'i temizle
    renderComponents.erase(
        std::remove_if(renderComponents.begin(), renderComponents.end(),
                      [&componentId](const ComponentRenderData& data) {
                          return data.id == componentId;
                      }),
        renderComponents.end());
    
    // Yeni style'larla yeniden oluştur
    handleLayoutUpdate(componentId, newStyles);
}

void ReactVulkanIntegration::createVulkanRenderObjects() {
    // Graphics pipeline oluştur
    pipeline = std::make_unique<GraphicsPipeline>(vulkanRenderer.getDevice());
    
    std::cout << "Vulkan render objects created for React components." << std::endl;
}
