#pragma once
#include "2dPerlin.h"
#include "../ecs/world.h"
#include "../camera/camera.h"
#include <glm/glm.hpp>


struct TerrainVertex {
	glm::vec4 Position;
	glm::vec4 Normal;
	glm::vec4 TexCoords;
};

class HeightMap {
	Perlin2D HeightCompute{};
	GLuint VertexBuffer{};
	GLuint VAO{};
	GLuint EBO{};
	GLsizei IndexCount{};
	glm::mat4 Transform{ 1.0f };
	glm::mat3 Normal{ glm::transpose(glm::inverse(glm::mat3(Transform))) };
public:
	HeightMap();
	void Draw(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio);
};