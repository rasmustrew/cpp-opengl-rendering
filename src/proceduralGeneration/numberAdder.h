#pragma once

#include "../graphics/shader.h"

#include <glad/glad.h>

class NumberAdder {
	ComputeShader Shader;
	GLuint TextureIn;

public:
	NumberAdder();
	void Run();
};
