#pragma once
#include <string>
#include <vector>
#include <memory>

// React Native Bridge Interface
class ReactNativeBridge {
public:
    ReactNativeBridge();
    ~ReactNativeBridge();
    
    // React'tan gelen layout bilgilerini işle
    void processLayoutUpdate(const std::string& componentId, 
                           float x, float y, float width, float height);
    
    // Yoga layout hesaplamalarını Vulkan'a aktar
    void transferToVulkan();
    
    // React bileşen ağacını güncelle
    void updateComponentTree(const std::string& jsonTree);
    
private:
    struct LayoutNode {
        std::string id;
        float x, y, width, height;
        std::vector<std::shared_ptr<LayoutNode>> children;
    };
    
    std::vector<std::shared_ptr<LayoutNode>> layoutNodes;
};
