#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

#include "logger/Logger.h"
#include "renderer/Renderer.h"
#include "renderer/framebuffer/Framebuffer.h"
#include "renderer/window/WindowRenderer.h"
#include "renderer/textures/Texture2D.h"
#include "shaders/src/Shader.h"
#include "audioEngine/2DAudioEngine/AudioEngine2D.h"
#include "api/input/keyboard/InputKeyboard.h"
#include "entity/Entity.h"
#include "utils/FileDialog.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

int WIDTH{ 1680 };
int HEIGHT{ 920 };

int main() {
	Window window{};
	Renderer render{};

	Shader gameShaders{};
	Shader uiShaders{};

	Texture2D brickTexture{};

	Framebuffer FBO{};

	window.init(WIDTH, HEIGHT, "Core Engine 2026 | Editor"); // Initialize the window
	render.init(); // Initialize the renderer

	FBO.init(800, 600);

	window.setIcon("materials/icon256x256.png");
	window.setMaximizeWindow();

	InputKeyboard::init(&window); // Initialize keyboard input
	AudioEngine2D::init(); // Initialize the audio engine

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	ImGui_ImplGlfw_InitForOpenGL(window.getWindow(), true);
	ImGui_ImplOpenGL3_Init("#version 330");

	stbi_set_flip_vertically_on_load(true); // Flip textures vertically on load

	gameShaders.init("Shaders/vertex.vert", "Shaders/fragment.frag"); // Initialize the game shader
	uiShaders.init("Shaders/vertexUI.vert", "Shaders/fragment.frag"); // Initialize the UI shader

	brickTexture.loadTexture2D("materials/brick.png");
	brickTexture.imageFree2D();

	double lastTime = glfwGetTime();

	render.setClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Set the background color

	std::vector<Entity> entities{};
	std::vector<Texture2D> textures{};
	int selectedID{};

	while (!window.getShouldClose()) { // After each iteration, check if a command to close the window was received; if so, execute the functions in the loop:
		FBO.bind();

		render.clear(); // Clear the screen
		gameShaders.setFloat("screenHalf", (float)FBO.getHeight() / FBO.getWidth()); // Pass a parameter to the shader to prevent horizontal stretching

		for (int i = 0; i < entities.size(); i++) {
			render.drawEntity(entities.at(i), gameShaders);
		}

		FBO.unbind();

		//glfwGetFramebufferSize(window.getWindow(), &WIDTH, &HEIGHT);

		if (WIDTH > 0 && HEIGHT > 0) {
			glViewport(0, 0, WIDTH, HEIGHT);
		}

		render.clear(); // Clear the screen

		double currentTime = glfwGetTime();
		float dt = static_cast<float>(currentTime - lastTime); // Get deltaTime

		std::string dtText = std::to_string(dt);
		std::string fpsText = std::to_string(1.0f / dt);

		lastTime = currentTime;

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();

		if (InputKeyboard::isPressed(Key::KEY_ESCAPE)) {
			window.setShouldClose(true);
		}

		ImGui::NewFrame();

		ImGui::DockSpaceOverViewport();

		ImGui::Begin("Stats");
			ImGui::Text(dtText.c_str());
			ImGui::Text(fpsText.c_str());
		ImGui::End();

		ImGui::Begin("Viewport");
			ImVec2 viewportS = ImGui::GetContentRegionAvail();
			FBO.resize(viewportS.x, viewportS.y);
			ImGui::Image((ImTextureID)(intptr_t)FBO.getTexture(), viewportS, ImVec2(0, 1), ImVec2(1, 0));
		ImGui::End();

		ImGui::Begin("File Manager");
			if (ImGui::Button("Add Quad")) {
				entities.emplace_back(std::format("Entity {}", entities.size() + 1), 0.0f, 0.0f, 0.3f, 0.3f, &brickTexture);
				selectedID = entities.back().getID();
			}

			for (int i = 0; i < entities.size(); i++) {
				bool isSelected = entities.at(i).getID() == selectedID;

				if (ImGui::Selectable(entities.at(i).getName().c_str(), isSelected)) {
					selectedID = entities.at(i).getID();
				}
			}
		ImGui::End();

		ImGui::Begin("Inspector");
			Entity* selectedEntity{nullptr};

			for (int i = 0; i < entities.size(); i++) {
				if (entities.at(i).getID() == selectedID) {
					selectedEntity = &entities.at(i);
				}
			}

			if (selectedEntity != nullptr) {
				ImGui::Text((selectedEntity->getName()).c_str());
				ImGui::DragFloat("X Position:", &selectedEntity->getX(), 0.01f);
				ImGui::DragFloat("Y Position:", &selectedEntity->getY(), 0.01f);

				ImGui::DragFloat("Width:", &selectedEntity->getWidth(), 0.01f);
				ImGui::DragFloat("Height:", &selectedEntity->getHeight(), 0.01f);

				if (ImGui::Button(std::format("Delete {}", selectedEntity->getName()).c_str())) {
					selectedEntity->deleteEntity();
					selectedID = 0;
				}

				if (ImGui::Button("Load texture")) {
					std::string texturePath = openFileDialog("PNG Files (*.png)\0*.png\0All Files (*.*)\0*.*\0");
				}
			}
			else {
				ImGui::Text("Entity not selected");
			}
		ImGui::End();

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		std::erase_if(entities, [](const Entity& e) {
			return e.isDead();
			});

		window.swapBuffers(); // Swap the buffers (the front buffer is what we currently see, and the back buffer is what will be displayed on the next frame). This prevents the user from seeing the frame being drawn in real time, showing a pre-rendered frame instead
		window.pollEvents(); // Check if any events were triggered (such as keyboard input, etc.), update the window state, and invoke the corresponding functions (which can be registered via callback methods)
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	return 0;
}