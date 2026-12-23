#include "scene1.h"
#include "../graphics/light.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void PrepareScene1(World& world, ModelStore& modelStore) {
	// Backpack
	ModelReference backpackModel = modelStore.LoadModel("resources/backpack/backpack.obj");

	glm::mat4 backpackTransformBase = glm::mat4(1.0f);
	glm::mat3 backpackNormalTransform = glm::transpose(glm::inverse(glm::mat3(backpackTransformBase)));
	Transform backpackTransform{
		backpackTransformBase,
		backpackNormalTransform
	};
	Entity backpack = world.CreateEntity();
	world.AddComponent(backpack, backpackModel);
	world.AddComponent(backpack, backpackTransform);

	glm::mat4 backpackTransformBase2 =
		glm::translate(glm::mat4(1.0f), glm::vec3(5.0f, 0.0f, 0.0f));

	glm::mat3 backpackNormalTransform2 = glm::transpose(glm::inverse(glm::mat3(backpackTransformBase2)));
	Transform backpackTransform2{
		backpackTransformBase2,
		backpackNormalTransform2
	};

	Entity backpack2 = world.CreateEntity();
	world.AddComponent(backpack2, backpackModel);
	world.AddComponent(backpack2, backpackTransform2);

	ModelReference cubeModel = modelStore.LoadModel("resources/cube.obj");
	glm::mat4 cubeTransformBase = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 5.0f, 0.0f));
	glm::mat3 cubeNormalTransform = glm::transpose(glm::inverse(glm::mat3(cubeTransformBase)));
	Transform cubeTransform{
		cubeTransformBase,
		cubeNormalTransform
	};
	Entity cube = world.CreateEntity();
	world.AddComponent(cube, cubeModel);
	world.AddComponent(cube, cubeTransform);

	// Player
	Entity player = world.CreateEntity();
	Camera camera{};
	world.AddComponent(player, camera);

	// Lights
	SpotLight spotLight{};
	world.AddComponent(player, spotLight);

	DirectionalLight directionalLight{};
	Entity sun = world.CreateEntity();
	world.AddComponent(sun, directionalLight);

	std::array<PointLight, 4> lights{};
	const glm::vec3 pointLightPositions[] = {
		glm::vec3(0.7f,  0.2f,  2.0f),
		glm::vec3(2.3f, -3.3f, -4.0f),
		glm::vec3(-4.0f,  2.0f, -12.0f),
		glm::vec3(0.0f,  0.0f, -3.0f)
	};
	for (size_t i = 0; i < lights.size(); i++) {
		lights[i].Position = pointLightPositions[i];
		Entity entity = world.CreateEntity();
		world.AddComponent(entity, lights[i]);
	}
}