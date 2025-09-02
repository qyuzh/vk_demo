#include "vulkan_renderer.h"
#include <math.h>

const char *validationLayers[] = {"VK_LAYER_KHRONOS_validation"};

const char *deviceExtensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

const int enableValidationLayers = 1;

static VKAPI_ATTR VkBool32 VKAPI_CALL
debugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
              VkDebugUtilsMessageTypeFlagsEXT messageType,
              const VkDebugUtilsMessengerCallbackDataEXT *pCallbackData,
              void *pUserData) {

  fprintf(stderr, "Validation layer: %s\n", pCallbackData->pMessage);
  return VK_FALSE;
}

VkResult CreateDebugUtilsMessengerEXT(
    VkInstance instance, const VkDebugUtilsMessengerCreateInfoEXT *pCreateInfo,
    const VkAllocationCallbacks *pAllocator,
    VkDebugUtilsMessengerEXT *pDebugMessenger) {
  PFN_vkCreateDebugUtilsMessengerEXT func =
      (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
          instance, "vkCreateDebugUtilsMessengerEXT");
  if (func != NULL) {
    return func(instance, pCreateInfo, pAllocator, pDebugMessenger);
  } else {
    return VK_ERROR_EXTENSION_NOT_PRESENT;
  }
}

void DestroyDebugUtilsMessengerEXT(VkInstance instance,
                                   VkDebugUtilsMessengerEXT debugMessenger,
                                   const VkAllocationCallbacks *pAllocator) {
  PFN_vkDestroyDebugUtilsMessengerEXT func =
      (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(
          instance, "vkDestroyDebugUtilsMessengerEXT");
  if (func != NULL) {
    func(instance, debugMessenger, pAllocator);
  }
}

int checkValidationLayerSupport() {
  uint32_t layerCount;
  vkEnumerateInstanceLayerProperties(&layerCount, NULL);

  VkLayerProperties *availableLayers =
      malloc(layerCount * sizeof(VkLayerProperties));
  vkEnumerateInstanceLayerProperties(&layerCount, availableLayers);

  for (int i = 0; i < sizeof(validationLayers) / sizeof(validationLayers[0]);
       i++) {
    bool layerFound = false;

    for (uint32_t j = 0; j < layerCount; j++) {
      if (strcmp(validationLayers[i], availableLayers[j].layerName) == 0) {
        layerFound = true;
        break;
      }
    }

    if (!layerFound) {
      free(availableLayers);
      return 0;
    }
  }

  free(availableLayers);
  return 1;
}

char **getRequiredExtensions(uint32_t *extensionCount) {
  uint32_t glfwExtensionCount = 0;
  const char **glfwExtensions =
      glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

  uint32_t totalExtensions = glfwExtensionCount;
  if (enableValidationLayers) {
    totalExtensions++;
  }

  char **extensions = malloc(totalExtensions * sizeof(char *));

  for (uint32_t i = 0; i < glfwExtensionCount; i++) {
    extensions[i] = malloc(strlen(glfwExtensions[i]) + 1);
    strcpy(extensions[i], glfwExtensions[i]);
  }

  if (enableValidationLayers) {
    extensions[glfwExtensionCount] =
        malloc(strlen(VK_EXT_DEBUG_UTILS_EXTENSION_NAME) + 1);
    strcpy(extensions[glfwExtensionCount], VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
  }

  *extensionCount = totalExtensions;
  return extensions;
}

void populateDebugMessengerCreateInfo(
    VkDebugUtilsMessengerCreateInfoEXT *createInfo) {
  *createInfo = (VkDebugUtilsMessengerCreateInfoEXT){0};
  createInfo->sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
  createInfo->messageSeverity =
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
      VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
  createInfo->messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                            VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
  createInfo->pfnUserCallback = debugCallback;
}

int createInstance(VulkanRenderer *renderer) {
  if (enableValidationLayers && !checkValidationLayerSupport()) {
    fprintf(stderr, "Validation layers requested, but not available!\n");
    return -1;
  }

  VkApplicationInfo appInfo = {0};
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "Vulkan Circle";
  appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion = VK_API_VERSION_1_0;

  VkInstanceCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  uint32_t extensionCount = 0;
  char **extensions = getRequiredExtensions(&extensionCount);

  createInfo.enabledExtensionCount = extensionCount;
  createInfo.ppEnabledExtensionNames = (const char *const *)extensions;

  VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo = {0};
  if (enableValidationLayers) {
    createInfo.enabledLayerCount =
        sizeof(validationLayers) / sizeof(validationLayers[0]);
    createInfo.ppEnabledLayerNames = validationLayers;

    populateDebugMessengerCreateInfo(&debugCreateInfo);
    createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT *)&debugCreateInfo;
  } else {
    createInfo.enabledLayerCount = 0;
    createInfo.pNext = NULL;
  }

  VkResult result = vkCreateInstance(&createInfo, NULL, &renderer->instance);

  // Free allocated memory
  for (uint32_t i = 0; i < extensionCount; i++) {
    free(extensions[i]);
  }
  free(extensions);

  if (result != VK_SUCCESS) {
    fprintf(stderr, "Failed to create instance!\n");
    return -1;
  }

  return 0;
}

int setupDebugMessenger(VulkanRenderer *renderer) {
  if (!enableValidationLayers)
    return 0;

  VkDebugUtilsMessengerCreateInfoEXT createInfo;
  populateDebugMessengerCreateInfo(&createInfo);

  if (CreateDebugUtilsMessengerEXT(renderer->instance, &createInfo, NULL,
                                   &renderer->debugMessenger) != VK_SUCCESS) {
    fprintf(stderr, "Failed to set up debug messenger!\n");
    return -1;
  }

  return 0;
}

int createSurface(VulkanRenderer *renderer, GLFWwindow *window) {
  if (glfwCreateWindowSurface(renderer->instance, window, NULL,
                              &renderer->surface) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create window surface!\n");
    return -1;
  }
  return 0;
}

typedef struct {
  uint32_t graphicsFamily;
  uint32_t presentFamily;
  bool graphicsFamilyFound;
  bool presentFamilyFound;
} QueueFamilyIndices;

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device,
                                     VkSurfaceKHR surface) {
  QueueFamilyIndices indices = {0};

  uint32_t queueFamilyCount = 0;
  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, NULL);

  VkQueueFamilyProperties *queueFamilies =
      malloc(queueFamilyCount * sizeof(VkQueueFamilyProperties));
  vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount,
                                           queueFamilies);

  for (uint32_t i = 0; i < queueFamilyCount; i++) {
    if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) {
      indices.graphicsFamily = i;
      indices.graphicsFamilyFound = true;
    }

    VkBool32 presentSupport = false;
    vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

    if (presentSupport) {
      indices.presentFamily = i;
      indices.presentFamilyFound = true;
    }

    if (indices.graphicsFamilyFound && indices.presentFamilyFound) {
      break;
    }
  }

  free(queueFamilies);
  return indices;
}

