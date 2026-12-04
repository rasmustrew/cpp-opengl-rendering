#include "camera/cameraFps.h"
#include "core/input.h"
#include "core/util.h"
#include "core/window.h"
#include "graphics/light.h"
#include "graphics/lightSourceCube.h"
#include "graphics/model.h"
#include "graphics/shader.h"
#include "proceduralGeneration/numberAdder.h"
#include "proceduralGeneration/1dPerlin.h"
#include "graphics/modelStore.h"
#include "ecs/world.h"
#include "graphics/modelRenderer.h"
#include "random.h"
#include "graphics/shaderSelector.h"
#include "graphics/transform.h"


#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stb_image.h>

#include <iostream>
#include <array>
#include <filesystem>




namespace {

	void RenderLightSource(GraphicsShader& lightSourceShader, Camera& cam, LightSourceCube& lightCube, const PointLight& light, float aspectRatio) {
		glm::mat4 model = glm::scale(glm::translate(glm::mat4(1.0f), light.Position), glm::vec3(0.2f));
		lightSourceShader.Use();
		lightSourceShader.SetMat4("view", cam.GetViewMatrix());
		lightSourceShader.SetMat4("projection", cam.GetProjectionMatrix(aspectRatio));
		lightSourceShader.SetMat4("model", model);
		lightSourceShader.SetVec4("ourColor", glm::vec4(light.Diffuse, 1.0f));
		lightCube.Draw();
	}

}

int main(int, char* argv[]) {
	std::filesystem::current_path(std::filesystem::absolute(argv[0]).parent_path());
	try {
		/// -------------- Platform Setup --------------
		stbi_set_flip_vertically_on_load(true);

		CameraFps camera{};

		MouseState initialMouseState{};
		WindowCallbackData callbackData{ camera, initialMouseState };
		GLFWwindow* window = SetupWindow();
		SetupInput(window, callbackData);

		SetupGlad();

		glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);

		// -------------- Compute Setup ------------


		//NumberAdder numberAdder{};
		Perlin1D perlin1D{};
		perlin1D.Run();


		// -------------- World Setup --------------

		World world{};
		ModelStore modelStore{};



		ModelRenderer modelRenderer{};
		ShaderSelector shaderSelector{};
		GraphicsShader lightSourceShader("shaders/mvp.vert", "shaders/colorUniform.frag");

		LightSourceCube lightCube{};
		lightCube.Setup();

		// Backpack
		Entity backpack = world.CreateEntity();
		ModelReference backpackModel = modelStore.LoadModel("resources/backpack/backpack.obj");
		world.AddComponent(backpack, backpackModel);

		glm::mat4 backpackTransformBase = glm::mat4(1.0f);
		glm::mat3 backpackNormalTransform = glm::transpose(glm::inverse(glm::mat3(backpackTransformBase)));
		Transform backpackTransform{
			backpackTransformBase,
			backpackNormalTransform
		};
		world.AddComponent(backpack, backpackTransform);

		// Player
		Entity player = world.CreateEntity();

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



		// -------------- Render loop --------------

		float deltaTime = 0.0f;	// Time between current frame and last frame
		float lastFrame = 0.0f; // Time of last frame

		while (!glfwWindowShouldClose(window)) {

			// -------------- Procedural Generation ----

			//numberAdder.Run();
			//perlin1D.Run();


			// -------------- Reset Frame --------------
			glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			// -------------- Timing --------------
			float currentFrame = GetTime();
			deltaTime = currentFrame - lastFrame;
			lastFrame = currentFrame;

			int fbWidth, fbHeight;
			glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
			const float aspectRatio = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);

			// -------------- Input --------------
			ProcessKeyboardInput(window, camera, shaderSelector, deltaTime);


			// -------------- Rendering State --------------
			modelRenderer.Run(shaderSelector.Active(), world, camera, aspectRatio, modelStore);

			for (auto& light : lights) {
				RenderLightSource(lightSourceShader, camera, lightCube, light, aspectRatio);
			}

			// ------------- Frame end --------------

			glfwSwapBuffers(window);
			glfwPollEvents();

		}
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
	}

	glfwTerminate();
	return 0;
}