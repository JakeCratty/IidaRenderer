#include "shapes.hpp"
#include "../IidaRenderer.h"


const static float triangleVertices[] = {
-0.5f, 0.5f,
 0.5f, 0.5f,
 0.0f,  -0.5f
};

const static float rectangleVertices[] = {
	-0.5f, -0.5f,
	 0.5f, -0.5f,
	 0.5f,  0.5f,
	 0.5f,  0.5f,
	-0.5f,  0.5f,
	-0.5f, -0.5f
};

void Shapes::triangle(float x, float y, float width, float height) {
	// Draw a rectangle using OpenGL
	Shapes::DrawCommand triangle;
	triangle = {
		Shapes::ShapeType::TRIANGLE,
		std::span(triangleVertices),
		{ x, y },
		0.0f,
		{ width, height },
		IidaRenderer::fillColor,
		IidaRenderer::strokeColor
	};
	IidaRenderer::schedule(triangle);
}

void Shapes::rect(float x, float y, float width, float height) {
	// Draw a rectangle using OpenGL
	Shapes::DrawCommand rectangle;
	rectangle = {
		Shapes::ShapeType::RECTANGLE,
		std::span(rectangleVertices),
		{ x, y },
		0.0f,
		{ width, height },
		IidaRenderer::fillColor,
		IidaRenderer::strokeColor
	};
	IidaRenderer::schedule(rectangle);
}