bool checkDeviceExtensionSupport(VkPhysicalDevice device) {
  uint32_t extensionCount;
  vkEnumerateDeviceExtensionProperties(device, NULL, &extensionCount, NULL);

  VkExtensionProperties *availableExtensions =
      malloc(extensionCount * sizeof(VkExtensionProperties));
  vkEnumerateDeviceExtensionProperties(device, NULL, &extensionCount,
                                       availableExtensions);

  uint32_t requiredExtensionCount =
      sizeof(deviceExtensions) / sizeof(deviceExtensions[0]);

  for (uint32_t i = 0; i < requiredExtensionCount; i++) {
    bool extensionFound = false;

    for (uint32_t j = 0; j < extensionCount; j++) {
      if (strcmp(deviceExtensions[i], availableExtensions[j].extensionName) ==
          0) {
        extensionFound = true;
        break;
      }
    }

    if (!extensionFound) {
      free(availableExtensions);
      return false;
    }
  }

  free(availableExtensions);
  return true;
}

typedef struct {
  VkSurfaceCapabilitiesKHR capabilities;
  VkSurfaceFormatKHR *formats;
  uint32_t formatCount;
  VkPresentModeKHR *presentModes;
  uint32_t presentModeCount;
} SwapChainSupportDetails;

SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device,
                                              VkSurfaceKHR surface) {
  SwapChainSupportDetails details = {0};

  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface,
                                            &details.capabilities);

  vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &details.formatCount,
                                       NULL);
  if (details.formatCount != 0) {
    details.formats = malloc(details.formatCount * sizeof(VkSurfaceFormatKHR));
    vkGetPhysicalDeviceSurfaceFormatsKHR(device, surface, &details.formatCount,
                                         details.formats);
  }

  vkGetPhysicalDeviceSurfacePresentModesKHR(device, surface,
                                            &details.presentModeCount, NULL);
  if (details.presentModeCount != 0) {
    details.presentModes =
        malloc(details.presentModeCount * sizeof(VkPresentModeKHR));
    vkGetPhysicalDeviceSurfacePresentModesKHR(
        device, surface, &details.presentModeCount, details.presentModes);
  }

  return details;
}

bool isDeviceSuitable(VkPhysicalDevice device, VkSurfaceKHR surface) {
  QueueFamilyIndices indices = findQueueFamilies(device, surface);

  bool extensionsSupported = checkDeviceExtensionSupport(device);

  bool swapChainAdequate = false;
  if (extensionsSupported) {
    SwapChainSupportDetails swapChainSupport =
        querySwapChainSupport(device, surface);
    swapChainAdequate = swapChainSupport.formatCount > 0 &&
                        swapChainSupport.presentModeCount > 0;

    if (swapChainSupport.formats)
      free(swapChainSupport.formats);
    if (swapChainSupport.presentModes)
      free(swapChainSupport.presentModes);
  }

  return indices.graphicsFamilyFound && indices.presentFamilyFound &&
         extensionsSupported && swapChainAdequate;
}

int pickPhysicalDevice(VulkanRenderer *renderer) {
  uint32_t deviceCount = 0;
  vkEnumeratePhysicalDevices(renderer->instance, &deviceCount, NULL);

  if (deviceCount == 0) {
    fprintf(stderr, "Failed to find GPUs with Vulkan support!\n");
    return -1;
  }

  VkPhysicalDevice *devices = malloc(deviceCount * sizeof(VkPhysicalDevice));
  vkEnumeratePhysicalDevices(renderer->instance, &deviceCount, devices);

  for (uint32_t i = 0; i < deviceCount; i++) {
    if (isDeviceSuitable(devices[i], renderer->surface)) {
      renderer->physicalDevice = devices[i];
      break;
    }
  }

  free(devices);

  if (renderer->physicalDevice == VK_NULL_HANDLE) {
    fprintf(stderr, "Failed to find a suitable GPU!\n");
    return -1;
  }

  return 0;
}

int createLogicalDevice(VulkanRenderer *renderer) {
  QueueFamilyIndices indices =
      findQueueFamilies(renderer->physicalDevice, renderer->surface);

  VkDeviceQueueCreateInfo *queueCreateInfos;
  uint32_t uniqueQueueFamilies[2];
  uint32_t queueFamilyCount;

  if (indices.graphicsFamily == indices.presentFamily) {
    queueFamilyCount = 1;
    uniqueQueueFamilies[0] = indices.graphicsFamily;
  } else {
    queueFamilyCount = 2;
    uniqueQueueFamilies[0] = indices.graphicsFamily;
    uniqueQueueFamilies[1] = indices.presentFamily;
  }

  queueCreateInfos = malloc(queueFamilyCount * sizeof(VkDeviceQueueCreateInfo));

  float queuePriority = 1.0f;
  for (uint32_t i = 0; i < queueFamilyCount; i++) {
    VkDeviceQueueCreateInfo queueCreateInfo = {0};
    queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex = uniqueQueueFamilies[i];
    queueCreateInfo.queueCount = 1;
    queueCreateInfo.pQueuePriorities = &queuePriority;
    queueCreateInfos[i] = queueCreateInfo;
  }

  VkPhysicalDeviceFeatures deviceFeatures = {0};

  VkDeviceCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
  createInfo.queueCreateInfoCount = queueFamilyCount;
  createInfo.pQueueCreateInfos = queueCreateInfos;
  createInfo.pEnabledFeatures = &deviceFeatures;
  createInfo.enabledExtensionCount =
      sizeof(deviceExtensions) / sizeof(deviceExtensions[0]);
  createInfo.ppEnabledExtensionNames = deviceExtensions;

  if (enableValidationLayers) {
    createInfo.enabledLayerCount =
        sizeof(validationLayers) / sizeof(validationLayers[0]);
    createInfo.ppEnabledLayerNames = validationLayers;
  } else {
    createInfo.enabledLayerCount = 0;
  }

  if (vkCreateDevice(renderer->physicalDevice, &createInfo, NULL,
                     &renderer->device) != VK_SUCCESS) {
    free(queueCreateInfos);
    fprintf(stderr, "Failed to create logical device!\n");
    return -1;
  }

  vkGetDeviceQueue(renderer->device, indices.graphicsFamily, 0,
                   &renderer->graphicsQueue);
  vkGetDeviceQueue(renderer->device, indices.presentFamily, 0,
                   &renderer->presentQueue);

  free(queueCreateInfos);
  return 0;
}

