#pragma once

#include "../graphics/shader.h"
#include "../random.h"
#include <glad/glad.h>
#include <array>
#include <cmath>
#include <cstddef>


namespace {

	GLuint Texture2DPerlinInput(const float* values, int width, int height) {
		GLuint textureID;
		glGenTextures(1, &textureID);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, textureID);

		// Overwrite min filter to not expect mipmap
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RG32F, width, height, 0, GL_RG, GL_FLOAT, values);
		glBindImageTexture(0, textureID, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RG32F);
		return textureID;
	}

	GLuint Texture2DPerlinOutput(const float* values, int width, int height) {
		GLuint textureID;
		glGenTextures(1, &textureID);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, textureID);

		// Overwrite min filter to not expect mipmap
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, width, height, 0, GL_RED, GL_FLOAT, values);
		glBindImageTexture(0, textureID, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
		return textureID;
	}

}


template <std::size_t InputSize, std::size_t OutputSize>
class Perlin2D {
	ComputeShader Shader;
	GLuint TextureIn;
	GLuint TextureOut;

public:

	Perlin2D() : Shader("shaders/compute/2dPerlin.comp") {
		std::array<std::array<std::array<float, 2>, InputSize>, InputSize> values = CreateRandom2dPerlinNoiseInput<InputSize, InputSize, 2>(-1.0f, 1.0f);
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
		TextureIn = Texture2DPerlinInput(&values[0][0][0], InputSize, InputSize);
		TextureOut = Texture2DPerlinOutput(nullptr, OutputSize, OutputSize);
	};

	void Run() {
		Shader.Use();
		glBindImageTexture(0, TextureIn, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RG32F);
		glBindImageTexture(1, TextureOut, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
		glDispatchCompute(OutputSize, OutputSize, 1);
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
