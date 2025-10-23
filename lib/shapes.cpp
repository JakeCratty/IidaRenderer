#include "shapes.hpp"
#include "../IidaRenderer.h"

const float Shapes::triangleVertices[6] = {
	-0.5f, 0.5f,
	 0.5f, 0.5f,
	 0.0f, -0.5f
};

const int Shapes::triangleIndices[3] = {
	0, 1, 2
};

const float Shapes::rectangleVertices[8] = {
	-0.5f, -0.5f,
	 0.5f, -0.5f,
	 0.5f,  0.5f,
	-0.5f,  0.5f,
};

const int Shapes::rectangleIndices[6] = {
	0, 1, 2,
	2, 3, 0
};

void Shapes::triangle(float x, float y, float width, float height) {
	// Draw a rectangle using OpenGL
	Shapes::ShapeData triangle;
	triangle = {
		Shapes::ShapeType::TRIANGLE,
		0,
		std::span(Shapes::triangleVertices),
		std::span(Shapes::triangleIndices),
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
	Shapes::ShapeData rectangle;
	rectangle = {
		Shapes::ShapeType::RECTANGLE,
		0,
		std::span(Shapes::rectangleVertices),
		std::span(Shapes::rectangleIndices),
		{ x, y },
		0.0f,
		{ width, height },
		IidaRenderer::fillColor,
		IidaRenderer::strokeColor
	};
	IidaRenderer::schedule(rectangle);
}

void Shapes::ellipse(float x, float y, float radiusX, float radiusY) {
	
}