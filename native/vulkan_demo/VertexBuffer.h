#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec2 pos;      // Position
    glm::vec3 color;    // Color
    glm::vec2 texCoord; // Texture coordinates
};

class VertexBuffer {
public:
    VertexBuffer(VkDevice device, VkPhysicalDevice physicalDevice);
    ~VertexBuffer();
    
    bool createBuffer(const std::vector<Vertex>& vertices);
    bool createIndexBuffer(const std::vector<uint16_t>& indices);
    void cleanup();
    
    VkBuffer getVertexBuffer() const { return vertexBuffer; }
    VkBuffer getIndexBuffer() const { return indexBuffer; }
    uint32_t getIndexCount() const { return indexCount; }
    
    // React component için rectangle vertex'leri oluştur
    static std::vector<Vertex> createRectangle(float x, float y, float width, float height, 
                                              glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f));
    static std::vector<uint16_t> createRectangleIndices();
    
private:
    VkDevice device;
    VkPhysicalDevice physicalDevice;
    
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexBufferMemory;
    VkBuffer indexBuffer;
    VkDeviceMemory indexBufferMemory;
    uint32_t indexCount;
    
    uint32_t findMemoryType(uint32_t typeFilter, VkMemoryPropertyFlags properties);
    bool createBuffer(VkDeviceSize size, VkBufferUsageFlags usage, 
                     VkMemoryPropertyFlags properties, VkBuffer& buffer, VkDeviceMemory& bufferMemory);
};
