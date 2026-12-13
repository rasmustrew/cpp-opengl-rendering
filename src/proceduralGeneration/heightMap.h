#pragma once
#include "2dPerlin.h"
#include "../ecs/world.h"
#include "../camera/camera.h"
#include "../graphics/shader.h"
#include "heightmap.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


struct TerrainVertex {
	glm::vec4 Position;
	glm::vec4 Normal;
	glm::vec4 TexCoords;
};
template <std::size_t InputSize, std::size_t OutputSize>
class HeightMap {
	Perlin2D<InputSize, OutputSize> HeightCompute{};
	GLuint VertexBuffer{};
	GLuint VAO{};
	GLuint EBO{};
	GLsizei IndexCount{};
	glm::mat4 Transform{ 1.0f };
	glm::mat3 Normal{ glm::transpose(glm::inverse(glm::mat3(Transform))) };
public:

	HeightMap() {
		static_assert(OutputSize > InputSize);
		static_assert(sizeof(TerrainVertex) == 48);
		static_assert(offsetof(TerrainVertex, Position) == 0);
		static_assert(offsetof(TerrainVertex, Normal) == 16);
		static_assert(offsetof(TerrainVertex, TexCoords) == 32);

		HeightCompute.Run();


		ComputeShader terrainCompute{ "shaders/compute/terrainVertices.comp" };

		//Create output buffer for TerrainCompute
		glGenBuffers(1, &VertexBuffer);
		glBindBuffer(GL_ARRAY_BUFFER, VertexBuffer);
		glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(OutputSize * OutputSize * sizeof(TerrainVertex)), NULL, GL_STATIC_DRAW);

		// Bind HeightCompute to an imageTexture in slot 0
		glBindImageTexture(0, HeightCompute.GetShaderOut(), 0, GL_FALSE, 0, GL_READ_ONLY, GL_R32F);
		// Connect VertexBuffer to the shader's SSBO binding 0
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, VertexBuffer);

		terrainCompute.Use();
		glDispatchCompute(OutputSize, OutputSize, 1);

		glMemoryBarrier(GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);

		std::vector<unsigned int> indices{};
		for (unsigned int i = 0; i < (OutputSize - 1); i++) {
			for (unsigned int j = 0; j < (OutputSize - 1); j++) {
				// First triangle of the grid cell
				indices.push_back(i + j * OutputSize);
				indices.push_back(i + (j + 1) * OutputSize);
				indices.push_back(i + 1 + j * OutputSize);
				// Second triangle of the grid cell
				indices.push_back(i + (j + 1) * OutputSize);
				indices.push_back(i + 1 + (j + 1) * OutputSize);
				indices.push_back(i + 1 + (j * OutputSize));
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
		shader.SetInt("material.numSpecularTextures", 0);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, HeightCompute.GetShaderOut());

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