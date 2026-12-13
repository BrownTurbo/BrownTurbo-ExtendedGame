#pragma once

#include <cstdint>
#include <string>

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

enum LabelAlign : uint8_t {
	ALIGN_CENTER = 0,
	ALIGN_LEFT = 1,
	ALIGN_RIGHT = 2
};

enum Flags : uint8_t {
	FLAG_GRADIENT = 1 << 0,
	FLAG_LABEL = 1 << 1,
	FLAG_RADIAL = 1 << 2,
	FLAG_AUTOFILL = 1 << 3,
	FLAG_BLINK = 1 << 4,
	FLAG_CUSTOM_RANGE = 1 << 5,
	FLAG_LERP = 1 << 6
};

constexpr uint8_t SUPPORTED_FLAGS = FLAG_GRADIENT
	| FLAG_LABEL
	| FLAG_RADIAL
	| FLAG_AUTOFILL
	| FLAG_BLINK
	| FLAG_CUSTOM_RANGE
	| FLAG_LERP;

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
	uint32_t fillColorEnd = 0x2ECC71FF;
	uint32_t backgroundColor = 0x00000080;
	uint32_t borderColor = 0x000000FF;
	uint8_t direction = RIGHT;
	bool visible = true;
	uint8_t flags = 0;

	std::string label;
	uint32_t labelColor = 0xFFFFFFFF;
	float labelScale = 0.0f;
	uint8_t labelAlign = ALIGN_CENTER;

	float radialThickness = 0.0f;
	float radialStartAngle = -90.0f;
	bool radialClockwise = true;

	float autoFillRate = 20.0f;
	bool autoFillLoop = false;

	float blinkInterval = 0.5f;
	float blinkThreshold = -1.0f;
};

bool Initialize();
void Shutdown();
void Render();

bool Create(uint8_t barId, const BarConfig& config);
bool SetValue(uint8_t barId, float value);
bool SetVisible(uint8_t barId, bool visible);
bool Destroy(uint8_t barId);
bool SetLabel(uint8_t barId, const std::string& label, uint32_t color, float scale, uint8_t align);
bool SetLabelText(uint8_t barId, const std::string& label);
bool SetLabelStyle(uint8_t barId, uint32_t color, float scale, uint8_t align);
bool SetGradient(uint8_t barId, bool enable, uint32_t startColor, uint32_t endColor);
bool SetRadial(uint8_t barId, bool enable, bool clockwise, float thickness, float startAngleDeg);
bool SetAutoFill(uint8_t barId, bool enable, bool loop, float ratePerSecond);
bool SetBlink(uint8_t barId, bool enable, float intervalSeconds, float threshold);
bool SetPosition(uint8_t barId, float x, float y, float width, float height);
bool SetStyle(uint8_t barId, uint8_t direction, uint32_t fillColor, uint32_t bgColor, uint32_t borderColor, float borderSize, uint8_t flags);
bool GetConfig(uint8_t barId, BarConfig& outConfig, float* outDisplayValue = nullptr);
void ClearAll();

}