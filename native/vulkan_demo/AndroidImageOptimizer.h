#pragma once
#include <vulkan/vulkan.h>
#include <string>
#include <unordered_map>

// Android Image Loading Optimization
class AndroidImageOptimizer {
public:
    AndroidImageOptimizer(VkDevice device, VkPhysicalDevice physicalDevice);
    ~AndroidImageOptimizer();
    
    // Fast image loading (Android specific optimizations)
    VkImage loadImageFast(const std::string& imagePath);
    
    // Image caching system
    void preloadImages(const std::vector<std::string>& imagePaths);
    
    // Memory pool for frequent allocations
    void createImageMemoryPool(size_t poolSize);
    
    // Async loading (background thread)
    void loadImageAsync(const std::string& imagePath, 
                       std::function<void(VkImage)> callback);
    
private:
    VkDevice device;
    VkPhysicalDevice physicalDevice;
    std::unordered_map<std::string, VkImage> imageCache;
    VkDeviceMemory imageMemoryPool;
    
    // Android specific optimizations
    VkImage createOptimizedTexture(unsigned char* imageData, 
                                  int width, int height, int channels);
};
