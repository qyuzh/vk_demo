# VS Code Configuration Guide

This document explains the VS Code configuration for the Vulkan Circle project.

## Configured Features

### IntelliSense and Code Navigation

- **File**: `.vscode/c_cpp_properties.json`
- **Features**:
  - Auto-completion for Vulkan and GLFW functions
  - Go to definition (F12)
  - Go to declaration (Ctrl+F12)
  - Find all references (Shift+F12)
  - Hover information for functions and types
  - Error squiggles for syntax and semantic errors

### Build Tasks

- **File**: `.vscode/tasks.json`
- **Available Tasks** (Ctrl+Shift+P → "Tasks: Run Task"):
  - `Build Vulkan Circle` - Builds the entire project
  - `Run Vulkan Circle` - Builds and runs the application
  - `Clean Build` - Removes the build directory
  - `Configure CMake` - Runs CMake configuration
  - `Compile Shaders` - Compiles GLSL shaders to SPIR-V

### Debug Configuration

- **File**: `.vscode/launch.json`
- **Available Configurations** (F5 or Ctrl+Shift+D):
  - `Debug Vulkan Circle` - Debug with GDB
  - `Run Vulkan Circle (No Debug)` - Run without debugging

### Project Settings

- **File**: `.vscode/settings.json`
- **Features**:
  - GLSL syntax highlighting for shader files
  - Excludes build artifacts from search and file explorer
  - Configures CMake integration

## Keyboard Shortcuts

| Action | Shortcut | Description |
|--------|----------|-------------|
| Build | Ctrl+Shift+B | Build the project |
| Run | F5 | Run with debugging |
| Debug | Ctrl+F5 | Run without debugging |
| Go to Definition | F12 | Navigate to function/variable definition |
| Find References | Shift+F12 | Find all usages |
| Quick Open | Ctrl+P | Quick file navigation |
| Command Palette | Ctrl+Shift+P | Access all VS Code commands |

## Recommended Extensions

The following extensions will be recommended when you open the project:

- **C/C++** - Microsoft's C/C++ extension
- **CMake Tools** - CMake integration
- **CMake** - CMake language support
- **Shader languages support** - GLSL syntax highlighting
- **C/C++ Extension Pack** - Complete C++ development pack
- **Hex Editor** - View binary files (.spv shaders)

## Usage Tips

1. **Building**: Use Ctrl+Shift+B to build quickly
2. **Running**: Use F5 to run with debugging, Ctrl+F5 without
3. **Navigation**: Use F12 to jump to function definitions
4. **IntelliSense**: Type function names to see autocomplete suggestions
5. **Problems**: Check the Problems panel (Ctrl+Shift+M) for errors
6. **Terminal**: Use Ctrl+` to open integrated terminal

## Troubleshooting

### IntelliSense Not Working

1. Make sure the C/C++ extension is installed
2. Check that `compile_commands.json` exists in the build directory
3. Try reloading VS Code window (Ctrl+Shift+P → "Developer: Reload Window")

### Build Tasks Not Found

1. Make sure you're in the workspace root directory
2. Check that `.vscode/tasks.json` exists
3. Use Ctrl+Shift+P → "Tasks: Configure Task" to verify

### Debugging Issues

1. Install GDB: `sudo apt install gdb`
2. Make sure the executable exists in the build directory
3. Check the launch configuration in `.vscode/launch.json`
