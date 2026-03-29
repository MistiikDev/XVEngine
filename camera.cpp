#include "camera.h"

void Camera::Init(glm::vec3 init_position) {
	transform.translate(init_position);
	transform.rescale_uniform(1.0f);
}

void Camera::Update(float deltaTime) {
	glm::vec3 move_direction = glm::vec3(0.0f);
	Vector2 mouse_delta = Input::GetMouseDelta();

	float deltaYaw = -mouse_delta.x * mouseSensitivityX;
	float deltaPitch = -mouse_delta.y * mouseSensitivityY;

	if (Input::IsKeyDown(SDLK_d)) move_direction += transform.rightVector();
	if (Input::IsKeyDown(SDLK_q)) move_direction -= transform.rightVector();
	if (Input::IsKeyDown(SDLK_z)) move_direction += transform.lookVector();
	if (Input::IsKeyDown(SDLK_s)) move_direction -= transform.lookVector();
	if (Input::IsKeyDown(SDLK_e)) move_direction += transform.upVector();
	if (Input::IsKeyDown(SDLK_a)) move_direction -= transform.upVector();

	transform.translate(move_direction * deltaTime * speed);

	transform.addPitch(glm::radians(deltaPitch));
	transform.addYaw(glm::radians(deltaYaw));

	//XV_LOG_DEBUG("Camera Position : X = {} | Z = {}", transform.position.x, transform.position.z);
	//XV_LOG_DEBUG("Camera Rotation Yaw = {} | Pitch = {}", transform.getYaw(), transform.getPitch());
}