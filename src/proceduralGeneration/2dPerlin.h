#pragma once

#include "../graphics/shader.h"
#include "../random.h"
#include <glad/glad.h>
#include <array>
#include <cmath>
#include <cstddef>



GLuint Texture2DPerlinInput(const float* values, GLsizei width, GLsizei height) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RG32F, width, height, 0, GL_RG, GL_FLOAT, values);
	return textureID;
}

GLuint Texture2DPerlinOutput(const float* values, GLsizei width, GLsizei height) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, width, height, 0, GL_RED, GL_FLOAT, values);
	return textureID;
}




template <std::array<GLsizei, 2> InputSize, std::array<GLsizei, 2> OutputSize>
class Perlin2D {
	ComputeShader Shader;
	GLuint TextureIn;
	GLuint TextureOut;

public:

	Perlin2D() : Shader("shaders/compute/perlin2D.comp") {
		std::array<std::array<std::array<float, 2>, InputSize[1]>, InputSize[0]> values = CreateRandom2dPerlinNoiseInput<InputSize[0], InputSize[1], 2>(-1.0f, 1.0f);
		for (auto& row : values) {
			for (auto& gradient : row) {
				const float length = std::hypot(gradient[0], gradient[1]);

				if (length > 0.0f) {
					gradient[0] /= length;
					gradient[1] /= length;
				}
				else {
					gradient = { 1.0f, 0.0f }; // avoid a zero-length gradient
				}
			}
		}
		Shader.Use();
		TextureIn = Texture2DPerlinInput(&values[0][0][0], InputSize[0], InputSize[1]);
		TextureOut = Texture2DPerlinOutput(nullptr, OutputSize[0], OutputSize[1]);
	};

	void Run() {
		Shader.Use();
		glBindImageTexture(0, TextureIn, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RG32F);
		glBindImageTexture(1, TextureOut, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
		glDispatchCompute(static_cast<GLuint>(OutputSize[0]), static_cast<GLuint>(OutputSize[1]), 1);
		glMemoryBarrier(GL_ALL_BARRIER_BITS);
		//Retrieve data
		//std::array<std::array<float, OutputSize>, OutputSize> result;
		//glActiveTexture(GL_TEXTURE0);
		//glBindTexture(GL_TEXTURE_2D, TextureOut);
		//glGetTexImage(GL_TEXTURE_2D, 0, GL_RED, GL_FLOAT, &result[0][0]);
	};
	GLuint GetShaderOut() {
		return TextureOut;
	}

};
