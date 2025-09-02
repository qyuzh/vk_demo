# Vulkan Red Circle Demo

A simple C application that renders an animated red circle using Vulkan API. The circle's radius changes smoothly every second, creating a pulsing animation effect.

## Prerequisites

Before building this project, make sure you have the following installed:

### Ubuntu/Debian

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config
sudo apt install libglfw3-dev
sudo apt install vulkan-tools libvulkan-dev vulkan-validationlayers vulkan-utility-libraries-dev spirv-tools glslc
```

### Fedora/CentOS/RHEL

```bash
sudo dnf install gcc gcc-c++ cmake pkg-config
sudo dnf install glfw-devel
sudo dnf install vulkan-tools vulkan-devel vulkan-validation-layers-devel spirv-tools glslc
```

### Arch Linux

```bash
sudo pacman -S base-devel cmake pkg-config
sudo pacman -S glfw-wayland  # or glfw-x11 for X11
sudo pacman -S vulkan-tools vulkan-headers vulkan-validation-layers spirv-tools shaderc
```

## Building

### Quick Start (Recommended)

Use the provided build script for automatic building:

```bash
./build.sh
```

### Manual Building

1. Navigate to the project directory:

   ```bash
   cd /home/qyuzh/workspace/vk_demo
   ```

2. Create and enter the build directory:

   ```bash
   mkdir -p build
   cd build
   ```

3. Configure the project with CMake:

   ```bash
   cmake ..
   ```

4. Build the project:

   ```bash
   make
   ```

## Running

### Quick Start (Recommended)

Use the provided run script:

```bash
./run.sh
```

### Manual Running

After successful compilation, run the application:

```bash
cd build
./VulkanCircle
```

## What it does

- Creates a Vulkan instance with validation layers (in debug mode)
- Sets up a window using GLFW
- Initializes Vulkan graphics pipeline
- Renders an animated red circle made of triangles
- **Animates the circle radius** - smoothly changes size every second using a sine wave
- Updates vertex buffer in real-time for smooth animation
- Handles basic window events and resizing

## Project Structure

```text
vk_demo/
├── CMakeLists.txt          # Build configuration
├── README.md              # This file
├── .gitignore             # Git ignore file  
├── build.sh               # Automated build script
├── run.sh                 # Quick run script
├── src/
│   ├── main.c             # Application entry point
│   ├── vulkan_renderer.c  # Vulkan rendering implementation
│   └── vulkan_renderer.h  # Header declarations
├── shaders/
│   ├── circle.vert        # Vertex shader
│   └── circle.frag        # Fragment shader (renders red color)
└── build/                 # Build directory (created during build)
    ├── VulkanCircle       # The executable
    ├── *.spv              # Compiled SPIR-V shaders
    └── ...                # CMake generated files
```

## Troubleshooting

### Common Issues

1. **Vulkan driver not found**: Make sure you have proper GPU drivers installed with Vulkan support.

2. **Validation layers not found**: Install vulkan-validationlayers package for your distribution.

3. **GLFW not found**: Install libglfw3-dev (Ubuntu/Debian) or glfw-devel (Fedora/CentOS).

4. **Shader compilation failed**: Make sure spirv-tools and glslc are installed.

5. **Permission denied when running**: Make sure the scripts are executable:

   ```bash
   chmod +x build.sh run.sh
   ```

### Verification

Check if Vulkan is working properly:

```bash
vulkaninfo --summary
```

This should display information about your Vulkan installation and available devices.

## Controls

- Close the window or press Alt+F4 to exit
- The window can be resized

## Features

- **Hardware-accelerated Vulkan rendering** - Uses your GPU for optimal performance
- **Validation layers for debugging** - Detailed error reporting during development
- **Proper resource cleanup** - No memory leaks, clean shutdown
- **Cross-platform compatibility** - Works on Linux, Windows, and macOS
- **Modern C code with Vulkan 1.0 API** - Clean, well-documented implementation
- **Automated build system** - CMake with automatic shader compilation
- **Circle geometry generation** - Mathematical circle creation with 64 segments for smoothness

## Technical Details

### Rendering Approach

- The circle is rendered as a triangle fan with 64 segments
- Uses indexed drawing for efficient GPU memory usage
- Vertex data is uploaded to GPU using staging buffers
- Fragment shader outputs solid red color (RGB: 1.0, 0.0, 0.0)

### Animation System

- **Real-time radius animation**: Circle radius changes smoothly every second
- **Sine wave interpolation**: Uses mathematical sine function for smooth transitions
- **Dynamic vertex buffer updates**: Recreates and uploads vertex data each animation frame
- **Time-based animation**: Uses GLFW timer for consistent animation timing
- **Configurable range**: Radius animates between 0.1 and 0.8 (configurable via constants)
- **GPU synchronization**: Ensures proper synchronization when updating vertex buffers

### Vulkan Features Used

- Instance creation with validation layers
- Physical device selection (prefers discrete GPU)
- Logical device and queue creation
- Swapchain management for presentation
- Graphics pipeline with vertex/fragment shaders
- Command buffer recording and submission
- Synchronization with semaphores and fences
- Memory allocation and buffer management

### Performance

- Runs at monitor refresh rate (typically 60 FPS)
- Minimal CPU usage after initialization
- Hardware-accelerated rendering on GPU

## Development

### Building from Source

The project uses CMake and includes all necessary build scripts. The build process automatically:

- Compiles C source code with appropriate flags
- Compiles GLSL shaders to SPIR-V bytecode using glslc
- Links against Vulkan and GLFW libraries
- Creates the executable in the build directory

### Extending the Project

This project serves as a foundation for more complex Vulkan applications. You can extend it by:

- Adding more geometric shapes
- Implementing animation and movement
- Adding texture mapping
- Implementing 3D transformations
- Adding user input handling
- Creating multiple render passes

## System Requirements

- **OS**: Linux (primary), Windows, macOS
- **GPU**: Any GPU with Vulkan 1.0+ support
- **RAM**: Minimum 2GB (for development tools and compilation)
- **Vulkan**: Version 1.0 or higher
- **OpenGL**: Not required (pure Vulkan implementation)

## License

This project is provided as-is for educational and demonstration purposes.
