#include "YogaLayoutEngine.h"
#include <iostream>

YogaLayoutEngine::YogaLayoutEngine() {
    config = YGConfigNew();
    std::cout << "Yoga Layout Engine initialized." << std::endl;
}

YogaLayoutEngine::~YogaLayoutEngine() {
    // Cleanup all nodes
    for (auto node : nodes) {
        YGNodeFree(node);
    }
    YGConfigFree(config);
}

YGNodeRef YogaLayoutEngine::createNode() {
    YGNodeRef node = YGNodeNewWithConfig(config);
    nodes.push_back(node); // Memory management için sakla
    return node;
}

void YogaLayoutEngine::calculateLayout(YGNodeRef rootNode, float width, float height) {
    YGNodeCalculateLayout(rootNode, width, height, YGDirectionLTR);
    std::cout << "Layout calculated for root node." << std::endl;
}

void YogaLayoutEngine::applyReactStyles(YGNodeRef node, const std::string& styles) {
    // React CSS style'larını Yoga properties'e dönüştür
    // Basit örnek implementasyon
    std::cout << "Applying styles to node: " << styles << std::endl;
    
    // Örnek: width: 100, height: 50
    if (styles.find("width") != std::string::npos) {
        YGNodeStyleSetWidth(node, 100);
    }
    if (styles.find("height") != std::string::npos) {
        YGNodeStyleSetHeight(node, 50);
    }
    if (styles.find("flex") != std::string::npos) {
        YGNodeStyleSetFlexDirection(node, YGFlexDirectionColumn);
    }
}

YogaLayoutEngine::LayoutResult YogaLayoutEngine::getLayout(YGNodeRef node) {
    LayoutResult result;
    result.x = YGNodeLayoutGetLeft(node);
    result.y = YGNodeLayoutGetTop(node);
    result.width = YGNodeLayoutGetWidth(node);
    result.height = YGNodeLayoutGetHeight(node);
    return result;
}
