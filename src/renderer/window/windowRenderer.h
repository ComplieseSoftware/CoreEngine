#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Window {
public:
	~Window();

	void init(const int width, const int height, const std::string& title);
	void swapBuffers() const;
	void pollEvents() const;
	void setShouldClose(const bool shClose);
	void close();
	void setIcon(const std::string& iconPath);
	void setMaximizeWindow() const;

	GLFWwindow* getWindow() const;

	bool getShouldClose() const;

private:
	GLFWwindow* m_window{ nullptr };
};