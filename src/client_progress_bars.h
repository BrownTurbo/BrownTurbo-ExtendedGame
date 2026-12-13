#pragma once

#include <cstdint>

namespace ClientProgressBars {

constexpr uint8_t MAX_CLIENT_PROGRESS_BARS = 64;

enum Direction : uint8_t {
	RIGHT = 0,
	LEFT = 1,
	UP = 2,
	DOWN = 3,
	RADIAL_CW = 4,
	RADIAL_CCW = 5
};

enum Flags : uint8_t {
	FLAG_GRADIENT     = 1 << 0, // reserved
	FLAG_LABEL        = 1 << 1, // reserved
	FLAG_RADIAL       = 1 << 2, // reserved
	FLAG_AUTOFILL     = 1 << 3, // reserved
	FLAG_BLINK        = 1 << 4, // reserved
	FLAG_CUSTOM_RANGE = 1 << 5,
	FLAG_LERP         = 1 << 6
};

constexpr uint8_t SUPPORTED_FLAGS = FLAG_CUSTOM_RANGE | FLAG_LERP;

struct BarConfig {
	float x = 0.0f;
	float y = 0.0f;
	float width = 0.0f;
	float height = 0.0f;
	float value = 0.0f;
	float maxValue = 100.0f;
	float minValue = 0.0f;
	float borderSize = 1.0f;
	uint32_t fillColor = 0xE74C3CFF;
	uint32_t backgroundColor = 0x00000080;
	uint32_t borderColor = 0x000000FF;
	uint8_t direction = RIGHT;
	bool visible = true;
	uint8_t flags = 0;
};

bool Initialize();
void Shutdown();
void Render();

bool Create(uint8_t barId, const BarConfig& config);
bool SetValue(uint8_t barId, float value);
bool SetVisible(uint8_t barId, bool visible);
bool Destroy(uint8_t barId);
void ClearAll();

}
