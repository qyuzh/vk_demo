#include "vulkan_renderer.h"

const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

VulkanRenderer renderer = {0};

void framebufferResizeCallback(GLFWwindow *window, int width, int height) {
  renderer.framebufferResized = true;
}

int main() {
  // Initialize GLFW
  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

  GLFWwindow *window =
      glfwCreateWindow(WIDTH, HEIGHT, "Vulkan Red Circle", NULL, NULL);
  glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);

  if (initVulkan(&renderer, window) != 0) {
    fprintf(stderr, "Failed to initialize Vulkan!\n");
    return -1;
  }

  // Main loop
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    // Update circle radius animation
    updateCircleRadius(&renderer);

    drawFrame(&renderer);
  }

  // Wait for device to finish operations before cleanup
  vkDeviceWaitIdle(renderer.device);

  // Cleanup
  cleanupVulkan(&renderer);
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}
