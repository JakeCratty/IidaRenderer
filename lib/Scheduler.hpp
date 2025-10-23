#pragma once
#include "Shapes.hpp"
#include "MathUtils.hpp"
#include <vector>
#include <stdexcept>

class Scheduler
{

public:
	static void scheduleShape(Shapes::ShapeData shape);
		
	struct DrawCommand {
		Math::Vec4 positionAndRotation; //4 floats, 16 bytes
		Math::Vec4 scaleAndType; //2 floats + 1 float render type, 1 float padding, 16 bytes
		Shapes::Color fillColor; //4 ints, 16 bytes
		Shapes::Color strokeColor; //4 ints, 16 bytes
	}; //64 bytes total

	struct InstanceItem {
		Shapes::ShapeType type;
		std::span<const float> vertices;
		std::span<const int> indices;
		std::vector<DrawCommand> cmds;

		std::span<const float> getVertices() const {
			return vertices;
		}

		std::span<const int> getIndices() const {
			return indices;
		}

		size_t getVertexSize() const {
			return vertices.size() * sizeof(float);
		}

		size_t getIndexSize() const {
			return indices.size() * sizeof(int);
		}

		size_t getCmdSize() const {
			return cmds.size() * sizeof(DrawCommand);
		}

		void addCmd(const DrawCommand& cmd) {
			cmds.push_back(cmd);
		}
	};

	struct DrawQueue {

		std::vector<InstanceItem> items;

		void addInstanceItem(const InstanceItem& item) {
			items.push_back(item);
		}

		std::span<InstanceItem> getItems() {
			return items;
		}

		InstanceItem& getLastItem() {
			if (!items.empty()) {
				return items.back();
			}
			throw std::runtime_error("DrawQueue is empty");
		}

		bool empty() const {
			return items.empty();
		}

		void clear() {
			items.clear();
		}
	};

	static void clear();

	static std::span<InstanceItem> getItems();

private:
    static DrawQueue drawQueue;

};