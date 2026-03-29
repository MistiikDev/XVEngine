#pragma once

#ifndef MATERIAL_H
#define MATERIAL_H

#include <string>
#include <memory>
#include <atomic>
#include "Texture.h"

using namespace std;

class Material {
public:
	Material() :
		id(Material::sNextId.fetch_add(1, std::memory_order_relaxed)),
		baseColor{ 0.f, 0.f, 0.f },
		diffuseColor{ 0.f, 0.f, 0.f },
		specularColor{ 0.f, 0.f, 0.f },

		highlight(1),
		density(1),
		name("INIT_MAT")
	{
	};

	float baseColor[3] = {};
	float diffuseColor[3] = {};
	float specularColor[3] = {};

	float highlight = 1;
	float density = 1;

	char name[128];
	char mainTexture[256];

	const uint32_t  getId() const { return id; }

private:
	uint32_t  id;
	static std::atomic<uint32_t > sNextId;
};

#endif