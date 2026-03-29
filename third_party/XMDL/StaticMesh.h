#pragma once

#ifndef STATICMESH_H
#define STATICMESH_H

#include "Vertex.h"

struct StaticMesh {
	unsigned int vertexCount;
	unsigned int indexCount;
	unsigned int vertexGroupCount;

	std::vector<VertexGroup> vertexGroups;
	std::vector<uint32_t> indices;
};

#endif
