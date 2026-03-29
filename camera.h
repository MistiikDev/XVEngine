#ifndef CAMERA_H
#define CAMERA_H

#define GLM_FORCE_LEFT_HANDED
#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include "input.h"
#include "transform.h"
#include "Vector.h"

enum CameraType {
	FPS,
	Free
};

class Camera {
public:
	Camera(float mouseSensX,
		float mouseSensY,
		float FOV,
		float windowWidth,
		float windowHeight,
		float nearClip = 0.1f,
		float farClip = 1000.0f)
		: mouseSensitivityX(mouseSensX),
		mouseSensitivityY(mouseSensY),
		fov(FOV),
		windowWidth(windowWidth),
		windowHeight(windowHeight),
		nearZClip(nearClip),
		farZClip(farClip),
		speed(10.0f)
	{
		aspectRatio = windowWidth / windowHeight;
	}


	void Init(glm::vec3 init_position);
	void Update(float dt);

	const glm::mat4 GetVPMatrix() {
		view_matrix = glm::lookAt(transform.position, transform.position + transform.lookVector(), glm::vec3(0, 1, 0));
		projection_matrix = glm::perspective(fov, aspectRatio, nearZClip, farZClip);

		return projection_matrix * view_matrix;
	};

	const Transform GetTransform() const { return this->transform; }

	CameraType cameraType;
private:
	bool b_isActive;
	bool b_isFocused;

	//
	float mouseSensitivityX;
	float mouseSensitivityY;

	float fov;
	float windowWidth;
	float windowHeight;

	float aspectRatio;
	float nearZClip;
	float farZClip;

	float speed;

	Transform transform;

	glm::mat4 view_matrix;
	glm::mat4 projection_matrix;
};

#endif