VkSurfaceFormatKHR
chooseSwapSurfaceFormat(const VkSurfaceFormatKHR *availableFormats,
                        uint32_t formatCount) {
  for (uint32_t i = 0; i < formatCount; i++) {
    if (availableFormats[i].format == VK_FORMAT_B8G8R8A8_SRGB &&
        availableFormats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
      return availableFormats[i];
    }
  }
  return availableFormats[0];
}

VkPresentModeKHR
chooseSwapPresentMode(const VkPresentModeKHR *availablePresentModes,
                      uint32_t presentModeCount) {
  for (uint32_t i = 0; i < presentModeCount; i++) {
    if (availablePresentModes[i] == VK_PRESENT_MODE_MAILBOX_KHR) {
      return availablePresentModes[i];
    }
  }
  return VK_PRESENT_MODE_FIFO_KHR;
}

VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR *capabilities,
                            GLFWwindow *window) {
  if (capabilities->currentExtent.width != UINT32_MAX) {
    return capabilities->currentExtent;
  } else {
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    VkExtent2D actualExtent = {(uint32_t)width, (uint32_t)height};

    actualExtent.width = actualExtent.width > capabilities->maxImageExtent.width
                             ? capabilities->maxImageExtent.width
                             : actualExtent.width;
    actualExtent.width = actualExtent.width < capabilities->minImageExtent.width
                             ? capabilities->minImageExtent.width
                             : actualExtent.width;

    actualExtent.height =
        actualExtent.height > capabilities->maxImageExtent.height
            ? capabilities->maxImageExtent.height
            : actualExtent.height;
    actualExtent.height =
        actualExtent.height < capabilities->minImageExtent.height
            ? capabilities->minImageExtent.height
            : actualExtent.height;

    return actualExtent;
  }
}

int createSwapChain(VulkanRenderer *renderer, GLFWwindow *window) {
  SwapChainSupportDetails swapChainSupport =
      querySwapChainSupport(renderer->physicalDevice, renderer->surface);

  VkSurfaceFormatKHR surfaceFormat = chooseSwapSurfaceFormat(
      swapChainSupport.formats, swapChainSupport.formatCount);
  VkPresentModeKHR presentMode = chooseSwapPresentMode(
      swapChainSupport.presentModes, swapChainSupport.presentModeCount);
  VkExtent2D extent = chooseSwapExtent(&swapChainSupport.capabilities, window);

  uint32_t imageCount = swapChainSupport.capabilities.minImageCount + 1;
  if (swapChainSupport.capabilities.maxImageCount > 0 &&
      imageCount > swapChainSupport.capabilities.maxImageCount) {
    imageCount = swapChainSupport.capabilities.maxImageCount;
  }

  VkSwapchainCreateInfoKHR createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
  createInfo.surface = renderer->surface;
  createInfo.minImageCount = imageCount;
  createInfo.imageFormat = surfaceFormat.format;
  createInfo.imageColorSpace = surfaceFormat.colorSpace;
  createInfo.imageExtent = extent;
  createInfo.imageArrayLayers = 1;
  createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

  QueueFamilyIndices indices =
      findQueueFamilies(renderer->physicalDevice, renderer->surface);
  uint32_t queueFamilyIndices[] = {indices.graphicsFamily,
                                   indices.presentFamily};

  if (indices.graphicsFamily != indices.presentFamily) {
    createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
    createInfo.queueFamilyIndexCount = 2;
    createInfo.pQueueFamilyIndices = queueFamilyIndices;
  } else {
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
  }

  createInfo.preTransform = swapChainSupport.capabilities.currentTransform;
  createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
  createInfo.presentMode = presentMode;
  createInfo.clipped = VK_TRUE;
  createInfo.oldSwapchain = VK_NULL_HANDLE;

  if (vkCreateSwapchainKHR(renderer->device, &createInfo, NULL,
                           &renderer->swapChain) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create swap chain!\n");
    return -1;
  }

  vkGetSwapchainImagesKHR(renderer->device, renderer->swapChain,
                          &renderer->swapChainImageCount, NULL);
  renderer->swapChainImages =
      malloc(renderer->swapChainImageCount * sizeof(VkImage));
  vkGetSwapchainImagesKHR(renderer->device, renderer->swapChain,
                          &renderer->swapChainImageCount,
                          renderer->swapChainImages);

  renderer->swapChainImageFormat = surfaceFormat.format;
  renderer->swapChainExtent = extent;

  // Free swap chain support details
  if (swapChainSupport.formats)
    free(swapChainSupport.formats);
  if (swapChainSupport.presentModes)
    free(swapChainSupport.presentModes);

  return 0;
}

