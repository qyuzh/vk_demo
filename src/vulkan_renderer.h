#ifndef VULKAN_RENDERER_H
#define VULKAN_RENDERER_H

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <vulkan/vulkan.h>

#define MAX_FRAMES_IN_FLIGHT 2
#define CIRCLE_SEGMENTS 64
#define MIN_RADIUS 0.1f
#define MAX_RADIUS 0.8f

typedef struct {
  float position[2];
} Vertex;

typedef struct {
  VkInstance instance;
  VkDebugUtilsMessengerEXT debugMessenger;
  VkSurfaceKHR surface;
  VkPhysicalDevice physicalDevice;
  VkDevice device;
  VkQueue graphicsQueue;
  VkQueue presentQueue;
  VkSwapchainKHR swapChain;
  VkImage *swapChainImages;
  VkFormat swapChainImageFormat;
  VkExtent2D swapChainExtent;
  VkImageView *swapChainImageViews;
  VkRenderPass renderPass;
  VkDescriptorSetLayout descriptorSetLayout;
  VkPipelineLayout pipelineLayout;
  VkPipeline graphicsPipeline;
  VkFramebuffer *swapChainFramebuffers;
  VkCommandPool commandPool;
  VkBuffer vertexBuffer;
  VkDeviceMemory vertexBufferMemory;
  VkBuffer indexBuffer;
  VkDeviceMemory indexBufferMemory;
  VkCommandBuffer *commandBuffers;
  VkSemaphore *imageAvailableSemaphores;
  VkSemaphore *renderFinishedSemaphores;
  VkFence *inFlightFences;
  uint32_t currentFrame;
  bool framebufferResized;
  uint32_t swapChainImageCount;
  uint32_t vertexCount;
  uint32_t indexCount;
  double lastRadiusUpdate;
  float currentRadius;
} VulkanRenderer;

// Function declarations
int initVulkan(VulkanRenderer *renderer, GLFWwindow *window);
void drawFrame(VulkanRenderer *renderer);
void cleanupVulkan(VulkanRenderer *renderer);
void createVertexBuffer(VulkanRenderer *renderer);
void createIndexBuffer(VulkanRenderer *renderer);
void updateVertexBuffer(VulkanRenderer *renderer, float radius);
void updateCircleRadius(VulkanRenderer *renderer);
uint32_t findMemoryType(VulkanRenderer *renderer, uint32_t typeFilter,
                        VkMemoryPropertyFlags properties);

#endif // VULKAN_RENDERER_H
