#pragma once

struct xmat_header {
	unsigned int Signature = 0x33;
	unsigned int Version = 1;
	unsigned int Id;

	char name[128];

	float baseColor[3] = {};
	float diffuseColor[3] = {};
	float specularColor[3] = {};

	float highlight = 1;
	float density = 1;

	char mainTexture[512];
};