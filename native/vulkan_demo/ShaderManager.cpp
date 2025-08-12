#include "ShaderManager.h"
#include <iostream>
#include <fstream>

ShaderManager::ShaderManager(VkDevice device) 
    : device(device), vertexShaderModule(VK_NULL_HANDLE), fragmentShaderModule(VK_NULL_HANDLE) {
}

ShaderManager::~ShaderManager() {
    cleanup();
}

bool ShaderManager::createShaderModule(const std::vector<char>& code, VkShaderModule& shaderModule) {
    VkShaderModuleCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    createInfo.codeSize = code.size();
    createInfo.pCode = reinterpret_cast<const uint32_t*>(code.data());

    if (vkCreateShaderModule(device, &createInfo, nullptr, &shaderModule) != VK_SUCCESS) {
        std::cerr << "Failed to create shader module!" << std::endl;
        return false;
    }

    return true;
}

// Basit vertex shader (SPIR-V bytecode olarak embed edilmiş)
std::vector<char> ShaderManager::getVertexShaderCode() {
    // Bu gerçek SPIR-V bytecode olmalı, şimdilik placeholder
    // Gerçekte: glslangValidator ile .vert -> .spv dönüşümü yapılacak
    return {
        // Basit vertex shader SPIR-V bytecode buraya gelecek
        // Şimdilik boş vector (gerçek implementasyonda doldurulacak)
    };
}

// Basit fragment shader (SPIR-V bytecode olarak embed edilmiş)  
std::vector<char> ShaderManager::getFragmentShaderCode() {
    // Bu gerçek SPIR-V bytecode olmalı, şimdilik placeholder
    return {
        // Basit fragment shader SPIR-V bytecode buraya gelecek
        // Şimdilik boş vector (gerçek implementasyonda doldurulacak)
    };
}

std::vector<char> ShaderManager::readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }

    size_t fileSize = (size_t) file.tellg();
    std::vector<char> buffer(fileSize);

    file.seekg(0);
    file.read(buffer.data(), fileSize);
    file.close();

    return buffer;
}

void ShaderManager::cleanup() {
    if (fragmentShaderModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(device, fragmentShaderModule, nullptr);
        fragmentShaderModule = VK_NULL_HANDLE;
    }
    if (vertexShaderModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(device, vertexShaderModule, nullptr);
        vertexShaderModule = VK_NULL_HANDLE;
    }
}
