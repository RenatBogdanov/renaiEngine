#include <iostream>

// Макрос сообщает GLFW, что мы будем работать именно с Vulkan. 
// Он должен быть объявлен СТРОГО перед подключением glfw3.h.
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

int main() {
    std::cout << "=== Start renaiEngine Test ===" << std::endl;

    // 1. Тест библиотеки GLFW
    if (!glfwInit()) {
        std::cerr << "CRITICAL: GLFW initialization failed!" << std::endl;
        return -1;
    }
    std::cout << "[SUCCESS] GLFW initialized." << std::endl;

    // 2. Тест доступности Vulkan на твоей видеокарте
    if (!glfwVulkanSupported()) {
        std::cerr << "CRITICAL: Vulkan Loader or Driver is NOT supported on this GPU!" << std::endl;
        glfwTerminate();
        return -1;
    }
    std::cout << "[SUCCESS] Vulkan driver detected by GLFW." << std::endl;

    // 3. Тест библиотеки GLM (проверяем, что математические векторы компилируются)
    glm::vec3 testVector(1.0f, 2.0f, 3.0f);
    glm::vec3 normalizedVector = glm::normalize(testVector);
    std::cout << "[SUCCESS] GLM math test passed. Vector length: " << glm::length(normalizedVector) << std::endl;

    // 4. Проверяем доступную версию Vulkan API в системе
    uint32_t apiVersion;
    if (vkEnumerateInstanceVersion(&apiVersion) == VK_SUCCESS) {
        std::cout << "[INFO] System Vulkan API Version: "
            << VK_API_VERSION_MAJOR(apiVersion) << "."
            << VK_API_VERSION_MINOR(apiVersion) << "."
            << VK_API_VERSION_PATCH(apiVersion) << std::endl;
    }

    // 5. Создаем чистое окно (указываем GLFW не создавать контекст OpenGL)
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE); // Пока запретим менять размер

    GLFWwindow* window = glfwCreateWindow(800, 600, "renaiEngine - Vulkan Test", nullptr, nullptr);
    if (!window) {
        std::cerr << "CRITICAL: Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return -1;
    }
    std::cout << "[SUCCESS] Blank window created. Starting window loop..." << std::endl;

    // Простой игровой цикл, пока окно не закроют
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents(); // Опрашиваем события (мышь, клавиатура, крестик закрытия)
    }

    // Очистка ресурсов перед выходом
    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "=== renaiEngine Test Finished ===" << std::endl;
    return 0;
}
