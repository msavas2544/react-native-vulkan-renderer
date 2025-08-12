#pragma once
#include <yoga/Yoga.h>
#include <memory>
#include <vector>

// Yoga Layout Engine Wrapper
class YogaLayoutEngine {
public:
    YogaLayoutEngine();
    ~YogaLayoutEngine();
    
    // Yoga node oluştur
    YGNodeRef createNode();
    
    // Layout hesapla
    void calculateLayout(YGNodeRef rootNode, float width, float height);
    
    // React Style'ı Yoga'ya dönüştür
    void applyReactStyles(YGNodeRef node, const std::string& styles);
    
    // Layout sonuçlarını al
    struct LayoutResult {
        float x, y, width, height;
    };
    
    LayoutResult getLayout(YGNodeRef node);
    
private:
    YGConfigRef config;
    std::vector<YGNodeRef> nodes; // Memory management için
};
