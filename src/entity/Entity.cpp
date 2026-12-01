#include <string>

#include "Entity.h"
#include "logger/Logger.h"
#include "renderer/textures/Texture2D.h"

Entity::Entity(const std::string& aName, float aX, float aY, float aWidth, float aHeight, Texture2D* aTexture) {
	if (aName.empty()) {
		Logger::warn("The name for the Entity class object was not set, so the object will use its ID as its name");
	}
	if ((*aTexture).getTextureID() == 0) {
		Logger::warn("No texture has been set for the Entity-class object, so the object's color could be anything");
	}

	m_name = aName;
	m_x = aX;
	m_y = aY;
	m_width = aWidth;
	m_height = aHeight;
	m_texture = aTexture;

	s_id++;
	m_id = s_id;
}

void Entity::deleteEntity() {
	m_isDead = true;
}

void Entity::setTexture(const std::string& path) {
	m_texture->loadTexture2D(path);
}

bool Entity::isDead() const {
	return m_isDead;
}

float& Entity::getHeight() {
	return m_height;
}

float& Entity::getWidth() {
	return m_width;
}

float& Entity::getX() {
	return m_x;
}

float& Entity::getY() {
	return m_y;
}

int& Entity::getID() {
	return m_id;
}

int& Entity::getGlobalID() {
	return s_id;
}

std::string Entity::getName() {
	return m_name;
}

Texture2D* Entity::getTexture() {
	if (m_texture != nullptr) {
		return m_texture;
	}
	else {
		Logger::error("Texture is nullptr");
	}
}