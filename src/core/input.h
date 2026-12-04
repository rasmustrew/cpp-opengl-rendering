#pragma once

#include "camera/camera.h"
#include "graphics/shaderSelector.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

struct MouseState {
	float LastX = 0;
	float LastY = 0;
	float DeltaX = 0;
	float DeltaY = 0;
	bool FirstMouse = true;
};

struct ScrollState {
	float TotalScrollInFrame = 0;
};

struct WindowCallbackData {
	MouseState& Mouse;
	ScrollState& Scroll;
};

void SetupInput(GLFWwindow* window, WindowCallbackData& callbackData);
void MouseCallback(GLFWwindow* window, double xpos, double ypos);
void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void ProcessInput(GLFWwindow* window, Camera& camera, CameraControllerMode& mode, ShaderSelector& shaderSelector, float deltaTime);

