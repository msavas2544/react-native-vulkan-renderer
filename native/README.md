# React Native + Vulkan Integration

Bu proje, React Native bileşenlerinin Yoga layout engine ile hesaplanıp Vulkan ile yüksek performanslı şekilde render edilmesini sağlar.

## Bileşenler

### Native Bridge
- `ReactNativeBridge`: React Native ile iletişim
- `YogaLayoutEngine`: Yoga layout hesaplamaları
- `ReactVulkanIntegration`: React ve Vulkan entegrasyonu

### Vulkan Render Engine
- `VulkanRenderer`: Vulkan instance ve device yönetimi
- `RenderPass`: Render pass tanımları
- `Window`: GLFW pencere yönetimi

## Gereksinimler

1. Vulkan SDK
2. GLFW3
3. Yoga Layout Engine
4. jsoncpp

## Kurulum

```powershell
# Yoga kurulumu (vcpkg ile)
vcpkg install yoga

# jsoncpp kurulumu
vcpkg install jsoncpp

# Derleme
mkdir build
cd build
cmake ..
cmake --build .
```

## Kullanım

React component'leri otomatik olarak Yoga ile layout hesaplanır ve Vulkan ile render edilir. Yüksek performanslı mobil uygulamalar için optimize edilmiştir.
