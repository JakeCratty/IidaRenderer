#pragma once
#include <span>
#include "MathUtils.hpp"

class Shapes {

public:
	// Color structure used by both Shapes and IidaRenderer
	struct Color {
		int r, g, b, a;
	};

	/**
		@brief Enum representing different shape types
		Currently Supported Shapes:
			Rectangle
			Triangle
	*/
	enum class ShapeType {
		RECTANGLE,
		CIRCLE,
		TRIANGLE,
		LINE,
		NONE
	};

	/**
		@brief Structure representing a draw command for a shape
		Type: ShapeType - The type of shape to draw
		Vertices: std::span<const float> - The vertex data for the shape
		
		Use this struct to schedule shapes for drawing in with the IidaRenderer
		*/
	struct ShapeData {
		ShapeType type;
		int renderType; // 0 = fill, 1 = outline
		std::span<const float> vertices;
		std::span<const int> indices;
		Math::Vec2 position;
		float rotation;
		Math::Vec2 scale;
		Color fillColor;
		Color strokeColor;
	};

	// Predefined vertex and index data for basic shapes
	static const float triangleVertices[6];
	static const int triangleIndices[3];
	static const float rectangleVertices[8];
	static const int rectangleIndices[6];

	/**
		@brief Draws a triangle at specified position and size
	*/
	static void triangle(float x, float y, float width, float height);

	/**
		@brief Draws a rectangle at specified position and size
	*/
	static void rect(float x, float y, float width, float height);

	/**
		@brief Draws an ellipse at specified position and radii
	*/
	static void ellipse(float x, float y, float radiusX, float radiusY);
};