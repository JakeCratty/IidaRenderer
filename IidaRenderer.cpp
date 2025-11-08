#include "IidaRenderer.h"
#include "lib/Scheduler.hpp"
#include "lib/shader_utils.hpp"
#include "lib/MathUtils.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdlib>
#include <thread> // Required for std::this_thread
#include <chrono> // Required for std::chrono::duration

// Initialize static members
GLFWwindow* IidaRenderer::window = nullptr;
int IidaRenderer::canvasWidth = 800;
int IidaRenderer::canvasHeight = 600;
float IidaRenderer::bgColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Default black background (normalized)
GLuint IidaRenderer::vao = 0;
GLuint IidaRenderer::geometryVBO = 0;
GLuint IidaRenderer::instanceVBO = 0;
GLuint IidaRenderer::ebo = 0;
GLuint IidaRenderer::shaderProgram = 0;
IidaRenderer::Color IidaRenderer::fillColor = { 255, 255, 255, 255 };   // Default white fill
IidaRenderer::Color IidaRenderer::strokeColor = { 0, 0, 0, 255 };       // Default black stroke
int IidaRenderer::strokeWeightValue = 3;
int drawMode = 0; //0 - fill and stroke, 1 - fill only
void IidaRenderer::setup(int width, int height, const std::string& title) {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        return;
    }

    glViewport(0, 0, width, height);
    
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << "\n";

    // load shaders
    shaderProgram = ShaderUtils::loadShaderProgram("shaders/shader.vert", "shaders/shader.frag");
    if (shaderProgram == 0) {
        std::cerr << "Failed to load shader program\n";
        return;
    }

	//create and configure vertex array and buffer objects (VAO, VBO)
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	glGenBuffers(1, &geometryVBO);
	glGenBuffers(1, &instanceVBO);

	glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    glGenBuffers(1, &ebo);

    IidaRenderer::canvasWidth = width;
    IidaRenderer::canvasHeight = height;

    // Create orthographic projection matrix
    // Maps pixel coordinates [0, width] x [0, height] to NDC [-1, 1] x [-1, 1]
    Math::Mat3 projection = Math::ortho(static_cast<float>(canvasWidth), static_cast<float>(canvasHeight));
	glUseProgram(shaderProgram);
    GLint projLoc = glGetUniformLocation(shaderProgram, "uProjection");
	glUniformMatrix3fv(projLoc, 1, GL_FALSE, projection.m);

    // Reserve space for geometry (adjust size based on your needs)
    glBindBuffer(GL_ARRAY_BUFFER, geometryVBO);
    glBufferData(GL_ARRAY_BUFFER, 1024 * sizeof(float), nullptr, GL_STREAM_DRAW);

}

void IidaRenderer::draw(std::function<void()> drawCallback) {    
    // Use the shader program
    if (shaderProgram != 0) {
        glUseProgram(shaderProgram);
    }
    while (!glfwWindowShouldClose(window)) {
        // Clear the screen with background color
        glClearColor(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(vao);

        // Call user's draw function if provided
        if (drawCallback != nullptr) {
            drawCallback();
        }

        for(const Scheduler::InstanceItem& item : Scheduler::getItems()) {
            // Bind the appropriate buffers and draw the item
			glBindBuffer(GL_ARRAY_BUFFER, geometryVBO);
            glBufferData(GL_ARRAY_BUFFER, item.getVertexSize(), item.getVertices().data(), GL_STREAM_DRAW);
			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
			glEnableVertexAttribArray(0);
            glVertexAttribDivisor(0, 0);

            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, item.getIndexSize(), item.getIndices().data(), GL_STREAM_DRAW);

            //load all draw command data into the instance VBO
            glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
			glBufferData(GL_ARRAY_BUFFER, item.getCmdSize(), item.cmds.data(), GL_STREAM_DRAW);
        
			
			size_t strideLength = sizeof(Scheduler::DrawCommand);
			//attribute 1: positionAndRotation (vec4)
			glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, strideLength, (void*)0); // positionAndRotation
            glEnableVertexAttribArray(1);
			glVertexAttribDivisor(1, 1); // Advance per instance

			//attribute 2: scale (vec4)
            glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, strideLength, (void*)16); // scale
			glEnableVertexAttribArray(2);
			glVertexAttribDivisor(2, 1);

			//attribute 3: fillColor (ivec4)
			glVertexAttribIPointer(3, 4, GL_INT, strideLength, (void*)32); // fillColor
            glEnableVertexAttribArray(3);
            glVertexAttribDivisor(3, 1);

			//attribute 4: strokeColor (ivec4)
            glVertexAttribIPointer(4, 4, GL_INT, strideLength, (void*)48); // strokeColor
            glEnableVertexAttribArray(4);
			glVertexAttribDivisor(4, 1);

			int instanceCount = static_cast<int>(item.cmds.size());
			int indexCount = static_cast<int>(item.getIndices().size());
            glDrawElementsInstanced(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0, instanceCount);
        }   
		glBindVertexArray(0);
		
		Scheduler::clear();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    shutdown();
}

