#include "1dPerlin.h"

#include "../random.h"

#include <array>
#include <iostream>

namespace {

GLuint Texture1DPerlin(const float* values, int size) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_1D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage1D(GL_TEXTURE_1D, 0, GL_R32F, size, 0, GL_RED, GL_FLOAT, values);
	glBindImageTexture(0, textureID, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
	return textureID;
}

}

Perlin1D::Perlin1D() : Shader("shaders/compute/1dPerlin.comp") {
	std::array<float, 11> values = CreateRandomFloatArray<11>(-1.0f, 1.0f);
	Shader.Use();
	TextureIn = Texture1DPerlin(values.data(), 11);
	TextureOut = Texture1DPerlin(nullptr, 101);
}

void Perlin1D::Run() {
	Shader.Use();
	glBindImageTexture(0, TextureIn, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
	glBindImageTexture(1, TextureOut, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
	glDispatchCompute(101, 1, 1);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	//Retrieve data
	float result[101]{};
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_1D, TextureOut);
	glGetTexImage(GL_TEXTURE_1D, 0, GL_RED, GL_FLOAT, result);

	for (auto d : result) {
		std::cout << d << ", ";
	}
	std::cout << std::endl;
}
