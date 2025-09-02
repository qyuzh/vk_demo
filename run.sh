#!/bin/bash

# Run script for Vulkan Circle Demo

# Build first if needed
if [ ! -f "build/VulkanCircle" ]; then
    echo "Executable not found. Building first..."
    ./build.sh
fi

# Navigate to build directory and run
cd build
echo "Running Vulkan Circle Demo..."
./VulkanCircle
