#pragma once

#include <glad/glad.h>
#include <string>

#include "../../../Dependencies/stb_image/stb_image.h"
#include "logger/logger.h"

class Texture2D {
public:
	~Texture2D();

	void loadTexture2D(const std::string& picPath);
	void imageFree2D() const;
	void bindTexture2D() const;
	void disable();

	int getTextureID() const;
private:
	uint32_t m_texture{};

	int m_width, m_height, m_nrChannels;
	unsigned char* m_data{};
};