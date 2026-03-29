#ifndef MODEL_H
#define MODEL_H

#include "XMDL.h"
#include "transform.h"

struct Model {
	unsigned int ID;

	Transform transform;
	StaticModel staticModel;

	// Materials, textures, propreties....
};

#endif