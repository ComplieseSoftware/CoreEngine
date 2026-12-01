#pragma once
#include <cstdint>

class Framebuffer {
public:
	~Framebuffer();

	void init(int height, int width);
	void unbind();
	void bind();
	void resize(int newWidth, int newHeight);

	void disable();

	int getWidth();
	int getHeight();

	uint32_t getTexture();
private:
	uint32_t m_FBO{};
	uint32_t m_textureID{};

	int m_widthFBO{};
	int m_heightFBO{};
};