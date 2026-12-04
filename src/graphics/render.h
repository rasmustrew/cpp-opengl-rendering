#include "shader.h"
#include "modelStore.h"
#include "lightSourceCube.h"
#include "../ecs/world.h"

class ModelRenderer {
public:
	ModelRenderer() {}
	void Run(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio, ModelStore& modelStore);
};

class LightSourceRenderer {
public:
	LightSourceRenderer() {}
	void Run(GraphicsShader& shader, World& world, Camera& camera, float aspectRatio, LightSourceCube& cube);
};