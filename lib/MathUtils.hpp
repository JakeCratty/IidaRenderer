#pragma once

namespace Math{

	struct Vec2 { float x, y; };
	struct Vec4 { float x, y, z, w; };
	struct Mat3 {
		float m[9];
	};


	/**
		@brief Creates an identity matrix
	*/
	Mat3 identity();

	/**
		@brief Creates a translation matrix
		@param tx Translation in x direction
		@param ty Translation in y direction
	*/
	Mat3 translate(float tx, float ty);

	Mat3 translate(const Vec2& t);

	/**
		@brief Creates a rotation matrix
		@param radians Rotation angle in radians
	*/
	Mat3 rotate(float radians);

	/**
		@brief Creates a scaling matrix
		@param sx Scaling factor in x direction
		@param sy Scaling factor in y direction
	*/
	Mat3 scale(float sx, float sy);

	Mat3 scale(const Vec2& s);

	/**
		@brief Creates an orthographic projection matrix for 2D
		@param width Width of the viewport in pixels
		@param height Height of the viewport in pixels
		@note Maps pixel coordinates to NDC space (-1 to 1)
	*/
	Mat3 ortho(float width, float height);

	/**
		@brief Multiplies two 3x3 matrices
		@param a First matrix
		@param b Second matrix
	*/
	Mat3 multiply(const Mat3& a, const Mat3& b);

	/**
		@brief Operator overload for matrix multiplication
		@param a First matrix
		@param b Second matrix
		@return Result of a * b
	*/
	Mat3 operator*(const Mat3& a, const Mat3& b);

	/**
		@brief Transforms a 2D vector by a 3x3 matrix
		@param m Transformation matrix
		@param v Vector to transform
	*/
	Vec2 transform(const Mat3& m, const Vec2& v);
}