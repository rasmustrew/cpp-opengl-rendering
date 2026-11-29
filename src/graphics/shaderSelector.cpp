#include "shaderSelector.h"
#include <cassert>
#include <utility>

ShaderSelector::ShaderSelector() {

	GraphicsShader defaultShader("shaders/mvpMesh.vert", "shaders/mesh.frag");
	GraphicsShader normalVisualizationShader("shaders/mvpMesh.vert", "shaders/debugging/normalVisualisation.frag");
	GraphicsShader depthVisualizationShader("shaders/mvpMesh.vert", "shaders/debugging/depthVisualisation.frag");
	GraphicsShader diffuseTextureVisualizationShader("shaders/mvpMesh.vert", "shaders/debugging/diffuseTextureVisualisation.frag");
	GraphicsShader lightsVisualizationShader("shaders/mvpMesh.vert", "shaders/debugging/lightsVisualisation.frag");
	depthVisualizationShader.Use();
	depthVisualizationShader.SetFloat("near", CameraDefaults::NEAR_PLANE);
	depthVisualizationShader.SetFloat("far", CameraDefaults::FAR_PLANE);
	this->Shaders.push_back(std::move(defaultShader));
	this->Shaders.push_back(std::move(normalVisualizationShader));
	this->Shaders.push_back(std::move(depthVisualizationShader));
	this->Shaders.push_back(std::move(diffuseTextureVisualizationShader));
	this->Shaders.push_back(std::move(lightsVisualizationShader));
}

GraphicsShader& ShaderSelector::Active() {
	return Shaders[ActiveIndex];
}

void ShaderSelector::ProcessInput(GLFWwindow* window) {
	for (size_t i = 0; i < Shaders.size() && i < 9; i++) {
		if (glfwGetKey(window, GLFW_KEY_1 + static_cast<int>(i)) == GLFW_PRESS) {
			ActiveIndex = i;
			break;
		}
	}
}
