#pragma once

#include "../graphics/shader.h"
#include "../random.h"
#include <glad/glad.h>
#include <array>
#include <cmath>
#include <cstddef>



GLuint Texture3DPerlinInput(const float* values, GLsizei width, GLsizei length, GLsizei height) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA32F, width, length, height, 0, GL_RGB, GL_FLOAT, values);
	return textureID;
}

GLuint Texture3DPerlinOutput(const float* values, GLsizei width, GLsizei length, GLsizei height) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexImage3D(GL_TEXTURE_3D, 0, GL_R32F, width, length, height, 0, GL_RED, GL_FLOAT, values);
	return textureID;
}




template <std::array<GLsizei, 3> InputSize, std::array<GLsizei, 3> OutputSize>
class Perlin3D {
	ComputeShader Shader;
	GLuint TextureIn;
	GLuint TextureOut;

public:

	Perlin3D() : Shader("shaders/compute/perlin3D.comp") {
		std::array < std::array<std::array<std::array<float, 3>, InputSize[2]>, InputSize[1]>, InputSize[0]> values = CreateRandom3dPerlinNoiseInput<InputSize[0], InputSize[1], InputSize[2], 3>(-1.0f, 1.0f);
		for (auto& row : values) {
			for (auto& column : row) {
				for (auto& gradient : column) {
					const float length = std::hypot(gradient[0], gradient[1], gradient[2]);

					if (length > 0.0f) {
						gradient[0] /= length;
						gradient[1] /= length;
						gradient[2] /= length;
					}
					else {
						gradient = { 1.0f, 0.0f, 0.0f }; // avoid a zero-length gradient
					}
				}
			}

		}
		Shader.Use();
		TextureIn = Texture3DPerlinInput(&values[0][0][0][0], InputSize[0], InputSize[1], InputSize[2]);
		TextureOut = Texture3DPerlinOutput(nullptr, OutputSize[0], OutputSize[1], OutputSize[2]);
	};

	void Run() {
		Shader.Use();
		// GL_TRUE for accesing as 3d, rather than as 2D slices
		glBindImageTexture(0, TextureIn, 0, GL_TRUE, 0, GL_READ_WRITE, GL_RGBA32F);
		glBindImageTexture(1, TextureOut, 0, GL_TRUE, 0, GL_READ_WRITE, GL_R32F);
		glDispatchCompute(static_cast<GLuint>(OutputSize[0]), static_cast<GLuint>(OutputSize[1]), static_cast<GLuint>(OutputSize[2]));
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
