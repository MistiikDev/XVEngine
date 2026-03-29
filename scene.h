#ifndef SCENE_H
#define SCENE_H

#include <vector>
#include "transform.h"
#include "camera.h"
#include "model.h"

struct Scene {
    std::vector<Model*> models;
    Camera* camera;
};

#endif