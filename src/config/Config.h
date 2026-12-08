#pragma once

namespace Config {
	inline constexpr const char* engineVersion = "Beta 0.3-dev0.2";
	inline constexpr const char* engineName = "Core Engine 2026";
	inline constexpr const char* engineNameAndVersion = "Core Engine Beta 0.3-dev0.2";

	inline constexpr unsigned short versionMajor = 0;
	inline constexpr unsigned short versionMinor = 0;
	inline constexpr unsigned short versionPatch = 1;

	inline constexpr unsigned short width = 1680;
	inline constexpr unsigned short height = 920;

	inline constexpr const char* buildDate = __DATE__;
	inline constexpr const char* buildTime = __TIME__;
}