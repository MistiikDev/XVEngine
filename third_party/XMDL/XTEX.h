#pragma once
#ifndef XTEX_H
#define XTEX_H

#include <d3d11.h>

#include "Texture.h"
#include "ReadWrite.h"
#include "Xtex_header.h"

#include "XMDL_API.h"

struct XTEXOptions {
	
};

class XMDL_API XTEX {
public:
	static std::string makeTex(
		std::string& sourceLocation, 
		std::string& outTexName, 
		std::string& outDir, 
		XTEXOptions* options
	); // Returns full syspath of generated XTEX


	static ID3D11Texture2D* loadTex(std::string& xTexLocation, ID3D11Device* device, XTEXOptions* options);
	static ID3D11ShaderResourceView* loadTexSRV(std::string& xTexLocation, ID3D11Device* device, XTEXOptions* options);
};

#endif