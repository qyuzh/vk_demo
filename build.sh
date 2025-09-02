#!/bin/bash

# Build script for Vulkan Circle Demo

set -e  # Exit on any error

echo "Building Vulkan Circle Demo..."

# Create build directory if it doesn't exist
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

# Build the project
echo "Building project..."
make

# Check if shaders were compiled automatically
if [ ! -f "circle.vert.spv" ] || [ ! -f "circle.frag.spv" ]; then
    echo "Compiling shaders manually..."
    glslc ../shaders/circle.vert -o circle.vert.spv
    glslc ../shaders/circle.frag -o circle.frag.spv
fi

echo "Build completed successfully!"
echo "To run the demo: cd build && ./VulkanCircle"
echo "Or use: ./run.sh"