void IidaRenderer::fill(int r, int g, int b, int a) {
    fillColor = { r, g, b, a };
}

void IidaRenderer::fill(Color col) {
    fillColor = col;
}

void IidaRenderer::stroke(int r, int g, int b, int a) {
    strokeColor = { r, g, b, a };
    drawMode = 0;
}

void IidaRenderer::stroke(Color col) {
	stroke(col.a, col.g, col.b, col.a);
}

void IidaRenderer::strokeWeight(int weight) {
    strokeWeightValue = weight;
}

void IidaRenderer::schedule(const Shapes::ShapeData& shape) {
    if(drawMode == 0) { //draw the outline shape first
        Shapes::ShapeData outlineShape = shape;
        outlineShape.scale = { outlineShape.scale.x + IidaRenderer::strokeWeightValue,
            outlineShape.scale.y + IidaRenderer::strokeWeightValue };
        outlineShape.renderType = 1; // outline
        Scheduler::scheduleShape(outlineShape);
	}
	Scheduler::scheduleShape(shape);
}

void IidaRenderer::shutdown() {
    // Clean up shader program
    ShaderUtils::deleteShaderProgram(shaderProgram);
    shaderProgram = 0;

    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    glfwTerminate();
    std::cout << "GLFW terminated\n";
}

void IidaRenderer::background(int r, int g, int b, int a) {
    bgColor[0] = r / 255.0f;
    bgColor[1] = g / 255.0f;
    bgColor[2] = b / 255.0f;
    bgColor[3] = a / 255.0f;
}

void IidaRenderer::noStroke() {
    drawMode = 1;
}

const int shapeCount = 50;
float pos = 0;
float xpositions[shapeCount];
float ypositions[shapeCount];
float sizes[shapeCount];
float speeds[shapeCount];
IidaRenderer::Color colors[shapeCount];
void test_draw() {
    IidaRenderer::strokeWeight(15);
    IidaRenderer::noStroke();
    for (int i = 0; i < shapeCount; i++) {
        IidaRenderer::fill(colors[i]);
		Shapes::triangle(xpositions[i], ypositions[i], sizes[i], sizes[i]);
        ypositions[i] += speeds[i];
        if (ypositions[i] > IidaRenderer::canvasHeight + sizes[i]) {
            ypositions[i] = -sizes[i];
		}
		xpositions[i] += speeds[i] / 2.0f;
        if (xpositions[i] > IidaRenderer::canvasWidth + sizes[i]) {
            xpositions[i] = -sizes[i];
        }
    }
    
    for (int i = 0; i < shapeCount; i++) {
        IidaRenderer::fill(colors[i]);
        Shapes::rect(IidaRenderer::canvasWidth-xpositions[i], ypositions[i], sizes[i], sizes[i]);
    }
}

//int main() {
//    IidaRenderer::background(100, 149, 237, 255); // Cornflower blue
//    IidaRenderer::setup(2500, 1200, "Canvas");
//
//    for(int i = 0; i < shapeCount; i++) {
//		int size = static_cast<int>((rand() % 55) + 45);
//        xpositions[i] = static_cast<float>(rand() % (IidaRenderer::canvasWidth)-800)+400.0;
//		ypositions[i] = static_cast<float>(rand() % (IidaRenderer::canvasHeight)-800)+400.0;
//		sizes[i] = size;
//        speeds[i] = static_cast<float>((rand() % 2) + 1);
//		colors[i] = { rand() % 256, rand() % 256, rand() % 256, 255 };
//	}
//    // Start the render loop with the draw callback
//    IidaRenderer::draw(test_draw);
//    
//    return 0;
//}