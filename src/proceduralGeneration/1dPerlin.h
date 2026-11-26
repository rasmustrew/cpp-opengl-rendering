#pragma once

#include "../graphics/shader.h"

#include <glad/glad.h>

class Perlin1D {
	ComputeShader Shader;
	GLuint TextureIn;
	GLuint TextureOut;

public:
	Perlin1D();
	void Run();
};
