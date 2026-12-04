#include "render.h"
#include "model.h"
#include "light.h"
#include "transform.h"
#include <vector>
#include <tuple>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

void ModelRenderer::Run(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio, ModelStore& modelStore) {
	shader.Use();

	std::vector<std::tuple<Entity, PointLight&>> pointLights = world.Query<PointLight>();
	for (size_t i = 0; i < pointLights.size(); i++) {
		shader.SetUniforms(std::get<PointLight&>(pointLights[i]), i);
	}
	shader.SetInt("numPointLights", static_cast<int>(pointLights.size()));

	std::tuple<Entity, SpotLight&> player = world.Query<SpotLight>()[0];
	shader.SetUniforms(std::get<SpotLight&>(player), camera);

	std::tuple<Entity, DirectionalLight&> sun = world.Query<DirectionalLight>()[0];
	shader.SetUniforms(std::get<DirectionalLight&>(sun));
	shader.SetUniforms(camera, aspectRatio);

	std::vector<std::tuple<Entity, Transform&, ModelReference& >> models = world.Query<Transform, ModelReference>();

	for (auto& [entity, transformBase, modelReference] : models) {
		Model& backpackModel = modelStore.GetModel(modelReference);
		shader.SetMat4("model", transformBase.Transform);
		shader.SetMat3("normalMatrix", transformBase.NormalTransform);
		shader.SetFloat("shininess", backpackModel.Shininess);
		backpackModel.Draw(shader);
	}
}

void LightSourceRenderer::Run(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio, LightSourceCube& cube) {
	shader.Use();
	shader.SetMat4("view", camera.GetViewMatrix());
	shader.SetMat4("projection", camera.GetProjectionMatrix(aspectRatio));
	std::vector<std::tuple<Entity, PointLight&>> pointLights = world.Query<PointLight>();

	for (auto& [entity, pointLight] : pointLights) {
		glm::mat4 model = glm::scale(glm::translate(glm::mat4(1.0f), pointLight.Position), glm::vec3(0.2f));
		shader.SetMat4("model", model);
		shader.SetVec4("ourColor", glm::vec4(pointLight.Diffuse, 1.0f));
		cube.Draw();
	}
}