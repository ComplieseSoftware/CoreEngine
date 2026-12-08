#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <memory>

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
#include "src/config/Config.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "misc/cpp/imgui_stdlib.h" 

void setEditorFont(int, ImGuiIO&);
void initStyle();

int WIDTH{ 1680 };
int HEIGHT{ 920 };

int main() {
	Window window{};
	Renderer render{};

	Shader gameShaders{};
	Shader uiShaders{};

	Texture2D brickTexture{};
	Texture2D logoTexture{};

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

	initStyle();

	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	ImGui_ImplGlfw_InitForOpenGL(window.getWindow(), true);
	ImGui_ImplOpenGL3_Init("#version 330");

	stbi_set_flip_vertically_on_load(true); // Flip textures vertically on load

	gameShaders.init("Shaders/vertex.vert", "Shaders/fragment.frag"); // Initialize the game shader
	uiShaders.init("Shaders/vertexUI.vert", "Shaders/fragment.frag"); // Initialize the UI shader

	brickTexture.loadTexture2D("materials/brick.png");
	logoTexture.loadTexture2D("materials/coreLogo.png");

	double lastTime = glfwGetTime();

	std::vector<Entity> entities{};
	std::vector<std::unique_ptr<Texture2D>> textures{};

	int selectedID{};
	int editorFontSize{ 1 };
	float masterVolume{ 0.5f };

	float R{ 0.8f };
	float G{ 0.8f };
	float B{ 0.9f };
	float Alpha{ 1.0f };

	bool showSettings{ false };
	bool showAbout{ false };

	bool activeVSync{ true };
	bool showFPS{ true };
	bool showDT{ true };

	render.setClearColor(R, G, B, Alpha); // Set the background color
	setEditorFont(16, io);

	while (!window.getShouldClose()) { // After each iteration, check if a command to close the window was received; if so, execute the functions in the loop:
		FBO.bind(); //We bind an FBO in order to render entities and subsequently display them in the viewport.

		render.clear(); // Clear the screen
		gameShaders.setFloat("screenHalf", (float)FBO.getHeight() / FBO.getWidth()); // Pass a parameter to the shader to prevent horizontal stretching

		for (int i = 0; i < entities.size(); i++) {
			render.drawEntity(entities.at(i), gameShaders);
		}

		FBO.unbind();

		if (WIDTH > 0 && HEIGHT > 0) {
			glViewport(0, 0, WIDTH, HEIGHT);
		}

		render.clear(); // Clear the screen

		double currentTime = glfwGetTime();
		float dt = static_cast<float>(currentTime - lastTime); // Get deltaTime

		std::string dtText = std::to_string(dt) + " - Delta Time";
		std::string fpsText = std::to_string(1.0f / dt) + " - FPS";

		lastTime = currentTime;

		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();

		if (InputKeyboard::isPressed(Key::KEY_ESCAPE)) {
			window.setShouldClose(true);
		}

		ImGui::NewFrame();

		if (ImGui::BeginMainMenuBar()) {
			ImGui::MenuItem("Save");
			ImGui::MenuItem("Settings", nullptr, &showSettings);
			ImGui::MenuItem("Project");
			ImGui::MenuItem("About", nullptr, &showAbout);

			ImGui::EndMainMenuBar();
		}

		ImGui::DockSpaceOverViewport();

		if (showSettings) {
			ImGui::Begin("Settings", &showSettings, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDocking);

			//////////////////////////////

			ImGui::SeparatorText("Graphics");
			if (ImGui::Checkbox("Enable V-Sync", &activeVSync)) {
				render.changeVSync(activeVSync);
			}

			ImGui::Spacing();

			ImGui::Text("Background color");

			if (ImGui::DragFloat("R", &R, 0.1f, 0.0f, 1.0f)) {
				render.setClearColor(R, G, B, Alpha);
			}
			if (ImGui::DragFloat("G", &G, 0.1f, 0.0f, 1.0f)) {
				render.setClearColor(R, G, B, Alpha);
			}
			if (ImGui::DragFloat("B", &B, 0.1f, 0.0f, 1.0f)) {
				render.setClearColor(R, G, B, Alpha);
			}
			if (ImGui::DragFloat("Alpha", &Alpha, 0.1f, 0.0f, 1.0f)) {
				render.setClearColor(R, G, B, Alpha);
			}

			//////////////////////////////

			ImGui::SeparatorText("Audio");
			if (ImGui::DragFloat("General volume", &masterVolume, 0.05f, 0.0f, 1.0f)) {
				AudioEngine2D::setMasterVolume(masterVolume);
			}

			//////////////////////////////

			ImGui::SeparatorText("Editor");
			if (ImGui::DragInt("Font size", &editorFontSize, 1, 1, 7)) {
				io.FontGlobalScale = (float)editorFontSize;
			}

			ImGui::Checkbox("Show FPS", &showFPS);
			ImGui::Checkbox("Show Delta Time", &showDT);

			ImGui::End();
		}

		if (showAbout) {
			ImGui::Begin("About", &showAbout, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDocking);

			ImGui::SetWindowFontScale(2.0f);
			ImGui::Text(Config::engineNameAndVersion);
			ImGui::SetWindowFontScale(1.0f);

			ImGui::Separator();
			ImGui::Spacing();

			if (ImGui::BeginTable("InfoTable", 2)) {
				ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 100.0f);

				ImGui::TableNextRow();
				ImGui::TableNextColumn(); ImGui::TextDisabled("Version:");
				ImGui::TableNextColumn(); ImGui::Text(Config::engineVersion);

				ImGui::TableNextRow();
				ImGui::TableNextColumn(); ImGui::TextDisabled("Build Date:");
				ImGui::TableNextColumn(); ImGui::Text(Config::buildDate);

				ImGui::TableNextRow();
				ImGui::TableNextColumn(); ImGui::TextDisabled("Build Time:");
				ImGui::TableNextColumn(); ImGui::Text(Config::buildTime);

				ImGui::EndTable();
			}

			ImGui::Spacing();
			ImGui::Separator();
			ImGui::Spacing();

			ImGui::PushTextWrapPos(400.0f);
			ImGui::TextDisabled("Lightweight custom 2D/3D game engine written from scratch in modern C++20 and OpenGL 3.3 Core");
			ImGui::Text("© 2026 Core Engine by Compliese. All rights reserved");
			ImGui::PopTextWrapPos();

			ImGui::Spacing();

			ImGui::SameLine();
			if (ImGui::Button("ОК", ImVec2(80, 0))) {
				showAbout = false;
			}

			ImGui::End();
		}

		ImGui::Begin("Stats");
			if (showFPS) {
				ImGui::Text(fpsText.c_str());
			}
			if (showDT) {
				ImGui::Text(dtText.c_str());
			}
		ImGui::End();

		ImGui::Begin("Viewport");
			ImVec2 viewportS = ImGui::GetContentRegionAvail();
			FBO.resize(viewportS.x, viewportS.y);
			ImGui::Image((ImTextureID)(intptr_t)FBO.getTexture(), viewportS, ImVec2(0, 1), ImVec2(1, 0));
		ImGui::End();

		ImGui::Begin("Entity manager");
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
				ImGui::SeparatorText((selectedEntity->getName()).c_str());

				char buf[128];
				strcpy_s(buf, selectedEntity->getName().c_str());

				if (ImGui::InputText("Entity name", buf, sizeof(buf))) {
					selectedEntity->getName() = buf;
				}

				ImGui::Separator();

				ImGui::DragFloat("X Position", &selectedEntity->getX(), 0.01f);
				ImGui::DragFloat("Y Position", &selectedEntity->getY(), 0.01f);

				ImGui::DragFloat("Width", &selectedEntity->getWidth(), 0.01f);
				ImGui::DragFloat("Height", &selectedEntity->getHeight(), 0.01f);

				ImGui::Spacing();

				if (ImGui::Button(std::format("Delete {}", selectedEntity->getName()).c_str())) {
					selectedEntity->deleteEntity();
					selectedID = 0;
				}
				ImGui::Spacing();
				ImGui::Separator();
				ImGui::Spacing();

				ImGui::Text("Selected texture");
				ImGui::Image((ImTextureID)(intptr_t)selectedEntity->getTexture()->getTextureID(), ImVec2(256, 256), ImVec2(0, 1), ImVec2(1, 0));

				ImGui::Spacing();

				if (ImGui::Button("Load texture")) {
					std::string texturePath = openFileDialog("PNG Files (*.png)\0*.png\0All Files (*.*)\0*.*\0");

					if (!texturePath.empty()) {
						std::unique_ptr<Texture2D> texture = std::make_unique<Texture2D>();
						texture->loadTexture2D(texturePath);

						if (texture->getTextureID() == 0) {
							Logger::error("Failed to load texture");
						}
						else {
							textures.push_back(std::move(texture));
							selectedEntity->setTexture(*textures.back().get());
						}
					}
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

void setEditorFont(int size, ImGuiIO& io) {
	io.Fonts->AddFontFromFileTTF("materials/fonts/Roboto-Medium.ttf", size);
}

void initStyle() {
	ImGui::StyleColorsDark();

	ImGuiStyle& style = ImGui::GetStyle();

	style.WindowRounding = 6.0f;
	style.FrameRounding = 3.0f;
	style.WindowBorderSize = 0.0f;
	style.Colors[ImGuiCol_WindowBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(28, 28, 28, 255));
	style.Colors[ImGuiCol_FrameBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(46, 46, 46, 255));
	style.Colors[ImGuiCol_Button] = ImGui::ColorConvertU32ToFloat4(IM_COL32(30, 110, 220, 255));
	style.Colors[ImGuiCol_TabSelected] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
	style.Colors[ImGuiCol_TabDimmedSelected] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
	style.Colors[ImGuiCol_TabDimmed] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
	style.Colors[ImGuiCol_TabDimmedSelected] = ImGui::ColorConvertU32ToFloat4(IM_COL32(20, 20, 20, 255));
}