int createImageViews(VulkanRenderer *renderer) {
  renderer->swapChainImageViews =
      malloc(renderer->swapChainImageCount * sizeof(VkImageView));

  for (uint32_t i = 0; i < renderer->swapChainImageCount; i++) {
    VkImageViewCreateInfo createInfo = {0};
    createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    createInfo.image = renderer->swapChainImages[i];
    createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    createInfo.format = renderer->swapChainImageFormat;
    createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
    createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    createInfo.subresourceRange.baseMipLevel = 0;
    createInfo.subresourceRange.levelCount = 1;
    createInfo.subresourceRange.baseArrayLayer = 0;
    createInfo.subresourceRange.layerCount = 1;

    if (vkCreateImageView(renderer->device, &createInfo, NULL,
                          &renderer->swapChainImageViews[i]) != VK_SUCCESS) {
      fprintf(stderr, "Failed to create image views!\n");
      return -1;
    }
  }

  return 0;
}

int createRenderPass(VulkanRenderer *renderer) {
  VkAttachmentDescription colorAttachment = {0};
  colorAttachment.format = renderer->swapChainImageFormat;
  colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
  colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
  colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
  colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
  colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
  colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
  colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

  VkAttachmentReference colorAttachmentRef = {0};
  colorAttachmentRef.attachment = 0;
  colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

  VkSubpassDescription subpass = {0};
  subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
  subpass.colorAttachmentCount = 1;
  subpass.pColorAttachments = &colorAttachmentRef;

  VkSubpassDependency dependency = {0};
  dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
  dependency.dstSubpass = 0;
  dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  dependency.srcAccessMask = 0;
  dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

  VkRenderPassCreateInfo renderPassInfo = {0};
  renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
  renderPassInfo.attachmentCount = 1;
  renderPassInfo.pAttachments = &colorAttachment;
  renderPassInfo.subpassCount = 1;
  renderPassInfo.pSubpasses = &subpass;
  renderPassInfo.dependencyCount = 1;
  renderPassInfo.pDependencies = &dependency;

  if (vkCreateRenderPass(renderer->device, &renderPassInfo, NULL,
                         &renderer->renderPass) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create render pass!\n");
    return -1;
  }

  return 0;
}

char *readFile(const char *filename, size_t *fileSize) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    fprintf(stderr, "Failed to open file: %s\n", filename);
    return NULL;
  }

  fseek(file, 0, SEEK_END);
  *fileSize = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *buffer = malloc(*fileSize);
  if (!buffer) {
    fprintf(stderr, "Failed to allocate memory for file: %s\n", filename);
    fclose(file);
    return NULL;
  }

  fread(buffer, 1, *fileSize, file);
  fclose(file);

  return buffer;
}

VkShaderModule createShaderModule(VulkanRenderer *renderer, const char *code,
                                  size_t codeSize) {
  VkShaderModuleCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
  createInfo.codeSize = codeSize;
  createInfo.pCode = (const uint32_t *)code;

  VkShaderModule shaderModule;
  if (vkCreateShaderModule(renderer->device, &createInfo, NULL,
                           &shaderModule) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create shader module!\n");
    return VK_NULL_HANDLE;
  }

  return shaderModule;
}

int createGraphicsPipeline(VulkanRenderer *renderer) {
  // Load shaders
  size_t vertShaderSize, fragShaderSize;
  char *vertShaderCode = readFile("circle.vert.spv", &vertShaderSize);
  char *fragShaderCode = readFile("circle.frag.spv", &fragShaderSize);

  if (!vertShaderCode || !fragShaderCode) {
    fprintf(stderr, "Failed to load shader files!\n");
    return -1;
  }

  VkShaderModule vertShaderModule =
      createShaderModule(renderer, vertShaderCode, vertShaderSize);
  VkShaderModule fragShaderModule =
      createShaderModule(renderer, fragShaderCode, fragShaderSize);

  VkPipelineShaderStageCreateInfo vertShaderStageInfo = {0};
  vertShaderStageInfo.sType =
      VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  vertShaderStageInfo.stage = VK_SHADER_STAGE_VERTEX_BIT;
  vertShaderStageInfo.module = vertShaderModule;
  vertShaderStageInfo.pName = "main";

  VkPipelineShaderStageCreateInfo fragShaderStageInfo = {0};
  fragShaderStageInfo.sType =
      VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
  fragShaderStageInfo.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
  fragShaderStageInfo.module = fragShaderModule;
  fragShaderStageInfo.pName = "main";

  VkPipelineShaderStageCreateInfo shaderStages[] = {vertShaderStageInfo,
                                                    fragShaderStageInfo};

  VkVertexInputBindingDescription bindingDescription = {0};
  bindingDescription.binding = 0;
  bindingDescription.stride = sizeof(Vertex);
  bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

  VkVertexInputAttributeDescription attributeDescription = {0};
  attributeDescription.binding = 0;
  attributeDescription.location = 0;
  attributeDescription.format = VK_FORMAT_R32G32_SFLOAT;
  attributeDescription.offset = 0;

  VkPipelineVertexInputStateCreateInfo vertexInputInfo = {0};
  vertexInputInfo.sType =
      VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
  vertexInputInfo.vertexBindingDescriptionCount = 1;
  vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
  vertexInputInfo.vertexAttributeDescriptionCount = 1;
  vertexInputInfo.pVertexAttributeDescriptions = &attributeDescription;

  VkPipelineInputAssemblyStateCreateInfo inputAssembly = {0};
  inputAssembly.sType =
      VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
  inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
  inputAssembly.primitiveRestartEnable = VK_FALSE;

  VkViewport viewport = {0};
  viewport.x = 0.0f;
  viewport.y = 0.0f;
  viewport.width = (float)renderer->swapChainExtent.width;
  viewport.height = (float)renderer->swapChainExtent.height;
  viewport.minDepth = 0.0f;
  viewport.maxDepth = 1.0f;

  VkRect2D scissor = {0};
  scissor.offset = (VkOffset2D){0, 0};
  scissor.extent = renderer->swapChainExtent;

  VkPipelineViewportStateCreateInfo viewportState = {0};
  viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
  viewportState.viewportCount = 1;
  viewportState.pViewports = &viewport;
  viewportState.scissorCount = 1;
  viewportState.pScissors = &scissor;

  VkPipelineRasterizationStateCreateInfo rasterizer = {0};
  rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
  rasterizer.depthClampEnable = VK_FALSE;
  rasterizer.rasterizerDiscardEnable = VK_FALSE;
  rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
  rasterizer.lineWidth = 1.0f;
  rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
  rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
  rasterizer.depthBiasEnable = VK_FALSE;

  VkPipelineMultisampleStateCreateInfo multisampling = {0};
  multisampling.sType =
      VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
  multisampling.sampleShadingEnable = VK_FALSE;
  multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

  VkPipelineColorBlendAttachmentState colorBlendAttachment = {0};
  colorBlendAttachment.colorWriteMask =
      VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
      VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
  colorBlendAttachment.blendEnable = VK_FALSE;

  VkPipelineColorBlendStateCreateInfo colorBlending = {0};
  colorBlending.sType =
      VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
  colorBlending.logicOpEnable = VK_FALSE;
  colorBlending.logicOp = VK_LOGIC_OP_COPY;
  colorBlending.attachmentCount = 1;
  colorBlending.pAttachments = &colorBlendAttachment;

  VkPipelineLayoutCreateInfo pipelineLayoutInfo = {0};
  pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

  if (vkCreatePipelineLayout(renderer->device, &pipelineLayoutInfo, NULL,
                             &renderer->pipelineLayout) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create pipeline layout!\n");
    return -1;
  }

  VkGraphicsPipelineCreateInfo pipelineInfo = {0};
  pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
  pipelineInfo.stageCount = 2;
  pipelineInfo.pStages = shaderStages;
  pipelineInfo.pVertexInputState = &vertexInputInfo;
  pipelineInfo.pInputAssemblyState = &inputAssembly;
  pipelineInfo.pViewportState = &viewportState;
  pipelineInfo.pRasterizationState = &rasterizer;
  pipelineInfo.pMultisampleState = &multisampling;
  pipelineInfo.pColorBlendState = &colorBlending;
  pipelineInfo.layout = renderer->pipelineLayout;
  pipelineInfo.renderPass = renderer->renderPass;
  pipelineInfo.subpass = 0;
  pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;

  if (vkCreateGraphicsPipelines(renderer->device, VK_NULL_HANDLE, 1,
                                &pipelineInfo, NULL,
                                &renderer->graphicsPipeline) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create graphics pipeline!\n");
    return -1;
  }

  // Cleanup shader modules
  vkDestroyShaderModule(renderer->device, fragShaderModule, NULL);
  vkDestroyShaderModule(renderer->device, vertShaderModule, NULL);
  free(vertShaderCode);
  free(fragShaderCode);

  return 0;
}

