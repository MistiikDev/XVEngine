#pragma once
#ifndef OBJIMPORTER_H
#define OBJIMPORTER_H

#include <filesystem>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>


#include "ReadWrite.h"

#include "Vector.h"
#include "XTEX.h"
#include "XMDL.h"
#include "Vertex.h"
#include "Material.h"

struct OBJImportOptions {

};

struct ObjResult {
	unsigned int vertexCount;
	unsigned int indexCount;

	std::vector<VertexGroup> vertices;
	std::vector<uint32_t > indices;

	std::unordered_map<uint32_t , std::string> indexToMaterial;
	/*
		Starting index 00: -> Material "YoshiEye"
		Starting index 45: -> Material "YoshiBody",
		...

		create subsets of the mesh to texture unique verticies
	*/ 
};

struct MtlResult {
	std::vector<Material> materials;
};

class OBJImporter
{
public:
	static void LoadOBJ(
		std::string& sourceModelName, 
		std::string& inDir, 
		std::string& outDir,
		std::vector<std::string>& textures, 
		OBJImportOptions* options
	);

private:
	static ObjResult ProcessOBJ(std::string& obj_ref);
	static MtlResult ProcessMTL(std::string& mtl_ref, std::string& targetXTexDir, std::vector<std::string>&);
	static void SerializeObjResult(
		std::string& outModelName, 
		std::string& outDir, 
		ObjResult& obj_res, 
		MtlResult& mtl_result
	);
};
#endif