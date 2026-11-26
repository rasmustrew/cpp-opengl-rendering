#pragma once

#include "graphics/shader.h"
#include <GLFW/glfw3.h>
#include <vector>

class ShaderSelector {
public:
	void Add(GraphicsShader shader);
	GraphicsShader& Active();
	void ProcessInput(GLFWwindow* window);
private:
	std::vector<GraphicsShader> Shaders;
	size_t ActiveIndex = 0;
};
