#pragma once

#include "../graphics/shader.h"

#include <glad/glad.h>

class Perlin2D {
	ComputeShader Shader;
	GLuint TextureIn;
	GLuint TextureOut;

public:
	Perlin2D();
	void Run();
	GLuint GetShaderOut();
};
