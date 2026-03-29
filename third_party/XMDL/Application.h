#pragma once
#ifndef APP_H
#define APP_H

#include "FileSelector.h"
#include "OBJImporter.h"

class Application {
public:
	static void XTEXToImage();
	static void ImageToXTEX();

	static void ModelToXMDL();
	static void XMDLToModel();
};

#endif