int createFramebuffers(VulkanRenderer *renderer) {
  renderer->swapChainFramebuffers =
      malloc(renderer->swapChainImageCount * sizeof(VkFramebuffer));

  for (uint32_t i = 0; i < renderer->swapChainImageCount; i++) {
    VkImageView attachments[] = {renderer->swapChainImageViews[i]};

    VkFramebufferCreateInfo framebufferInfo = {0};
    framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    framebufferInfo.renderPass = renderer->renderPass;
    framebufferInfo.attachmentCount = 1;
    framebufferInfo.pAttachments = attachments;
    framebufferInfo.width = renderer->swapChainExtent.width;
    framebufferInfo.height = renderer->swapChainExtent.height;
    framebufferInfo.layers = 1;

    if (vkCreateFramebuffer(renderer->device, &framebufferInfo, NULL,
                            &renderer->swapChainFramebuffers[i]) !=
        VK_SUCCESS) {
      fprintf(stderr, "Failed to create framebuffer!\n");
      return -1;
    }
  }

  return 0;
}

int createCommandPool(VulkanRenderer *renderer) {
  QueueFamilyIndices queueFamilyIndices =
      findQueueFamilies(renderer->physicalDevice, renderer->surface);

  VkCommandPoolCreateInfo poolInfo = {0};
  poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
  poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
  poolInfo.queueFamilyIndex = queueFamilyIndices.graphicsFamily;

  if (vkCreateCommandPool(renderer->device, &poolInfo, NULL,
                          &renderer->commandPool) != VK_SUCCESS) {
    fprintf(stderr, "Failed to create command pool!\n");
    return -1;
  }

  return 0;
}

uint32_t findMemoryType(VulkanRenderer *renderer, uint32_t typeFilter,
                        VkMemoryPropertyFlags properties) {
  VkPhysicalDeviceMemoryProperties memProperties;
  vkGetPhysicalDeviceMemoryProperties(renderer->physicalDevice, &memProperties);

  for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
    if ((typeFilter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags &
                                    properties) == properties) {
      return i;
    }
  }

  fprintf(stderr, "Failed to find suitable memory type!\n");
  return UINT32_MAX;
}

int createBuffer(VulkanRenderer *renderer, VkDeviceSize size,
                 VkBufferUsageFlags usage, VkMemoryPropertyFlags properties,
                 VkBuffer *buffer, VkDeviceMemory *bufferMemory) {
  VkBufferCreateInfo bufferInfo = {0};
  bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
  bufferInfo.size = size;
  bufferInfo.usage = usage;
  bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

  if (vkCreateBuffer(renderer->device, &bufferInfo, NULL, buffer) !=
      VK_SUCCESS) {
    fprintf(stderr, "Failed to create buffer!\n");
    return -1;
  }

  VkMemoryRequirements memRequirements;
  vkGetBufferMemoryRequirements(renderer->device, *buffer, &memRequirements);

  VkMemoryAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  allocInfo.allocationSize = memRequirements.size;
  allocInfo.memoryTypeIndex =
      findMemoryType(renderer, memRequirements.memoryTypeBits, properties);

  if (vkAllocateMemory(renderer->device, &allocInfo, NULL, bufferMemory) !=
      VK_SUCCESS) {
    fprintf(stderr, "Failed to allocate buffer memory!\n");
    return -1;
  }

  vkBindBufferMemory(renderer->device, *buffer, *bufferMemory, 0);
  return 0;
}

