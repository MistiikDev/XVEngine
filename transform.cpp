#include "transform.h"

glm::mat4 Transform::ToMatrix(Transform& transform) {
	glm::mat4 scale = glm::scale(glm::mat4(1.0f), transform.scale);
	glm::mat4 rot = glm::mat4_cast(transform.rotation);
	glm::mat4 translate = glm::translate(glm::mat4(1.0f), transform.position);

	return translate * rot * scale;
}

Transform Transform::FromMatrix(glm::mat4 matrix) {
	Transform transform;

	glm::vec3 rX = glm::normalize(glm::vec3(matrix[0]));
	glm::vec3 rY = glm::normalize(glm::vec3(matrix[1]));
	glm::vec3 rZ = glm::normalize(glm::vec3(matrix[2]));

	glm::mat3 rot_matrix = glm::mat3(rX / glm::length(rX), rY / glm::length(rY), rZ / glm::length(rZ));

	transform.position = matrix[3];
	transform.rotation = glm::quat_cast(rot_matrix);
	transform.scale = glm::vec3(glm::length(rX), glm::length(rY), glm::length(rZ));

	return transform;
}