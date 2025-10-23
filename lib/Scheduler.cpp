#include "Scheduler.hpp"
#include "Shapes.hpp"

// Define static member
Scheduler::DrawQueue Scheduler::drawQueue;

void Scheduler::scheduleShape(Shapes::ShapeData shape) {
	//create a draw command with packed memory for optimal gpu memory transfer
	Scheduler::DrawCommand cmd = {
		{ shape.position.x, shape.position.y, shape.rotation, 0.0f },
		{ shape.scale.x, shape.scale.y, shape.renderType, 0.0f },
		shape.fillColor,
		shape.strokeColor
	};

	Shapes::ShapeType currentType = drawQueue.empty() ? 
		Shapes::ShapeType::NONE
		: drawQueue.getLastItem().type;
	if (shape.type == currentType) {
		drawQueue.getLastItem().addCmd(cmd);
	}
	else {
		Scheduler::InstanceItem newItem = {
			shape.type,
			shape.vertices,
			shape.indices,
			std::vector<DrawCommand>{ cmd }
		};
		drawQueue.addInstanceItem(newItem);
	}
}

void Scheduler::clear() {
	drawQueue.clear();
}

std::span<Scheduler::InstanceItem> Scheduler::getItems() {
	return drawQueue.getItems();
}
