#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <string>

class ShaderManager {
public:
    ShaderManager(VkDevice device);
    ~ShaderManager();
    
    bool loadShader(const std::string& filename, VkShaderStageFlagBits stage);
    bool createShaderModule(const std::vector<char>& code, VkShaderModule& shaderModule);
    
    VkShaderModule getVertexShader() const { return vertexShaderModule; }
    VkShaderModule getFragmentShader() const { return fragmentShaderModule; }
    
    void cleanup();
    
    // Basit shader kodları (embedded)
    static std::vector<char> getVertexShaderCode();
    static std::vector<char> getFragmentShaderCode();
    
private:
    VkDevice device;
    VkShaderModule vertexShaderModule;
    VkShaderModule fragmentShaderModule;
    
    std::vector<char> readFile(const std::string& filename);
};
