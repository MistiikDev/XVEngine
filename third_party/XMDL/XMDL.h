#pragma once

#ifndef XMDL_H
#define XMDL_H

#include <vector>
#include <string>
#include <unordered_map>
#include <d3d11.h>

#include "Vertex.h"
#include "Material.h"
#include "ReadWrite.h"
#include "sysutil.h"

#include "StaticMesh.h"
#include "StaticModel.h"

#include "Xmat_header.h"
#include "Xmdl_header.h"

#include "XTEX.h"
#include "XMDL_API.h"

struct XMDLOptions {

};

class XMDL_API XMDL {
public:
	static std::string makeModel(
		std::string& outModelName,
		std::string& outDir,

		std::vector<VertexGroup> vertexGroups, 
		std::vector<uint32_t > indices,
		std::unordered_map<uint32_t , std::string> indexToMaterial,
		unsigned int vertexCount,
		unsigned int indexCount, 

		std::vector<Material> materials,

		XMDLOptions* options
	);

	static StaticModel readModelDX11(
		ID3D11Device* deviceContext,

		std::string& xMdlLocation,
		XMDLOptions* options
	);
};

#endif