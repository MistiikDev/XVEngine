#pragma once

#define XTEX_VERSION 5

struct xtex_header {
	unsigned int Signature = 0x22;
	unsigned int Version = XTEX_VERSION;
	unsigned int Id;

	char name[128];

	unsigned int Width;
	unsigned int Height;
	unsigned int Channels;

	unsigned int ByteSize;
};