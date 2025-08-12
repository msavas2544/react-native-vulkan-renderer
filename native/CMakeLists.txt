cmake_minimum_required(VERSION 3.10)
project(VulkanReactDemo)

set(CMAKE_CXX_STANDARD 17)

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(PkgConfig REQUIRED)

# GLM (math library)
find_package(glm REQUIRED)

# Yoga layout engine
pkg_check_modules(YOGA yoga)

# JSON library (jsoncpp)
find_package(jsoncpp REQUIRED)

add_executable(VulkanReactDemo 
    vulkan_demo/main.cpp 
    vulkan_demo/vulkan_utils.cpp 
    vulkan_demo/VulkanRenderer.cpp 
    vulkan_demo/Window.cpp
    vulkan_demo/Swapchain.cpp
    vulkan_demo/RenderPass.cpp
    vulkan_demo/Framebuffer.cpp
    vulkan_demo/CommandBuffer.cpp
    vulkan_demo/VertexBuffer.cpp
    vulkan_demo/ShaderManager.cpp
    vulkan_demo/GraphicsPipeline.cpp
    bridge/ReactNativeBridge.cpp
    bridge/YogaLayoutEngine.cpp
    bridge/ReactVulkanIntegration.cpp
    bridge/TouchEventManager.cpp
)

target_link_libraries(VulkanReactDemo 
    Vulkan::Vulkan 
    glfw 
    ${YOGA_LIBRARIES}
    jsoncpp_lib
)

target_include_directories(VulkanReactDemo PRIVATE 
    ${YOGA_INCLUDE_DIRS}
    ${GLM_INCLUDE_DIRS}
)
