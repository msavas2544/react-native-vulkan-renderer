#include "TouchEventManager.h"
#include <iostream>

TouchEventManager::TouchEventManager(GLFWwindow* window) 
    : window(window), isPressed(false), lastX(0), lastY(0) {
    
    // GLFW callback'lerini ayarla
    glfwSetWindowUserPointer(window, this);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    
    std::cout << "Touch Event Manager initialized." << std::endl;
}

TouchEventManager::~TouchEventManager() {
    components.clear();
}

void TouchEventManager::setTouchCallback(TouchCallback callback) {
    touchCallback = callback;
}

void TouchEventManager::registerComponent(const std::string& componentId, 
                                        float x, float y, float width, float height) {
    components[componentId] = {x, y, width, height};
    std::cout << "Component registered: " << componentId 
              << " bounds(" << x << "," << y << "," << width << "," << height << ")" << std::endl;
}

void TouchEventManager::unregisterComponent(const std::string& componentId) {
    components.erase(componentId);
}

std::string TouchEventManager::hitTest(float x, float y) {
    for (const auto& [componentId, bounds] : components) {
        if (x >= bounds.x && x <= bounds.x + bounds.width &&
            y >= bounds.y && y <= bounds.y + bounds.height) {
            return componentId;
        }
    }
    return "";
}

void TouchEventManager::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    TouchEventManager* manager = static_cast<TouchEventManager*>(glfwGetWindowUserPointer(window));
    if (manager) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        manager->handleMouseEvent(button, action, xpos, ypos);
    }
}

void TouchEventManager::cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    TouchEventManager* manager = static_cast<TouchEventManager*>(glfwGetWindowUserPointer(window));
    if (manager) {
        manager->handleMouseMove(xpos, ypos);
    }
}

void TouchEventManager::handleMouseEvent(int button, int action, double xpos, double ypos) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        TouchEvent event;
        event.x = static_cast<float>(xpos);
        event.y = static_cast<float>(ypos);
        event.pointerId = 0;
        
        if (action == GLFW_PRESS) {
            event.type = TouchEvent::TOUCH_DOWN;
            isPressed = true;
            lastX = event.x;
            lastY = event.y;
            
            // Hit test yaparak hangi component'e tıklandığını bul
            std::string hitComponent = hitTest(event.x, event.y);
            if (!hitComponent.empty()) {
                std::cout << "Touch DOWN on component: " << hitComponent << std::endl;
            }
            
        } else if (action == GLFW_RELEASE) {
            event.type = TouchEvent::TOUCH_UP;
            isPressed = false;
            
            std::string hitComponent = hitTest(event.x, event.y);
            if (!hitComponent.empty()) {
                std::cout << "Touch UP on component: " << hitComponent << std::endl;
            }
        }
        
        if (touchCallback) {
            touchCallback(event);
        }
    }
}

void TouchEventManager::handleMouseMove(double xpos, double ypos) {
    if (isPressed) {
        TouchEvent event;
        event.type = TouchEvent::TOUCH_MOVE;
        event.x = static_cast<float>(xpos);
        event.y = static_cast<float>(ypos);
        event.pointerId = 0;
        
        lastX = event.x;
        lastY = event.y;
        
        if (touchCallback) {
            touchCallback(event);
        }
    }
}
