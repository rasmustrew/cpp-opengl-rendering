#include "numberAdder.h"

#include <array>
#include <iostream>

namespace {

GLuint TextureNumberAdder(const float* values) {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, textureID);

	// Overwrite min filter to not expect mipmap
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, 3, 3, 0, GL_RED, GL_FLOAT, values);
	glBindImageTexture(0, textureID, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
	return textureID;
}

}

NumberAdder::NumberAdder() : Shader("shaders/compute/numberAdder.comp") {
	std::array<float, 9> values = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
	Shader.Use();
	TextureIn = TextureNumberAdder(values.data());
}

void NumberAdder::Run() {
	Shader.Use();
	glBindImageTexture(0, TextureIn, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
	glDispatchCompute(3, 3, 1);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	//Retrieve data
	float result[9]{};
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, TextureIn);
	glGetTexImage(GL_TEXTURE_2D, 0, GL_RED, GL_FLOAT, result);

	for (auto d : result) {
		std::cout << d << " ";
	}
	std::cout << std::endl;
}
