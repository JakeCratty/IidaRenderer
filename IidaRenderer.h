#pragma once
#include <string>
#include <functional>
#include <vector>
#include "lib/shapes.hpp"
#include "lib/Scheduler.hpp"

// Forward declarations
struct GLFWwindow;
typedef unsigned int GLuint;

/**
 * @brief Canvas rendering functionality
 *
 * This class provides functions for creating and managing
 * a rendering canvas for graphics operations.
 */
class IidaRenderer {

public:
    // Use Shapes::Color as our color type
    using Color = Shapes::Color;

    enum DrawType
    {
        SHAPE,
        OUTLINE
    };

    /**
     * @brief Initialize canvas with specified dimensions and title
     * @param width Canvas width in pixels
     * @param height Canvas height in pixels
     * @param title Window title
     * @note This function must be called before any other canvas operations
     */
    static void setup(int width, int height, const std::string& title);

    /**
     * @brief Sets the background color of the canvas
     * @param r Red component (0-255)
     * @param g Green component (0-255)
     * @param b Blue component (0-255)
     * @param a Alpha component (0-255), default is 255 (opaque)
     */
    static void background(int r, int g, int b, int a = 255);

    /**
     * @brief Runs the canvas rendering loop. User provides a callback for per-frame drawing.
     * @param drawCallback Function pointer to the drawing function (can be nullptr)
     * @note This function blocks until the window is closed
     */
    static void draw(std::function<void()> drawCallback);

    /**
     * @brief Schedules a shape to be drawn on the canvas
     * @param DrawCommand structure containing shape details
     */
    static void schedule(const Shapes::ShapeData& shape);

    /**
     * @brief Closes the canvas and cleans up resources
     */
    static void shutdown();

    static void fill(int r, int g, int b, int a);
    static void fill(Color col);

	static void stroke(int r, int g, int b, int a);
	static void stroke(Color col);

    static void noStroke();

    static void strokeWeight(int weight);

    static int canvasWidth;
    static int canvasHeight;
    static float aspectRatio;
    static Color fillColor;
	static Color strokeColor;
    static int strokeWeightValue;

private:
    static GLFWwindow* window;
    static float bgColor[4];
    static GLuint vao;
    static GLuint geometryVBO;
    static GLuint instanceVBO;
    static GLuint ebo;
    static GLuint shaderProgram;
};