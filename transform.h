#ifndef TRANSFORM_H
#define TRANSFORM_H

#include <algorithm>
#include <glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "quaternion.h"

struct Transform {
public:
	Transform() {
		// defaults
		scale = glm::vec3(1.0f);
		rotation = glm::identity<glm::quat>();
		position = glm::vec3(0.0f);
	}

	glm::quat rotation;
	glm::vec3 position;
	glm::vec3 scale;

	//
	const float getPitch() const { return pitch; }
	const float getYaw() const { return yaw; }
	const float getRoll() const { return roll; }

	//
	void addPitch(float p) {
		pitch = std::clamp(pitch + p, glm::radians(-89.0f), glm::radians(89.0f));
		updateRotation();
	}

	void addYaw(float y) {
		yaw += y;
		updateRotation();
	}

	const void translate(glm::vec3 target_position) { position = position + target_position; }
	const void rescale_uniform(float a) { scale *= a; }

	//
	const glm::vec3 lookVector() const {
		return glm::normalize(rotation * glm::vec3(0, 0, -1));
	}

	const glm::vec3 rightVector() const {
		return glm::normalize(rotation * glm::vec3(1, 0, 0));
	}

	const glm::vec3 upVector() const {
		return glm::normalize(rotation * glm::vec3(0, 1, 0));
	}

	static glm::mat4 ToMatrix(Transform& transform);
	static Transform FromMatrix(glm::mat4 matrix);

private:
	float pitch = 0;
	float yaw = 0;
	float roll = 0;

	void updateRotation() {
		glm::quat qYaw = glm::angleAxis(yaw, glm::vec3(0, 1, 0));
		glm::quat qPitch = glm::angleAxis(pitch, glm::vec3(1, 0, 0));

		rotation = qYaw * qPitch;
	}
};

#endif