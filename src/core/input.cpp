#include "camera/camera.h"
#include "core/input.h"

#include <GLFW/glfw3.h>
#include <graphics/shaderSelector.h>

void SetupInput(GLFWwindow* window, WindowCallbackData& callbackData) {
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, MouseCallback);
	glfwSetWindowUserPointer(window, &callbackData);
	glfwSetScrollCallback(window, ScrollCallback);
}

void MouseCallback(GLFWwindow* window, double xpos, double ypos) {
	WindowCallbackData* data = static_cast<WindowCallbackData*>(glfwGetWindowUserPointer(window));
	MouseState& state = data->Mouse;

	float xPos = static_cast<float>(xpos);
	float yPos = static_cast<float>(ypos);

	if (state.FirstMouse) // initially set to true
	{
		state.LastX = xPos;
		state.LastY = yPos;
		state.FirstMouse = false;
	}

	state.DeltaX += xPos - state.LastX;
	state.DeltaY += state.LastY - yPos; // reversed since y-coordinates range from bottom to top
	state.LastX = xPos;
	state.LastY = yPos;
}

void ScrollCallback(GLFWwindow* window, double, double yoffset) {
	WindowCallbackData* data = static_cast<WindowCallbackData*>(glfwGetWindowUserPointer(window));
	ScrollState& state = data->Scroll;
	state.TotalScrollInFrame += static_cast<float>(yoffset);
}


void ProcessInput(GLFWwindow* window, Camera& camera, CameraControllerMode& mode, ShaderSelector& shaderSelector, float deltaTime) {
	WindowCallbackData* data = static_cast<WindowCallbackData*>(glfwGetWindowUserPointer(window));
	MouseState& mouse = data->Mouse;
	ScrollState& scroll = data->Scroll;
	ProcessMouseMovement(camera, mode, mouse.DeltaX, mouse.DeltaY);
	mouse.DeltaX = 0;
	mouse.DeltaY = 0;
	ProcessMouseScroll(camera, mode, -scroll.TotalScrollInFrame);
	scroll.TotalScrollInFrame = 0;

	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		ProcessKeyboard(camera, mode, CameraMovement::FORWARD, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		ProcessKeyboard(camera, mode, CameraMovement::BACKWARD, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		ProcessKeyboard(camera, mode, CameraMovement::LEFT, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		ProcessKeyboard(camera, mode, CameraMovement::RIGHT, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS) {
		mode = CameraControllerMode::FPS;
	}
	if (glfwGetKey(window, GLFW_KEY_F2) == GLFW_PRESS) {
		mode = CameraControllerMode::GLIDE;
	}

	shaderSelector.ProcessInput(window);
}
