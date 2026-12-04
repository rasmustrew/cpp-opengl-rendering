#pragma once

#include <glm/glm.hpp>

namespace CameraDefaults {
	constexpr float NEAR_PLANE = 0.1f;
	constexpr float FAR_PLANE = 100.0f;
	constexpr float ZOOM = 45.0f;
	constexpr float YAW = -90.0f;
	constexpr float PITCH = 0.0f;
	constexpr float SPEED = 2.5f;
	constexpr float SENSITIVITY = 0.1f;
}


enum class CameraMovement {
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT
};

enum class CameraControllerMode {
	FPS,
	GLIDE
};

struct CameraDerived {
	glm::vec3 Front;
	glm::vec3 Right;
	glm::vec3 Up;
};


struct Camera {
public:
	glm::vec3 Position = glm::vec3(0.0f, 0.0f, 3.0f);
	glm::vec3 WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);
	float Yaw = CameraDefaults::YAW;
	float Pitch = CameraDefaults::PITCH;
	float MovementSpeed = CameraDefaults::SPEED;
	float MouseSensitivity = CameraDefaults::SENSITIVITY;
	float Zoom = CameraDefaults::ZOOM;

	glm::mat4 GetProjectionMatrix(float aspectRatio) const;
	glm::mat4 GetViewMatrix() const;
	CameraDerived DeriveVectors() const;
};



void ProcessKeyboard(Camera& camera, CameraControllerMode mode, CameraMovement direction, float deltaTime);
void ProcessMouseMovement(Camera& camera, CameraControllerMode mode, float xoffset, float yoffset, bool constrainPitch = true);
void ProcessMouseScroll(Camera& camera, CameraControllerMode mode, float yoffset);


