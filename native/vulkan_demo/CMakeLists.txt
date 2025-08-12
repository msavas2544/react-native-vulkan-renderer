cmake_minimum_required(VERSION 3.10)
project(VulkanDemo)

set(CMAKE_CXX_STANDARD 17)

find_package(Vulkan REQUIRED)

find_package(glfw3 REQUIRED)

add_executable(VulkanDemo 
    main.cpp 
    vulkan_utils.cpp 
    VulkanRenderer.cpp 
    Window.cpp
    Swapchain.cpp
    RenderPass.cpp
    Framebuffer.cpp
    CommandBuffer.cpp
)
target_link_libraries(VulkanDemo Vulkan::Vulkan glfw)
