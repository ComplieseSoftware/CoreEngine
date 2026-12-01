#include <glad/glad.h>

#include "Framebuffer.h"
#include "logger/Logger.h"
#include "renderer/textures/Texture2D.h"

Framebuffer::~Framebuffer() {
	disable();
}

void Framebuffer::init(int bufferWidth, int bufferHeight) {
	if (m_FBO != 0) {
		disable();
	}

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	glGenFramebuffers(1, &m_FBO);
	glBindFramebuffer(GL_FRAMEBUFFER, m_FBO);
	
	glGenTextures(1, &m_textureID);
	glBindTexture(GL_TEXTURE_2D, m_textureID);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Configure texture wrapping. The 1st parameter specifies the texture target (2D, so GL_TEXTURE_2D), the 2nd specifies the option and axis to configure, and the 3rd sets the wrapping mode (we use standard repeating)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, bufferWidth, bufferHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_textureID, 0);

	if (GL_FRAMEBUFFER_COMPLETE != glCheckFramebufferStatus(GL_FRAMEBUFFER)) {
		Logger::fatal("The Core Engine cannot accept FBO settings and launch the Viewport");
		return;
	}
	else {
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	m_heightFBO = bufferHeight;
	m_widthFBO = bufferWidth;
}

void Framebuffer::bind() {
	if (m_FBO != 0) {
		glBindFramebuffer(GL_FRAMEBUFFER, m_FBO);

		glViewport(0, 0, m_widthFBO, m_heightFBO);
	}
	else {
		Logger::error("You attempted to bind a non-existent FBO");
		return;
	}
}

void Framebuffer::unbind() {
	if (m_FBO != 0) {
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	else {
		Logger::error("You attempted to unbind a non-existent FBO");
		return;
	}
}

void Framebuffer::resize(int newWidth, int newHeight) {
	if (newWidth <= 0 || newHeight <= 0) {
		return;
	}
	
	if (newWidth == m_widthFBO && newHeight == m_heightFBO) {
		return;
	}

	init(newWidth, newHeight);
}

void Framebuffer::disable() {
	if (m_FBO != 0 && m_textureID != 0) {
		glDeleteFramebuffers(1, &m_FBO);
		glDeleteTextures(1, &m_textureID);

		m_textureID = 0;
		m_FBO = 0;
	}
	else {
		Logger::warn("You attempted to clear an empty texture or FBO");
		return;
	}
}

uint32_t Framebuffer::getTexture() {
	return m_textureID;
}

int Framebuffer::getWidth() {
	return m_widthFBO;
};

int Framebuffer::getHeight() {
	return m_heightFBO;
};