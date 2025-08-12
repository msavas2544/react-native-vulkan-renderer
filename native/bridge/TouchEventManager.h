#pragma once
#include <GLFW/glfw3.h>
#include <functional>
#include <map>
#include <string>

struct TouchEvent {
    enum Type { TOUCH_DOWN, TOUCH_UP, TOUCH_MOVE };
    Type type;
    float x, y;
    int pointerId;
};

class TouchEventManager {
public:
    TouchEventManager(GLFWwindow* window);
    ~TouchEventManager();
    
    // Callback fonksiyonları
    using TouchCallback = std::function<void(const TouchEvent&)>;
    void setTouchCallback(TouchCallback callback);
    
    // Component-specific touch handling
    void registerComponent(const std::string& componentId, float x, float y, float width, float height);
    void unregisterComponent(const std::string& componentId);
    
    // Hit testing
    std::string hitTest(float x, float y);
    
    // GLFW callback'leri
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    
private:
    GLFWwindow* window;
    TouchCallback touchCallback;
    
    struct ComponentBounds {
        float x, y, width, height;
    };
    std::map<std::string, ComponentBounds> components;
    
    bool isPressed;
    float lastX, lastY;
    
    void handleMouseEvent(int button, int action, double xpos, double ypos);
    void handleMouseMove(double xpos, double ypos);
};
