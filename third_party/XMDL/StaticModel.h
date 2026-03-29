#pragma once

#ifndef STATICMODEL_H
#define STATICMODEL_H

#include <unordered_map>
#include "Material.h"
#include "StaticMesh.h"

struct StaticModel {
	unsigned int MatCount;
	StaticMesh mesh;

	std::unordered_map<uint32_t, std::string> indexToMaterial;
	std::unordered_map<std::string, ID3D11ShaderResourceView*> matNameToTexturesSRV;
};

#endif