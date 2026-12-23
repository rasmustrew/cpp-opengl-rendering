#pragma once
#include "3dPerlin.h"
#include "../ecs/world.h"
#include "../camera/camera.h"
#include "../graphics/shader.h"
#include "heightmap.h"
#include "terrain.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>



template <std::array<GLsizei, 2> InputSize, std::array<GLsizei, 2> OutputSize>
class HeightMapSlice {
	Perlin3D < std::array<GLsizei, 3>{InputSize[0], InputSize[1], 10}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], 100} > HeightComputeLayer1{};
	Perlin3D < std::array<GLsizei, 3>{InputSize[0] * 2, InputSize[1] * 2, 10}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], 100} > HeightComputeLayer2{};
	Perlin3D < std::array<GLsizei, 3>{InputSize[0] * 4, InputSize[1] * 4, 10}, std::array<GLsizei, 3>{OutputSize[0], OutputSize[1], 100} > HeightComputeLayer3{};
	GLuint HeightTexture;
	GLuint VertexBuffer{};
	GLuint VAO{};
	GLuint EBO{};
	GLsizei IndexCount{};
	glm::mat4 Transform{ glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, -10.0f, 2.0f)) };
	glm::mat3 Normal{ glm::transpose(glm::inverse(glm::mat3(Transform))) };
public:

	HeightMapSlice() {
		static_assert(OutputSize[0] > InputSize[0]);
		static_assert(OutputSize[1] > InputSize[1]);
		static_assert(sizeof(TerrainVertex) == 48);
		static_assert(offsetof(TerrainVertex, Position) == 0);
		static_assert(offsetof(TerrainVertex, Normal) == 16);
		static_assert(offsetof(TerrainVertex, TexCoords) == 32);

		HeightComputeLayer1.Run();
		HeightComputeLayer2.Run();
		HeightComputeLayer3.Run();

		ComputeShader heightLayerAdder{ "shaders/compute/2dNoiseLayerAdder.comp" };
		HeightTexture = Texture2DPerlinOutput(nullptr, OutputSize[0], OutputSize[1]);
		glBindImageTexture(0, HeightTexture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32F);
		// The GL_FALSE means we read the 3D image as 2D slices, the succeding 0 indicates which z slice to read
		glBindImageTexture(1, HeightComputeLayer1.GetShaderOut(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
		glBindImageTexture(2, HeightComputeLayer2.GetShaderOut(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
		glBindImageTexture(3, HeightComputeLayer3.GetShaderOut(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);

		heightLayerAdder.Use();
		glDispatchCompute(static_cast<GLuint>(OutputSize[0]), static_cast<GLuint>(OutputSize[1]), 1);
		glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
		glMemoryBarrier(GL_TEXTURE_FETCH_BARRIER_BIT);

		ComputeShader terrainCompute{ "shaders/compute/terrainVertices.comp" };

		//Create output buffer for TerrainCompute
		glGenBuffers(1, &VertexBuffer);
		glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
		glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(OutputSize[0] * OutputSize[1] * sizeof(TerrainVertex)), nullptr, GL_STATIC_DRAW);

		// Bind HeightCompute to an imageTexture in slot 0
		glBindImageTexture(0, HeightTexture, 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
		// Connect VertexBuffer to the shader's SSBO binding 0
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, VertexBuffer);

		terrainCompute.Use();
		glDispatchCompute(static_cast<GLuint>(OutputSize[0]), static_cast<GLuint>(OutputSize[1]), 1);

		glMemoryBarrier(GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);

		std::vector<GLsizei> indices{};
		for (GLsizei i = 0; i < (OutputSize[0] - 1); i++) {
			for (GLsizei j = 0; j < (OutputSize[1] - 1); j++) {
				// First triangle of the grid cell
				indices.push_back(i + j * OutputSize[0]);
				indices.push_back(i + (j + 1) * OutputSize[0]);
				indices.push_back((i + 1) + j * OutputSize[0]);

				// Second triangle of the grid cell
				indices.push_back(i + (j + 1) * OutputSize[0]);
				indices.push_back((i + 1) + (j + 1) * OutputSize[0]);
				indices.push_back((i + 1) + j * OutputSize[0]);
			}
		}

		IndexCount = static_cast<GLsizei>(indices.size());

		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &EBO);

		glBindVertexArray(VAO);
		//Bind and define the VBO (Vertex Buffer) in relation to the VAO
		glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
		// Set up data mapping, the 3, 3, 2 is the actual data, the rest is skipped
		// vertex positions
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex), nullptr);
		// vertex normals
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex), reinterpret_cast<const void*>(offsetof(TerrainVertex, Normal)));
		// vertex texture coords
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(TerrainVertex), reinterpret_cast<const void*>(offsetof(TerrainVertex, TexCoords)));

		//Define and bind the EBO in relation to the VAO
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(IndexCount * sizeof(GLuint)), indices.data(), GL_STATIC_DRAW);

		//unbind VAO
		glBindVertexArray(0);
	};

	void Draw(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio) {
		shader.Use();
		shader.SetInt("material.numDiffuseTextures", 1);
		shader.SetInt("material.numSpecularTextures", 1);
		shader.SetInt("material.diffuse[0]", 0);
		shader.SetInt("material.specular[0]", 0);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, HeightTexture);

		std::vector<std::tuple<Entity, PointLight&>> pointLights = world.Query<PointLight>();
		for (size_t i = 0; i < pointLights.size(); i++) {
			auto [entity, pointLight] = pointLights[i];
			shader.SetUniforms(pointLight, i);
		}
		shader.SetInt("numPointLights", static_cast<int>(pointLights.size()));

		auto [player, spotLight] = world.Query<SpotLight>()[0];
		shader.SetUniforms(spotLight, camera);

		auto [sun, directionalLight] = world.Query<DirectionalLight>()[0];
		shader.SetUniforms(directionalLight);
		shader.SetUniforms(camera, aspectRatio);

		shader.SetMat4("model", Transform);
		shader.SetMat3("normalMatrix", Normal);
		shader.SetFloat("shininess", 32.0f);

		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, IndexCount, GL_UNSIGNED_INT, nullptr);
		glBindVertexArray(0);
	};
};