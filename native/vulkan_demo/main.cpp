#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <iostream>

#include "vulkan_utils.h"

#include "VulkanRenderer.h"

#include "Window.h"

#include "RenderPass.h"
#include "Framebuffer.h"
#include "CommandBuffer.h"
#include "../bridge/ReactVulkanIntegration.h"

int main() {
    std::cout << "Vulkan demo starting..." << std::endl;
    printVulkanVersion();

    VulkanRenderer renderer;
    if (!renderer.init()) {
        return -1;
    }

    Window window(800, 600, "Vulkan Window");
    
    // Render pass oluştur
    RenderPass renderPass(renderer.getDevice());
    if (!renderPass.create(VK_FORMAT_B8G8R8A8_SRGB)) {
        std::cerr << "Failed to create render pass!" << std::endl;
        return -1;
    }
    std::cout << "Render pass created successfully." << std::endl;

    // React-Vulkan entegrasyonu
    ReactVulkanIntegration reactVulkan(renderer, window.getGLFWwindow());
    
    // Örnek React component'leri (farklı renklerle)
    reactVulkan.handleLayoutUpdate("button1", "width:100,height:50,flex:column");
    reactVulkan.handleLayoutUpdate("text1", "width:200,height:30");
    reactVulkan.handleLayoutUpdate("view1", "width:150,height:80");
    
    reactVulkan.updateVulkanGeometry();
    
    std::cout << "React components initialized. Touch/click to interact!" << std::endl;

    // Ana render döngüsü
    while (!window.shouldClose()) {
        glfwPollEvents();
        // Burada gerçek render komutları eklenebilir
    }
    
    renderPass.cleanup();
    renderer.cleanup();
    return 0;
}
