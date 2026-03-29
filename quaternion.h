#ifndef QUAT_H
#define QUAT_H

#include <glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

struct Quaternion {
	static glm::quat Euler(float x, float y, float z) {
		glm::quat rX = glm::angleAxis(x, glm::vec3(1, 0, 0));
		glm::quat rY = glm::angleAxis(y, glm::vec3(0, 1, 0));
		glm::quat rZ = glm::angleAxis(z, glm::vec3(0, 0, 1));

		return rZ * rY * rX;
	}
};

#endif