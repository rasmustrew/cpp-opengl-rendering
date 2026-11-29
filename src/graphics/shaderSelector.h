#pragma once

#include "graphics/shader.h"
#include <GLFW/glfw3.h>
#include <vector>

class ShaderSelector {
private:
	std::vector<GraphicsShader> Shaders;
	size_t ActiveIndex = 0;
public:
	ShaderSelector();
	GraphicsShader& Active();
	void ProcessInput(GLFWwindow* window);

};
