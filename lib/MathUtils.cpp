#include "MathUtils.hpp"
#include <cmath>

namespace Math {

	Mat3 identity() {
		// Column-major 3x3 identity matrix
		return Mat3{
			1.0f, 0.0f, 0.0f,  // Column 0
			0.0f, 1.0f, 0.0f,  // Column 1
			0.0f, 0.0f, 1.0f   // Column 2
		};
	}

	Mat3 translate(float tx, float ty) {
		// 2D translation matrix (column-major for GLSL)
		// Translates by (tx, ty) in 2D space
		return Mat3{
			1.0f, 0.0f, 0.0f,  // Column 0: x-axis (no change)
			0.0f, 1.0f, 0.0f,  // Column 1: y-axis (no change)
			tx,   ty,   1.0f   // Column 2: translation vector
		};
	}

	Mat3 translate(const Vec2& t) {
		return translate(t.x, t.y);
	}

	Mat3 rotate(float radians) {
		// 2D rotation matrix (column-major for GLSL)
		// Rotates counter-clockwise by 'radians' around the origin
		float c = cosf(radians);
		float s = sinf(radians);
		return Mat3{
			c,    s,    0.0f,  // Column 0: rotated x-axis
			-s,   c,    0.0f,  // Column 1: rotated y-axis
			0.0f, 0.0f, 1.0f   // Column 2: no translation
		};
	}

	Mat3 scale(float sx, float sy) {
		// 2D scale matrix (column-major for GLSL)
		// Scales by sx in x-direction, sy in y-direction
		return Mat3{
			sx,   0.0f, 0.0f,  // Column 0: scale x-axis
			0.0f, sy,   0.0f,  // Column 1: scale y-axis
			0.0f, 0.0f, 1.0f   // Column 2: homogeneous coordinate
		};
	}

	Mat3 scale(const Vec2& s) {
		return scale(s.x, s.y);
	}

	Mat3 ortho(float width, float height) {
		// Orthographic projection for pixel coordinates [0, width] x [0, height]
		// Maps to NDC space [-1, 1] x [-1, 1]
		// Note: Y-axis is flipped (0 at top, height at bottom)
		
		float left = 0.0f;
		float right = width;
		float bottom = height;  // Bottom is height (inverted Y)
		float top = 0.0f;       // Top is 0 (inverted Y)
		
		// Scale factors to map to NDC range [-1, 1]
		float sx = 2.0f / (right - left);
		float sy = 2.0f / (top - bottom);
		
		// Translation to center the viewport
		float tx = -(right + left) / (right - left);
		float ty = -(top + bottom) / (top - bottom);
		
		return Mat3{
			sx,   0.0f, 0.0f,  // Column 0: scale x-axis
			0.0f, sy,   0.0f,  // Column 1: scale y-axis (flipped)
			tx,   ty,   1.0f   // Column 2: translation
		};
	}

	Mat3 multiply(const Mat3& a, const Mat3& b) {
		// Matrix multiplication for column-major 3x3 matrices
		Mat3 result{};
		for (int col = 0; col < 3; ++col) {
			for (int row = 0; row < 3; ++row) {
				result.m[col * 3 + row] = 
					a.m[0 * 3 + row] * b.m[col * 3 + 0] +
					a.m[1 * 3 + row] * b.m[col * 3 + 1] +
					a.m[2 * 3 + row] * b.m[col * 3 + 2];
			}
		}
		return result;
	}

	Mat3 operator*(const Mat3& a, const Mat3& b) {
		return multiply(a, b);
	}

	Vec2 transform(const Mat3& m, const Vec2& v) {
		// Transform a 2D point by a 3x3 matrix (homogeneous coordinates)
		// Column-major access: column * 3 + row
		return Vec2{
			m.m[0 * 3 + 0] * v.x + m.m[1 * 3 + 0] * v.y + m.m[2 * 3 + 0],  // x'
			m.m[0 * 3 + 1] * v.x + m.m[1 * 3 + 1] * v.y + m.m[2 * 3 + 1]   // y'
		};
	}
}