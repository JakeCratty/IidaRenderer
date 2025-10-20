#include "IidaRenderer.h"
#include "lib/shader_utils.hpp"
#include "lib/MathUtils.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdlib>

// Initialize static members
GLFWwindow* IidaRenderer::window = nullptr;
int IidaRenderer::canvasWidth = 800;
int IidaRenderer::canvasHeight = 600;
float IidaRenderer::bgColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Default black background (normalized)
GLuint IidaRenderer::vao = 0;
GLuint IidaRenderer::vbo = 0;
GLuint IidaRenderer::shaderProgram = 0;
std::vector<Shapes::DrawCommand> IidaRenderer::drawQueue;
IidaRenderer::Color IidaRenderer::fillColor = { 255, 255, 255, 255 };   // Default white fill
IidaRenderer::Color IidaRenderer::strokeColor = { 0, 0, 0, 255 };       // Default black stroke
        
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

	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

	glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    IidaRenderer::canvasWidth = width;
    IidaRenderer::canvasHeight = height;
	//IidaRenderer::aspectRatio = static_cast<float>(width) / static_cast<float>(height);

}

void IidaRenderer::draw(std::function<void()> drawCallback) {
    if (!window) {
        std::cerr << "Window not initialized. Call setup() first.\n";
        return;
    }

    // Create orthographic projection matrix
    // Maps pixel coordinates [0, width] x [0, height] to NDC [-1, 1] x [-1, 1]
    Math::Mat3 projection = Math::ortho(static_cast<float>(canvasWidth), static_cast<float>(canvasHeight));
    
    std::cout << "Canvas size: " << canvasWidth << "x" << canvasHeight << "\n";
    std::cout << "Projection matrix:\n";
    for(int i = 0; i < 9; i++) {
        std::cout << projection.m[i] << " ";
        if((i+1) % 3 == 0) std::cout << "\n";
    }

    while (!glfwWindowShouldClose(window)) {
        // Clear the screen with background color
        glClearColor(bgColor[0], bgColor[1], bgColor[2], bgColor[3]);
        glClear(GL_COLOR_BUFFER_BIT);

        // Use the shader program
        if (shaderProgram != 0) {
            glUseProgram(shaderProgram);
        }

        // Call user's draw function if provided
        if (drawCallback != nullptr) {
            drawCallback();
        }

        std::cout << "\rDraw queue size: " << drawQueue.size();

        glBindVertexArray(vao);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
        for(auto& shape : drawQueue) {
			// Get uniform location and upload matrix
            GLint mvpLoc = glGetUniformLocation(shaderProgram, "u_mvp");
            GLint typeLoc = glGetUniformLocation(shaderProgram, "type");
			GLint fillColorLoc = glGetUniformLocation(shaderProgram, "fillColor");
            GLint strokeColorLoc = glGetUniformLocation(shaderProgram, "strokeColor");

            // Combine model transformations with projection
            Math::Mat3 shape_model = Math::translate(shape.position) * Math::rotate(shape.rotation) * Math::scale(shape.scale);
			Math::Mat3 shape_mvp = projection * shape_model;

            Math::Vec2 outlineScale = { shape.scale.x + 5.0f, shape.scale.y + 5.0f };
			Math::Mat3 outline_model = Math::translate(shape.position) * Math::rotate(shape.rotation) * Math::scale(outlineScale);
            Math::Mat3 outline_mvp = projection * outline_model;

            // Upload vertex data to GPU on the VBO
            glBufferData(GL_ARRAY_BUFFER, shape.vertices.size() * sizeof(float), shape.vertices.data(), GL_STREAM_DRAW);

			// Set fill and stroke colors
            if(fillColorLoc != -1) {
                glUniform4f(fillColorLoc, shape.fillColor.r / 255.0f, shape.fillColor.g / 255.0f, shape.fillColor.b / 255.0f, shape.fillColor.a / 255.0f);
			}
            if(strokeColorLoc != -1) {
                glUniform4f(strokeColorLoc, shape.strokeColor.r / 255.0f, shape.strokeColor.g / 255.0f, shape.strokeColor.b / 255.0f, shape.strokeColor.a / 255.0f);
			}

			if (mvpLoc != -1) {
				glUniformMatrix3fv(mvpLoc, 1, GL_FALSE, outline_mvp.m);
			}
            if (typeLoc != -1) {
                glUniform1i(typeLoc, IidaRenderer::DrawType::OUTLINE);
            }

            //draw the outline in the VBO
            glDrawArrays(GL_TRIANGLES, 0, shape.vertices.size() / 2);

            if (mvpLoc != -1) {
                glUniformMatrix3fv(mvpLoc, 1, GL_FALSE, shape_mvp.m);
            }
            if (typeLoc != -1) {
                glUniform1i(typeLoc, IidaRenderer::DrawType::SHAPE);
            }
            glDrawArrays(GL_TRIANGLES, 0, shape.vertices.size() / 2);

			
            //instance for drawing outlines
            //glDrawArraysInstanced(GL_TRIANGLES, 0, shape.vertices.size() / 2, 2);
        }
		glBindVertexArray(0);
		
		// Clear draw queue for next frame
		drawQueue.clear();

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
}   

void IidaRenderer::schedule(const Shapes::DrawCommand& shape) {
    // Implementation for scheduling draw commands
    drawQueue.push_back(shape);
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

float pos = 0;
float xpositions[20000];
float ypositions[20000];
float sizes[20000];
float speeds[20000];
IidaRenderer::Color colors[20000];
void test_draw() {
    for (int i = 0; i < 20000; i++) {
        //rectangle with random x andy position
        IidaRenderer::fill(colors[i]);
        Shapes::rect(xpositions[i], ypositions[i], sizes[i], sizes[i]);
		xpositions[i] += speeds[i];
        if (xpositions[i] > IidaRenderer::canvasWidth + sizes[i]/2.0) {
            xpositions[i] = -sizes[i]/2;
        }
		ypositions[i] += 0.5f;
        if (ypositions[i] > IidaRenderer::canvasHeight + sizes[i]/2.0) {
            ypositions[i] = -sizes[i] / 2;
		}
    }
}

int main() {
    IidaRenderer::background(100, 149, 237, 255); // Cornflower blue
    IidaRenderer::setup(720, 1280, "Canvas");

    for(int i = 0; i < 20000; i++) {
		int size = static_cast<int>((rand() % 20) + 2);
        xpositions[i] = static_cast<float>(rand() % (IidaRenderer::canvasWidth)-800)+400.0;
		ypositions[i] = static_cast<float>(rand() % (IidaRenderer::canvasHeight)-800)+400.0;
		sizes[i] = size;
        speeds[i] = static_cast<float>((rand() % 5) + 1);
		colors[i] = { rand() % 256, rand() % 256, rand() % 256, 255 };
	}
    // Start the render loop with the draw callback
    IidaRenderer::draw(test_draw);
    
    return 0;
}