void createVertexBuffer(VulkanRenderer *renderer) {
  // Create circle vertices
  Vertex *vertices = malloc((CIRCLE_SEGMENTS + 1) * sizeof(Vertex));

  // Center vertex
  vertices[0] = (Vertex){{0.0f, 0.0f}};

  // Circle vertices - use current radius
  float radius = renderer->currentRadius;
  for (int i = 0; i < CIRCLE_SEGMENTS; i++) {
    float angle = 2.0f * M_PI * i / CIRCLE_SEGMENTS;
    vertices[i + 1] = (Vertex){{radius * cosf(angle), radius * sinf(angle)}};
  }

  renderer->vertexCount = CIRCLE_SEGMENTS + 1;

  VkDeviceSize bufferSize = sizeof(Vertex) * renderer->vertexCount;

  VkBuffer stagingBuffer;
  VkDeviceMemory stagingBufferMemory;
  createBuffer(renderer, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
               VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
               &stagingBuffer, &stagingBufferMemory);

  void *data;
  vkMapMemory(renderer->device, stagingBufferMemory, 0, bufferSize, 0, &data);
  memcpy(data, vertices, (size_t)bufferSize);
  vkUnmapMemory(renderer->device, stagingBufferMemory);

  createBuffer(renderer, bufferSize,
               VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                   VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
               VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &renderer->vertexBuffer,
               &renderer->vertexBufferMemory);

  // Copy data from staging buffer
  VkCommandBufferAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
  allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  allocInfo.commandPool = renderer->commandPool;
  allocInfo.commandBufferCount = 1;

  VkCommandBuffer commandBuffer;
  vkAllocateCommandBuffers(renderer->device, &allocInfo, &commandBuffer);

  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
  beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

  vkBeginCommandBuffer(commandBuffer, &beginInfo);

  VkBufferCopy copyRegion = {0};
  copyRegion.size = bufferSize;
  vkCmdCopyBuffer(commandBuffer, stagingBuffer, renderer->vertexBuffer, 1,
                  &copyRegion);

  vkEndCommandBuffer(commandBuffer);

  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;

  vkQueueSubmit(renderer->graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE);
  vkQueueWaitIdle(renderer->graphicsQueue);

  vkFreeCommandBuffers(renderer->device, renderer->commandPool, 1,
                       &commandBuffer);
  vkDestroyBuffer(renderer->device, stagingBuffer, NULL);
  vkFreeMemory(renderer->device, stagingBufferMemory, NULL);

  free(vertices);
}

void updateVertexBuffer(VulkanRenderer *renderer, float radius) {
  // Create new circle vertices with updated radius
  Vertex *vertices = malloc((CIRCLE_SEGMENTS + 1) * sizeof(Vertex));

  // Center vertex
  vertices[0] = (Vertex){{0.0f, 0.0f}};

  // Circle vertices with new radius
  for (int i = 0; i < CIRCLE_SEGMENTS; i++) {
    float angle = 2.0f * M_PI * i / CIRCLE_SEGMENTS;
    vertices[i + 1] = (Vertex){{radius * cosf(angle), radius * sinf(angle)}};
  }

  VkDeviceSize bufferSize = sizeof(Vertex) * renderer->vertexCount;

  // Update the vertex buffer data
  VkBuffer stagingBuffer;
  VkDeviceMemory stagingBufferMemory;
  createBuffer(renderer, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
               VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
               &stagingBuffer, &stagingBufferMemory);

  void *data;
  vkMapMemory(renderer->device, stagingBufferMemory, 0, bufferSize, 0, &data);
  memcpy(data, vertices, (size_t)bufferSize);
  vkUnmapMemory(renderer->device, stagingBufferMemory);

  // Copy data from staging buffer to vertex buffer
  VkCommandBufferAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
  allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  allocInfo.commandPool = renderer->commandPool;
  allocInfo.commandBufferCount = 1;

  VkCommandBuffer commandBuffer;
  vkAllocateCommandBuffers(renderer->device, &allocInfo, &commandBuffer);

  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
  beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

  vkBeginCommandBuffer(commandBuffer, &beginInfo);

  VkBufferCopy copyRegion = {0};
  copyRegion.size = bufferSize;
  vkCmdCopyBuffer(commandBuffer, stagingBuffer, renderer->vertexBuffer, 1,
                  &copyRegion);

  vkEndCommandBuffer(commandBuffer);

  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;

  vkQueueSubmit(renderer->graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE);
  vkQueueWaitIdle(renderer->graphicsQueue);

  vkFreeCommandBuffers(renderer->device, renderer->commandPool, 1,
                       &commandBuffer);
  vkDestroyBuffer(renderer->device, stagingBuffer, NULL);
  vkFreeMemory(renderer->device, stagingBufferMemory, NULL);

  free(vertices);
}

void updateCircleRadius(VulkanRenderer *renderer) {
  double currentTime = glfwGetTime();

  // Update radius every second
  if (currentTime - renderer->lastRadiusUpdate >= 1.0) {
    // Calculate new radius using a sine wave for smooth animation
    float time_factor = (float)(currentTime * 0.5); // Slow down the animation
    float radius_range = MAX_RADIUS - MIN_RADIUS;
    renderer->currentRadius =
        MIN_RADIUS + radius_range * (0.5f + 0.5f * sinf(time_factor));

    // Wait for any pending operations before updating buffer
    vkDeviceWaitIdle(renderer->device);

    // Update the vertex buffer with new radius
    updateVertexBuffer(renderer, renderer->currentRadius);

    renderer->lastRadiusUpdate = currentTime;

    printf("Circle radius updated to: %.2f\n", renderer->currentRadius);
  }
}

