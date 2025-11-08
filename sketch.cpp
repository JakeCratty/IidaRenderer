#pragma once
#include <iostream>
#include "IidaRenderer.h"
#include "lib/MathUtils.hpp"
#include <vector>


class Box {

public:
	Math::Vec2 position;
	Math::Vec2 direction;
	float speed;
	float size;
	Shapes::Color color;

};

std::vector<Box> boxes;
int numBoxes = 100000;

void draw() {
	for(Box & box : boxes) {
		IidaRenderer::fill(box.color);
		Shapes::rect(box.position.x, box.position.y, box.size, box.size);
		box.position.x += box.direction.x * box.speed;
		box.position.y += box.direction.y * box.speed;
		if(box.position.x > IidaRenderer::canvasWidth - box.size/2.0f || box.position.x < box.size / 2.0f) {
			box.direction.x *= -1;
			box.speed *= 2.00;
			if(box.speed > 5.0f) {
				box.speed = 5.0f;
			}
		}
		if(box.position.y > IidaRenderer::canvasHeight - box.size/2.0f || box.position.y < box.size / 2.0f) {
			box.direction.y *= -1;
			box.size /= 2.0f;
		}
	}
}

int main() {
	std::cout << "Test Script" << std::endl;

	boxes = std::vector<Box>();
	for(int i = 0; i < numBoxes; i++) {
		Box box = {
			.position = { static_cast<float>(rand() % 3440), static_cast<float>(rand() % 1440) },
			.direction = { static_cast<float>(rand()) / RAND_MAX * 2 - 1, static_cast<float>(rand()) / RAND_MAX * 2 - 1 },
			.speed = static_cast<float>((rand() % 50) + 50) / 100.0f,
			.size = static_cast<float>((rand() % 30) + 20),
			.color = { rand() % 256, rand() % 256, rand() % 256, 255 }
		};
		boxes.push_back(box);
	}
	IidaRenderer::noStroke();
	IidaRenderer::setup(3440, 1440, "Sketch Test");
	IidaRenderer::background(50, 50, 50, 255); // Dark gray
	IidaRenderer::draw(draw);
}