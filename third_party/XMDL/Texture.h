#pragma once
#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include "stb_image.h"


class Texture {
public:
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;

	Texture(int w, int h, int c) {
		width = w;
		heigth = h;
		channels = c;

		channels = 4;

		raw_bytes = (uint8_t*)(malloc(w * h * c));
	}

	Texture(const char* source) {
		raw_bytes = stbi_load(source, &width, &heigth, &channels, 0);
		channels = 4;
	}

	Texture(std::string& source) {
		raw_bytes = stbi_load(source.c_str(), &width, &heigth, &channels, 0);
		channels = 4;
	};

	~Texture() {
		stbi_image_free(raw_bytes);
	}

	int width;
	int heigth;
	int channels;
	unsigned int getByteSize() const { return channels * width * heigth; }

	uint8_t* raw_bytes;
};

#endif