void createIndexBuffer(VulkanRenderer *renderer) {
  // Create indices for circle triangles
  uint16_t *indices = malloc(CIRCLE_SEGMENTS * 3 * sizeof(uint16_t));

  for (int i = 0; i < CIRCLE_SEGMENTS; i++) {
    indices[i * 3] = 0; // Center vertex
    indices[i * 3 + 1] = i + 1;
    indices[i * 3 + 2] = ((i + 1) % CIRCLE_SEGMENTS) + 1;
  }

  renderer->indexCount = CIRCLE_SEGMENTS * 3;

  VkDeviceSize bufferSize = sizeof(uint16_t) * renderer->indexCount;

  VkBuffer stagingBuffer;
  VkDeviceMemory stagingBufferMemory;
  createBuffer(renderer, bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
               VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                   VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
               &stagingBuffer, &stagingBufferMemory);

  void *data;
  vkMapMemory(renderer->device, stagingBufferMemory, 0, bufferSize, 0, &data);
  memcpy(data, indices, (size_t)bufferSize);
  vkUnmapMemory(renderer->device, stagingBufferMemory);

  createBuffer(renderer, bufferSize,
               VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                   VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
               VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, &renderer->indexBuffer,
               &renderer->indexBufferMemory);

  // Copy data from staging buffer
  VkCommandBufferAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
  allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  allocInfo.commandPool = renderer->commandPool;
  allocInfo.commandBufferCount = 1;

  VkCommandBuffer commandBuffer;
  vkAllocateCommandBuffers(renderer->device, &allocInfo, &commandBuffer);

  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
  beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

  vkBeginCommandBuffer(commandBuffer, &beginInfo);

  VkBufferCopy copyRegion = {0};
  copyRegion.size = bufferSize;
  vkCmdCopyBuffer(commandBuffer, stagingBuffer, renderer->indexBuffer, 1,
                  &copyRegion);

  vkEndCommandBuffer(commandBuffer);

  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuffer;

  vkQueueSubmit(renderer->graphicsQueue, 1, &submitInfo, VK_NULL_HANDLE);
  vkQueueWaitIdle(renderer->graphicsQueue);

  vkFreeCommandBuffers(renderer->device, renderer->commandPool, 1,
                       &commandBuffer);
  vkDestroyBuffer(renderer->device, stagingBuffer, NULL);
  vkFreeMemory(renderer->device, stagingBufferMemory, NULL);

  free(indices);
}

int createCommandBuffers(VulkanRenderer *renderer) {
  renderer->commandBuffers =
      malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkCommandBuffer));

  VkCommandBufferAllocateInfo allocInfo = {0};
  allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
  allocInfo.commandPool = renderer->commandPool;
  allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
  allocInfo.commandBufferCount = MAX_FRAMES_IN_FLIGHT;

  if (vkAllocateCommandBuffers(renderer->device, &allocInfo,
                               renderer->commandBuffers) != VK_SUCCESS) {
    fprintf(stderr, "Failed to allocate command buffers!\n");
    return -1;
  }

  return 0;
}

int createSyncObjects(VulkanRenderer *renderer) {
  renderer->imageAvailableSemaphores =
      malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkSemaphore));
  renderer->renderFinishedSemaphores =
      malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkSemaphore));
  renderer->inFlightFences = malloc(MAX_FRAMES_IN_FLIGHT * sizeof(VkFence));

  VkSemaphoreCreateInfo semaphoreInfo = {0};
  semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

  VkFenceCreateInfo fenceInfo = {0};
  fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
  fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

  for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    if (vkCreateSemaphore(renderer->device, &semaphoreInfo, NULL,
                          &renderer->imageAvailableSemaphores[i]) !=
            VK_SUCCESS ||
        vkCreateSemaphore(renderer->device, &semaphoreInfo, NULL,
                          &renderer->renderFinishedSemaphores[i]) !=
            VK_SUCCESS ||
        vkCreateFence(renderer->device, &fenceInfo, NULL,
                      &renderer->inFlightFences[i]) != VK_SUCCESS) {

      fprintf(stderr,
              "Failed to create synchronization objects for a frame!\n");
      return -1;
    }
  }

  return 0;
}

void recordCommandBuffer(VulkanRenderer *renderer,
                         VkCommandBuffer commandBuffer, uint32_t imageIndex) {
  VkCommandBufferBeginInfo beginInfo = {0};
  beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

  if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS) {
    fprintf(stderr, "Failed to begin recording command buffer!\n");
    return;
  }

  VkRenderPassBeginInfo renderPassInfo = {0};
  renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
  renderPassInfo.renderPass = renderer->renderPass;
  renderPassInfo.framebuffer = renderer->swapChainFramebuffers[imageIndex];
  renderPassInfo.renderArea.offset = (VkOffset2D){0, 0};
  renderPassInfo.renderArea.extent = renderer->swapChainExtent;

  VkClearValue clearColor = {0};
  clearColor.color.float32[0] = 0.0f;
  clearColor.color.float32[1] = 0.0f;
  clearColor.color.float32[2] = 0.0f;
  clearColor.color.float32[3] = 1.0f;
  renderPassInfo.clearValueCount = 1;
  renderPassInfo.pClearValues = &clearColor;

  vkCmdBeginRenderPass(commandBuffer, &renderPassInfo,
                       VK_SUBPASS_CONTENTS_INLINE);
  vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                    renderer->graphicsPipeline);

  VkBuffer vertexBuffers[] = {renderer->vertexBuffer};
  VkDeviceSize offsets[] = {0};
  vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);
  vkCmdBindIndexBuffer(commandBuffer, renderer->indexBuffer, 0,
                       VK_INDEX_TYPE_UINT16);

  vkCmdDrawIndexed(commandBuffer, renderer->indexCount, 1, 0, 0, 0);

  vkCmdEndRenderPass(commandBuffer);

  if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS) {
    fprintf(stderr, "Failed to record command buffer!\n");
  }
}

