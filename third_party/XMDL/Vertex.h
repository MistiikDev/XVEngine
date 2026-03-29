#pragma once

#include <vector>
#include "Vector.h"

struct Vertex {
	Vector3 Position;
	Vector3 Normal;

	Vector2 UV;

	bool operator==(const Vertex& other) const {
		return Position.x == other.Position.x && Position.y == other.Position.y && Position.z == other.Position.z
			&& Normal.x == other.Normal.x && Normal.y == other.Normal.y && Normal.z == other.Normal.z
			&& UV.x == other.UV.x && UV.y == other.UV.y;
	}

	size_t operator()(const Vertex& v) const {
		size_t p = std::hash<float>{}(v.Position.x) ^ (std::hash<float>{}(v.Position.y) << 1) ^ (std::hash<float>{}(v.Position.z) << 2);
		size_t n = std::hash<float>{}(v.Normal.x) ^ (std::hash<float>{}(v.Normal.y) << 1) ^ (std::hash<float>{}(v.Normal.z) << 2);;
		size_t t = std::hash<float>{}(v.UV.x) ^ (std::hash<float>{}(v.UV.y) << 1);

		return p ^ n ^ t;
	};
};

struct VertexGroup {
	unsigned int Offset;
	unsigned int Count; // Number of vertices
	unsigned int IndexCount; // How many indices are set for this group;

	std::vector<Vertex> vertices;
};