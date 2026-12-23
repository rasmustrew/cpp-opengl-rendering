#pragma once
#include "3dPerlin.h"
#include "../ecs/world.h"
#include "../camera/camera.h"
#include "../graphics/shader.h"
#include "../graphics/modelStore.h"
#include "../graphics/transform.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>



template <std::array<GLsizei, 3> InputSize, std::array<GLsizei, 3> OutputSize>
class CubeWorld {
	Perlin3D < std::array<GLsizei, 3>{InputSize[0], InputSize[1], InputSize[2]}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], OutputSize[2]} > HeightComputeLayer1{};
	Perlin3D < std::array<GLsizei, 3>{InputSize[0] * 2, InputSize[1] * 2, InputSize[2] * 2}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], OutputSize[2]} > HeightComputeLayer2{};
	Perlin3D < std::array<GLsizei, 3>{InputSize[0] * 4, InputSize[1] * 4, InputSize[2] * 4}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], OutputSize[2]} > HeightComputeLayer3{};
	ComputeShader TerrainCompute{ "shaders/compute/terrainVerticesSlice.comp" };
	GraphicsShader GraphicsShader{ "shaders/mvpMesh.vert", "shaders/terrainTime.frag" };
	GLuint HeightTexture{};
	GLuint VertexBuffer{};
	GLuint VAO{};
	GLuint EBO{};
	GLsizei IndexCount{};
	glm::mat4 CubeWorldTransform{ glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, -10.0f, 2.0f)) };
public:

	CubeWorld(World& world, ModelStore& modelStore) {
		static_assert(OutputSize[0] > InputSize[0]);
		static_assert(OutputSize[1] > InputSize[1]);
		static_assert(OutputSize[2] > InputSize[2]);

		HeightComputeLayer1.Run();
		HeightComputeLayer2.Run();
		HeightComputeLayer3.Run();

		ComputeShader noiseLayerAdder{ "shaders/compute/3dNoiseLayerAdder.comp" };
		HeightTexture = Texture3DPerlinOutput(nullptr, OutputSize[0], OutputSize[1], OutputSize[2]);
		glBindImageTexture(0, HeightTexture, 0, GL_TRUE, 0, GL_READ_WRITE, GL_R32F);
		glBindImageTexture(1, HeightComputeLayer1.GetShaderOut(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_R32F);
		glBindImageTexture(2, HeightComputeLayer2.GetShaderOut(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_R32F);
		glBindImageTexture(3, HeightComputeLayer3.GetShaderOut(), 0, GL_TRUE, 0, GL_READ_ONLY, GL_R32F);

		noiseLayerAdder.Use();
		glDispatchCompute(static_cast<GLuint>(OutputSize[0]), static_cast<GLuint>(OutputSize[1]), static_cast<GLuint>(OutputSize[2]));
		glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
		glMemoryBarrier(GL_TEXTURE_FETCH_BARRIER_BIT);

		std::vector<float> result(
			static_cast<std::size_t>(OutputSize[0]) *
			OutputSize[1] *
			OutputSize[2]
		);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_3D, HeightTexture);
		glGetTexImage(GL_TEXTURE_3D, 0, GL_RED, GL_FLOAT, result.data());

		ModelReference cubeModel = modelStore.LoadModel("resources/cube.obj");
		int sealevel = 15;

		for (int i = 0; i < OutputSize[0]; ++i) {
			for (int j = 0; j < OutputSize[1]; j++) {
				for (int k = 0; k < OutputSize[2]; k++) {
					const size_t resultIndex = static_cast<std::size_t>(i + OutputSize[0] * (j + OutputSize[1] * k));
					float noiseLevelToBeat = 0.0f;
					if (j > sealevel) {
						noiseLevelToBeat += (static_cast<float>((j - sealevel)) / sealevel) * 2;
					}

					if (result[resultIndex] < noiseLevelToBeat) {
						continue;
					}

					glm::mat4 cubeTransformBase = glm::translate(glm::mat4(1.0f), glm::vec3(static_cast<float>(i), static_cast<float>(j), static_cast<float>(k)));
					glm::mat3 cubeNormalTransform = glm::transpose(glm::inverse(glm::mat3(cubeTransformBase)));
					Transform cubeTransform{
						cubeTransformBase,
						cubeNormalTransform
					};

					Entity cube = world.CreateEntity();
					world.AddComponent(cube, cubeModel);
					world.AddComponent(cube, cubeTransform);

				}
			}
		}
	}
};