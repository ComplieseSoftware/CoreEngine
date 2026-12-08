#pragma once

#include <glad/glad.h>
#include <string>

#include "stb_image/stb_image.h"
#include "logger/logger.h"

class Texture2D {
public:
	Texture2D(const Texture2D&) = delete;
	Texture2D& operator=(const Texture2D&) = delete;

	Texture2D() = default;
	~Texture2D();

	void loadTexture2D(const std::string& picPath);
	void imageFree2D() const;
	void bindTexture2D() const;
	void disable();

	int getTextureID() const;
	int getHeight() const;
	int getWidth() const;
private:
	uint32_t m_texture{};

	int m_width{};
	int m_height{};
	int m_nrChannels{};
	unsigned char* m_data{};
};