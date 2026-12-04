#include "camera.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace {

	glm::mat4 LookAt(glm::vec3 position, glm::vec3 target, glm::vec3 up) {
		glm::vec3 direction = glm::normalize(position - target);
		glm::vec3 right = glm::normalize(glm::cross(up, direction));

		glm::vec4 right4 = glm::vec4(right, 0.0f);
		glm::vec4 up4 = glm::vec4(up, 0.0f);
		glm::vec4 direction4 = glm::vec4(direction, 0.0f);
		glm::vec4 base = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

		glm::mat4 rudBase{ right4, up4, direction4, base };
		glm::mat4 rud = glm::transpose(rudBase);

		glm::mat4 translation = glm::mat4(1.0f);
		translation[3] = glm::vec4(-position, 1.0f);

		return rud * translation;
	}

} // namespace

CameraDerived Camera::DeriveVectors() const {
	glm::vec3 front;
	front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
	front.y = sin(glm::radians(Pitch));
	front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
	front = glm::normalize(front);
	glm::vec3 right = glm::normalize(glm::cross(front, WorldUp));
	glm::vec3 up = glm::normalize(glm::cross(right, front));
	return CameraDerived{ front, right, up };
}

glm::mat4 Camera::GetProjectionMatrix(float aspectRatio) const {
	return glm::perspective(glm::radians(Zoom), aspectRatio, CameraDefaults::NEAR_PLANE, CameraDefaults::FAR_PLANE);
}

glm::mat4 Camera::GetViewMatrix() const {
	CameraDerived derived = DeriveVectors();
	return LookAt(Position, Position + derived.Front, derived.Up);
}

void ProcessKeyboard(Camera& camera, CameraControllerMode mode, CameraMovement direction, float deltaTime) {
	CameraDerived derived = camera.DeriveVectors();
	glm::vec3 front = derived.Front;
	if (mode == CameraControllerMode::FPS) {
		front = glm::vec3(front.x, 0.0f, front.z);
	}
	float velocity = camera.MovementSpeed * deltaTime;
	if (direction == CameraMovement::FORWARD) {
		camera.Position += front * velocity;
	}
	if (direction == CameraMovement::BACKWARD) {
		camera.Position -= front * velocity;
	}
	if (direction == CameraMovement::LEFT) {
		camera.Position -= derived.Right * velocity;
	}
	if (direction == CameraMovement::RIGHT) {
		camera.Position += derived.Right * velocity;
	}
}
void ProcessMouseMovement(Camera& camera, CameraControllerMode, float xoffset, float yoffset, bool constrainPitch) {
	xoffset *= camera.MouseSensitivity;
	yoffset *= camera.MouseSensitivity;

	camera.Yaw += xoffset;
	camera.Pitch += yoffset;

	if (constrainPitch) {
		if (camera.Pitch > 89.0f) {
			camera.Pitch = 89.0f;
		}
		if (camera.Pitch < -89.0f) {
			camera.Pitch = -89.0f;
		}
	}
}
void ProcessMouseScroll(Camera& camera, CameraControllerMode, float yoffset) {
	camera.Zoom -= yoffset;
	if (camera.Zoom < 1.0f) {
		camera.Zoom = 1.0f;
	}
	if (camera.Zoom > 45.0f) {
		camera.Zoom = 45.0f;
	}
}

