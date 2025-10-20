# IidaRenderer

A lightweight 2D graphics rendering library built with modern C++20, OpenGL 4.6, and GLFW. IidaRenderer provides a simple, Processing-inspired API for creating interactive graphics applications.

## Features

- ?? **Simple Drawing API** - Easy-to-use functions for drawing shapes (rectangles, triangles)
- ??? **Canvas-based Rendering** - Familiar coordinate system with pixel-based positioning
- ?? **2D Transformations** - Built-in support for translation, rotation, and scaling
- ?? **Fill & Stroke Control** - Customizable colors for shape fills and outlines
- ? **High Performance** - Efficient batch rendering with OpenGL 4.6 Core Profile
- ?? **Modern C++20** - Clean, type-safe API using modern C++ features

## Prerequisites

- **CMake** 3.8 or higher
- **C++20** compatible compiler (MSVC, GCC, or Clang)
- **vcpkg** (for dependency management)
- **Git** (for cloning)

## Dependencies

The following libraries are automatically managed via vcpkg:

- [GLFW3](https://www.glfw.org/) - Window and input management
- [GLAD](https://github.com/Dav1dde/glad) - OpenGL function loader

## Building the Project

### 1. Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/IidaRenderer.git
cd IidaRenderer
```

### 2. Configure with CMake

```bash
cmake --preset=default
```

Or if using vcpkg manually:

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[path to vcpkg]/scripts/buildsystems/vcpkg.cmake
```

### 3. Build

```bash
cmake --build build --config Release
```

## Quick Start

Here's a simple example that draws animated rectangles:

```cpp
#include "IidaRenderer.h"
#include "lib/shapes.hpp"

void draw() {
    // Set fill color (R, G, B, A)
    IidaRenderer::fill(255, 100, 100, 255);
    
    // Draw a rectangle at (100, 100) with size 50x50
    Shapes::rect(100, 100, 50, 50);
    
    // Set stroke color for outline
    IidaRenderer::stroke(0, 0, 0, 255);
    
    // Draw another shape
    Shapes::triangle(200, 200, 60, 80);
}

int main() {
    // Set background color
    IidaRenderer::background(100, 149, 237, 255); // Cornflower blue
    
    // Initialize canvas: width, height, title
    IidaRenderer::setup(800, 600, "My Canvas");
    
    // Start render loop with draw callback
    IidaRenderer::draw(draw);
    
    return 0;
}
```

## API Reference

### Initialization

#### `IidaRenderer::setup(int width, int height, const std::string& title)`
Initialize the rendering window with specified dimensions and title.

**Example:**
```cpp
IidaRenderer::setup(1280, 720, "My Application");
```

### Color Control

#### `IidaRenderer::background(int r, int g, int b, int a = 255)`
Set the background color of the canvas.

#### `IidaRenderer::fill(int r, int g, int b, int a)`
Set the fill color for subsequent shapes.

#### `IidaRenderer::stroke(int r, int g, int b, int a)`
Set the stroke (outline) color for subsequent shapes.

**Example:**
```cpp
IidaRenderer::background(255, 255, 255, 255);  // White background
IidaRenderer::fill(255, 0, 0, 255);            // Red fill
IidaRenderer::stroke(0, 0, 0, 255);            // Black stroke
```

### Drawing Shapes

#### `Shapes::rect(float x, float y, float width, float height)`
Draw a rectangle at the specified position and size.

#### `Shapes::triangle(float x, float y, float width, float height)`
Draw a triangle at the specified position and size.

**Example:**
```cpp
Shapes::rect(100, 100, 200, 150);      // Rectangle
Shapes::triangle(400, 300, 100, 100);  // Triangle
```

### Render Loop

#### `IidaRenderer::draw(std::function<void()> drawCallback)`
Start the main render loop. Provide a callback function that will be called every frame.

**Example:**
```cpp
void myDrawFunction() {
    // Your drawing code here
}

IidaRenderer::draw(myDrawFunction);
```

### Cleanup

#### `IidaRenderer::shutdown()`
Clean up resources and close the window (called automatically at the end of the render loop).

## Project Structure

```
IidaRenderer/
??? IidaRenderer.h          # Main renderer class header
??? IidaRenderer.cpp        # Main renderer implementation
??? lib/
?   ??? shapes.hpp          # Shape drawing functions
?   ??? shapes.cpp          # Shape implementations
?   ??? MathUtils.hpp       # 2D math utilities (matrices, vectors)
?   ??? MathUtils.cpp       # Math implementations
?   ??? shader_utils.hpp    # Shader loading utilities
?   ??? shader_utils.cpp    # Shader implementations
??? shaders/
?   ??? shader.vert         # Vertex shader (GLSL 4.6)
?   ??? shader.frag         # Fragment shader (GLSL 4.6)
??? CMakeLists.txt          # CMake build configuration
??? vcpkg.json              # Dependency manifest
??? .gitignore              # Git ignore rules
??? README.md               # This file
```

## Architecture

### Rendering Pipeline

1. **Setup Phase**: Initialize GLFW window and OpenGL context
2. **Shader Loading**: Compile and link vertex and fragment shaders
3. **Draw Queue**: Shapes are scheduled in a queue during the draw callback
4. **Batch Rendering**: All shapes are rendered in a single pass with instancing
5. **Frame Swap**: Present the rendered frame and handle input

### Coordinate System

IidaRenderer uses a **pixel-based coordinate system**:
- Origin (0, 0) is at the **top-left** corner
- X-axis increases to the right
- Y-axis increases downward
- Canvas dimensions are in pixels

### Transformations

Each shape supports:
- **Translation**: Position in canvas space
- **Rotation**: Angle in radians
- **Scale**: Size multipliers

These are handled automatically by the rendering system using 3x3 transformation matrices.

## Performance

IidaRenderer is designed for high-performance 2D rendering:

- ? **Batch Rendering**: All shapes are drawn in a single draw call
- ? **GPU-Accelerated**: All transformations computed on GPU via shaders
- ? **Efficient Memory**: Stream vertex data per frame (no redundant copies)
- ? **Modern OpenGL**: Uses Core Profile 4.6 with VAO/VBO architecture

**Example Performance**: The included test renders **20,000 animated rectangles** at 60 FPS.

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

### Development Guidelines

- Follow C++20 best practices
- Use meaningful variable and function names
- Document public APIs with Doxygen-style comments
- Test your changes with various shapes and transformations

## Roadmap

- [ ] Add more shapes (circles, ellipses, polygons, lines)
- [ ] Texture support
- [ ] Text rendering
- [ ] Input handling utilities (mouse, keyboard)
- [ ] Camera/viewport transformations
- [ ] Shape grouping and hierarchies
- [ ] Animation utilities
- [ ] Export rendered frames (screenshots, video)

## License

This project is open source. Please add a license file (MIT, GPL, etc.) before distribution.

## Acknowledgments

- Inspired by [Processing](https://processing.org/) - A flexible software sketchbook
- Uses [GLFW](https://www.glfw.org/) for window management
- Uses [GLAD](https://github.com/Dav1dde/glad) for OpenGL loading

## Author

Created by Jake (GitHub: YOUR_USERNAME)

---

**Questions or Issues?** Please open an issue on the GitHub repository.
