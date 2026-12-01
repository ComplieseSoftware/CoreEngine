#pragma once
#include <string>

#include "renderer/textures/Texture2D.h"

class Entity {
public:
	Entity(const std::string& aName, float aX, float aY, float aWidth, float aHeight, Texture2D* aTexture);

	void deleteEntity();
	void setTexture(const std::string& path);

	bool isDead() const;

	float& getX();
	float& getY();

	float& getWidth();
	float& getHeight();

	int& getID();
	int& getGlobalID();

	std::string getName();
	Texture2D* getTexture();
private:
	inline static int s_id{}; //Global ID for counter
	int m_id{}; //Local ID

	bool m_isDead{ false };

	float m_x{};
	float m_y{};

	float m_width{};
	float m_height{};

	std::string m_name{};
	Texture2D* m_texture{nullptr};
};