void drawFrame(VulkanRenderer *renderer) {
  // Wait for the previous frame to finish
  vkWaitForFences(renderer->device, 1,
                  &renderer->inFlightFences[renderer->currentFrame], VK_TRUE,
                  UINT64_MAX);

  uint32_t imageIndex;
  // Acquire an image from the swap chain
  VkResult result = vkAcquireNextImageKHR(
      renderer->device, renderer->swapChain, UINT64_MAX,
      renderer->imageAvailableSemaphores[renderer->currentFrame],
      VK_NULL_HANDLE, &imageIndex);

  if (result == VK_ERROR_OUT_OF_DATE_KHR) {
    // Swap chain is out of date (e.g., window resized), should recreate swap
    // chain
    return;
  } else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
    fprintf(stderr, "Failed to acquire swap chain image!\n");
    return;
  }

  // Reset the fence for the current frame
  vkResetFences(renderer->device, 1,
                &renderer->inFlightFences[renderer->currentFrame]);

  // Reset and record the command buffer for the current frame
  vkResetCommandBuffer(renderer->commandBuffers[renderer->currentFrame], 0);
  recordCommandBuffer(
      renderer, renderer->commandBuffers[renderer->currentFrame], imageIndex);

  // Submit the recorded command buffer to the graphics queue
  VkSubmitInfo submitInfo = {0};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

  VkSemaphore waitSemaphores[] = {
      renderer->imageAvailableSemaphores[renderer->currentFrame]};
  VkPipelineStageFlags waitStages[] = {
      VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
  submitInfo.waitSemaphoreCount = 1;
  submitInfo.pWaitSemaphores = waitSemaphores;
  submitInfo.pWaitDstStageMask = waitStages;

  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers =
      &renderer->commandBuffers[renderer->currentFrame];

  VkSemaphore signalSemaphores[] = {
      renderer->renderFinishedSemaphores[renderer->currentFrame]};
  submitInfo.signalSemaphoreCount = 1;
  submitInfo.pSignalSemaphores = signalSemaphores;

  if (vkQueueSubmit(renderer->graphicsQueue, 1, &submitInfo,
                    renderer->inFlightFences[renderer->currentFrame]) !=
      VK_SUCCESS) {
    fprintf(stderr, "Failed to submit draw command buffer!\n");
    return;
  }

  // Present the rendered image to the screen
  VkPresentInfoKHR presentInfo = {0};
  presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
  presentInfo.waitSemaphoreCount = 1;
  presentInfo.pWaitSemaphores = signalSemaphores;

  VkSwapchainKHR swapChains[] = {renderer->swapChain};
  presentInfo.swapchainCount = 1;
  presentInfo.pSwapchains = swapChains;
  presentInfo.pImageIndices = &imageIndex;

  result = vkQueuePresentKHR(renderer->presentQueue, &presentInfo);

  if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR ||
      renderer->framebufferResized) {
    // Swap chain needs to be recreated (e.g., window resized)
    renderer->framebufferResized = false;
    // Handle swapchain recreation here if needed
  } else if (result != VK_SUCCESS) {
    fprintf(stderr, "Failed to present swap chain image!\n");
  }

  // Advance to the next frame
  renderer->currentFrame = (renderer->currentFrame + 1) % MAX_FRAMES_IN_FLIGHT;
}

int initVulkan(VulkanRenderer *renderer, GLFWwindow *window) {
  if (createInstance(renderer) != 0)
    return -1;
  if (setupDebugMessenger(renderer) != 0)
    return -1;
  if (createSurface(renderer, window) != 0)
    return -1;
  if (pickPhysicalDevice(renderer) != 0)
    return -1;
  if (createLogicalDevice(renderer) != 0)
    return -1;
  if (createSwapChain(renderer, window) != 0)
    return -1;
  if (createImageViews(renderer) != 0)
    return -1;
  if (createRenderPass(renderer) != 0)
    return -1;
  if (createGraphicsPipeline(renderer) != 0)
    return -1;
  if (createFramebuffers(renderer) != 0)
    return -1;
  if (createCommandPool(renderer) != 0)
    return -1;

  // Initialize animation parameters
  renderer->currentRadius = 0.5f; // Start with medium radius
  renderer->lastRadiusUpdate = glfwGetTime();

  createVertexBuffer(renderer);
  createIndexBuffer(renderer);

  if (createCommandBuffers(renderer) != 0)
    return -1;
  if (createSyncObjects(renderer) != 0)
    return -1;

  return 0;
}

void cleanupVulkan(VulkanRenderer *renderer) {
  for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
    vkDestroySemaphore(renderer->device, renderer->renderFinishedSemaphores[i],
                       NULL);
    vkDestroySemaphore(renderer->device, renderer->imageAvailableSemaphores[i],
                       NULL);
    vkDestroyFence(renderer->device, renderer->inFlightFences[i], NULL);
  }

  free(renderer->imageAvailableSemaphores);
  free(renderer->renderFinishedSemaphores);
  free(renderer->inFlightFences);

  vkDestroyBuffer(renderer->device, renderer->indexBuffer, NULL);
  vkFreeMemory(renderer->device, renderer->indexBufferMemory, NULL);

  vkDestroyBuffer(renderer->device, renderer->vertexBuffer, NULL);
  vkFreeMemory(renderer->device, renderer->vertexBufferMemory, NULL);

  free(renderer->commandBuffers);

  vkDestroyCommandPool(renderer->device, renderer->commandPool, NULL);

  for (uint32_t i = 0; i < renderer->swapChainImageCount; i++) {
    vkDestroyFramebuffer(renderer->device, renderer->swapChainFramebuffers[i],
                         NULL);
  }
  free(renderer->swapChainFramebuffers);

  vkDestroyPipeline(renderer->device, renderer->graphicsPipeline, NULL);
  vkDestroyPipelineLayout(renderer->device, renderer->pipelineLayout, NULL);
  vkDestroyRenderPass(renderer->device, renderer->renderPass, NULL);

  for (uint32_t i = 0; i < renderer->swapChainImageCount; i++) {
    vkDestroyImageView(renderer->device, renderer->swapChainImageViews[i],
                       NULL);
  }
  free(renderer->swapChainImageViews);

  vkDestroySwapchainKHR(renderer->device, renderer->swapChain, NULL);
  free(renderer->swapChainImages);

  vkDestroyDevice(renderer->device, NULL);

  if (enableValidationLayers) {
    DestroyDebugUtilsMessengerEXT(renderer->instance, renderer->debugMessenger,
                                  NULL);
  }

  vkDestroySurfaceKHR(renderer->instance, renderer->surface, NULL);
  vkDestroyInstance(renderer->instance, NULL);
}
