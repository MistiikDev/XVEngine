#pragma once

#define VERSION 6

struct xmdl_header {
	unsigned int Signature = 0x11;
	unsigned int Version = VERSION;
	unsigned int Id;

	char name[128];

	unsigned int IndexCount;
	unsigned int VertexCount;
	unsigned int MatCount;

	unsigned int VertexGroupCount;

	unsigned int VerticesSize;
	unsigned int IndexSize;
	unsigned int MaterialSize;

	unsigned int VertexGroupSize;
};