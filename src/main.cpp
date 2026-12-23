#include "core/input.h"
#include "core/util.h"
#include "core/window.h"
#include "graphics/light.h"
#include "graphics/lightSourceCube.h"
#include "graphics/model.h"
#include "graphics/shader.h"
#include "proceduralGeneration/numberAdder.h"
#include "proceduralGeneration/1dPerlin.h"
#include "proceduralGeneration/2dPerlin.h"
#include "proceduralGeneration/heightMap.h"
#include "proceduralGeneration/heightMapSlice.h"
#include "proceduralGeneration/heightMapTime.h"
#include "proceduralGeneration/cubeWorld.h"
#include "graphics/modelStore.h"
#include "ecs/world.h"
#include "graphics/render.h"
#include "random.h"
#include "graphics/shaderSelector.h"
#include "graphics/transform.h"
#include "scenes/scene1.h"


#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stb_image.h>

#include <iostream>
#include <array>
#include <filesystem>


int main(int, char* argv[]) {
	std::filesystem::current_path(std::filesystem::absolute(argv[0]).parent_path());
	try {
		/// -------------- Platform Setup --------------
		stbi_set_flip_vertically_on_load(true);

		MouseState initialMouseState{};
		ScrollState initialScrollState{};
		WindowCallbackData callbackData{ initialMouseState, initialScrollState };
		GLFWwindow* window = SetupWindow();
		SetupInput(window, callbackData);

		SetupGlad();

		glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);



		// -------------- World Setup --------------
		CameraControllerMode cameraMode = CameraControllerMode::FPS;
		World world{};
		ModelStore modelStore{};
		ModelRenderer modelRenderer{};
		LightSourceRenderer lightSourceRenderer{};
		ShaderSelector shaderSelector{};
		GraphicsShader lightSourceShader("shaders/mvp.vert", "shaders/colorUniform.frag");

		LightSourceCube lightCube{};
		lightCube.Setup();


		PrepareScene1(world, modelStore);


		// -------------- Compute Setup ------------


		//NumberAdder numberAdder{};
		//Perlin1D perlin1D{};
		//perlin1D.Run();
		//Perlin2D<10, 90> perlin2D{};
		//perlin2D.Run();
		//constexpr std::array<GLsizei, 2> INPUT_SIZE{ 10, 20 };
		//constexpr std::array<GLsizei, 2> OUTPUT_SIZE{ 500, 1000 };
		//HeightMap <INPUT_SIZE, OUTPUT_SIZE > heightMap{};
		constexpr std::array<GLsizei, 3> INPUT_SIZE{ 10, 10, 10 };
		constexpr std::array<GLsizei, 3> OUTPUT_SIZE{ 30, 30, 30 };
		CubeWorld <INPUT_SIZE, OUTPUT_SIZE > cubeWorld{ world, modelStore };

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

			// -------------- Input --------------
			int fbWidth, fbHeight;
			glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
			const float aspectRatio = static_cast<float>(fbWidth) / static_cast<float>(fbHeight);
			auto [player, camera] = world.Query<Camera>()[0];
			ProcessInput(window, camera, cameraMode, shaderSelector, deltaTime);

			// -------------- Rendering State --------------
			modelRenderer.Run(shaderSelector.Active(), world, camera, aspectRatio, modelStore);
			lightSourceRenderer.Run(lightSourceShader, world, camera, aspectRatio, lightCube);
			//heightMap.Draw(camera, aspectRatio, deltaTime);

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