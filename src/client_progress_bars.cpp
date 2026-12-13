#include "client_progress_bars.h"

#include "utils.h"

#include <CHud.h>
#include <CSprite2d.h>
#include <CRect.h>
#include <CRGBA.h>
#include <MinHook.h>
#include <RenderWare.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <format>
#include <mutex>
#include <rwplcore.h>

namespace ClientProgressBars {
namespace {

	constexpr float COORDINATE_WIDTH = 640.0f;
	constexpr float COORDINATE_HEIGHT = 448.0f;
	constexpr float MAX_BORDER_SIZE = 8.0f;

	constexpr float LERP_RATE = 12.0f;       // 1/s, so about 95% of the way in 0.25 s
	constexpr float MAX_FRAME_DELTA = 0.1f;  // clamp after alt-tab or a load stall

	struct BarState : BarConfig {
		bool active = false;
		float displayValue = 0.0f;           // what is drawn; equals value unless FLAG_LERP
	};

	std::array<BarState, MAX_CLIENT_PROGRESS_BARS> g_Bars {};
	std::mutex g_BarsMutex;
	using HudDraw_t = void(__cdecl*)();
	HudDraw_t g_OriginalHudDraw = nullptr;
	bool g_HookInstalled = false;

	float RangeMin(const BarConfig& bar)
	{
		return (bar.flags & FLAG_CUSTOM_RANGE) ? bar.minValue : 0.0f;
	}

	void AdvanceLerp(std::array<BarState, MAX_CLIENT_PROGRESS_BARS>& bars)
	{
		using Clock = std::chrono::steady_clock;
		static Clock::time_point last = Clock::now();
		const Clock::time_point now = Clock::now();
		const float dt = std::min(std::chrono::duration<float>(now - last).count(), MAX_FRAME_DELTA);
		last = now;
		const float blend = 1.0f - std::exp(-LERP_RATE * dt);

		for (BarState& bar : bars) {
			if (!bar.active) {
				continue;
			}
			if (!(bar.flags & FLAG_LERP)) {
				bar.displayValue = bar.value;
				continue;
			}
			const float delta = bar.value - bar.displayValue;
			const float snap = (bar.maxValue - RangeMin(bar)) * 0.0005f;
			bar.displayValue = (std::fabs(delta) <= snap) ? bar.value : bar.displayValue + delta * blend;
		}
	}

	CRGBA ToColor(uint32_t color)
	{
		return CRGBA(
			static_cast<uint8_t>((color >> 24) & 0xFF),
			static_cast<uint8_t>((color >> 16) & 0xFF),
			static_cast<uint8_t>((color >> 8) & 0xFF),
			static_cast<uint8_t>(color & 0xFF));
	}

	void DrawBar(const BarState& bar, float scaleX, float scaleY)
	{
		const float x = bar.x * scaleX;
		const float y = bar.y * scaleY;
		const float width = bar.width * scaleX;
		const float height = bar.height * scaleY;
		const float borderX = std::min(bar.borderSize * scaleX, width * 0.5f);
		const float borderY = std::min(bar.borderSize * scaleY, height * 0.5f);

		if (bar.borderSize > 0.0f) {
			CSprite2d::DrawRect(CRect(x, y, x + width, y + height), ToColor(bar.borderColor));
		}

		const float innerX = x + borderX;
		const float innerY = y + borderY;
		const float innerWidth = std::max(0.0f, width - borderX * 2.0f);
		const float innerHeight = std::max(0.0f, height - borderY * 2.0f);
		CSprite2d::DrawRect(CRect(innerX, innerY, innerX + innerWidth, innerY + innerHeight), ToColor(bar.backgroundColor));

		const float rangeMin = RangeMin(bar);
		const float ratio = std::clamp((bar.displayValue - rangeMin) / (bar.maxValue - rangeMin), 0.0f, 1.0f);
		if (ratio <= 0.0f || innerWidth <= 0.0f || innerHeight <= 0.0f) {
			return;
		}

		float fillLeft = innerX;
		float fillTop = innerY;
		float fillRight = innerX + innerWidth;
		float fillBottom = innerY + innerHeight;
		switch (bar.direction) {
		case LEFT:
			fillLeft = fillRight - innerWidth * ratio;
			break;
		case UP:
			fillTop = fillBottom - innerHeight * ratio;
			break;
		case DOWN:
			fillBottom = fillTop + innerHeight * ratio;
			break;
		case RIGHT:
		default:
			fillRight = fillLeft + innerWidth * ratio;
			break;
		}

		CSprite2d::DrawRect(CRect(fillLeft, fillTop, fillRight, fillBottom), ToColor(bar.fillColor));
	}

	void __cdecl HookedHudDraw()
	{
		if (g_OriginalHudDraw) {
			g_OriginalHudDraw();
		}
		Render();
	}

}

bool Initialize()
{
	if (g_HookInstalled) {
		return true;
	}

	const MH_STATUS createStatus = MH_CreateHook(
		reinterpret_cast<void*>(0x58FAE0),
		reinterpret_cast<void*>(&HookedHudDraw),
		reinterpret_cast<void**>(&g_OriginalHudDraw));
	if (createStatus != MH_OK) {
		ClientLog(LogLevel::Error, std::format("ClientProgressBars: Failed to hook CHud::Draw (status={})", static_cast<int>(createStatus)));
		return false;
	}

	const MH_STATUS enableStatus = MH_EnableHook(reinterpret_cast<void*>(0x58FAE0));
	if (enableStatus != MH_OK) {
		MH_RemoveHook(reinterpret_cast<void*>(0x58FAE0));
		g_OriginalHudDraw = nullptr;
		ClientLog(LogLevel::Error, std::format("ClientProgressBars: Failed to enable CHud::Draw hook (status={})", static_cast<int>(enableStatus)));
		return false;
	}

	g_HookInstalled = true;
	return true;
}

void Shutdown()
{
	if (g_HookInstalled) {
		MH_DisableHook(reinterpret_cast<void*>(0x58FAE0));
		MH_RemoveHook(reinterpret_cast<void*>(0x58FAE0));
		g_OriginalHudDraw = nullptr;
		g_HookInstalled = false;
	}
	ClearAll();
}

void Render()
{
	std::array<BarState, MAX_CLIENT_PROGRESS_BARS> bars;
	{
		const std::lock_guard<std::mutex> lock(g_BarsMutex);
		AdvanceLerp(g_Bars);
		bars = g_Bars;
	}

	if (std::none_of(bars.begin(), bars.end(), [](const BarState& bar) { return bar.active && bar.visible; })) {
		return;
	}

	const float screenWidth = static_cast<float>(RsGlobal.maximumWidth);
	const float screenHeight = static_cast<float>(RsGlobal.maximumHeight);
	if (screenWidth <= 0.0f || screenHeight <= 0.0f) {
		return;
	}

	RwRenderStateSet(rwRENDERSTATETEXTURERASTER, nullptr);
	RwRenderStateSet(rwRENDERSTATEZTESTENABLE, reinterpret_cast<void*>(FALSE));
	RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, reinterpret_cast<void*>(FALSE));
	RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, reinterpret_cast<void*>(TRUE));
	RwRenderStateSet(rwRENDERSTATESRCBLEND, reinterpret_cast<void*>(rwBLENDSRCALPHA));
	RwRenderStateSet(rwRENDERSTATEDESTBLEND, reinterpret_cast<void*>(rwBLENDINVSRCALPHA));

	const float scaleX = screenWidth / COORDINATE_WIDTH;
	const float scaleY = screenHeight / COORDINATE_HEIGHT;
	for (const BarState& bar : bars) {
		if (bar.active && bar.visible) {
			DrawBar(bar, scaleX, scaleY);
		}
	}
}

bool Create(uint8_t barId, const BarConfig& config)
{
	if (barId >= g_Bars.size()
		|| !std::isfinite(config.x) || !std::isfinite(config.y)
		|| !std::isfinite(config.width) || !std::isfinite(config.height)
		|| !std::isfinite(config.value) || !std::isfinite(config.maxValue)
		|| !std::isfinite(config.borderSize)
		|| config.x < 0.0f || config.y < 0.0f
		|| config.width <= 0.0f || config.height <= 0.0f
		|| config.x + config.width > COORDINATE_WIDTH
		|| config.y + config.height > COORDINATE_HEIGHT
		|| !(config.maxValue > RangeMin(config))
		|| config.borderSize < 0.0f || config.borderSize > MAX_BORDER_SIZE
		|| config.direction > DOWN
		|| (config.flags & ~SUPPORTED_FLAGS) != 0
		|| !std::isfinite(config.minValue)) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	static_cast<BarConfig&>(bar) = config;
	bar.value = std::clamp(config.value, 0.0f, config.maxValue);
	bar.active = true;
	return true;
}

bool SetValue(uint8_t barId, float value)
{
	if (barId >= g_Bars.size() || !std::isfinite(value)) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.value = std::clamp(value, 0.0f, bar.maxValue);
	return true;
}

bool SetVisible(uint8_t barId, bool visible)
{
	if (barId >= g_Bars.size()) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.visible = visible;
	return true;
}

bool Destroy(uint8_t barId)
{
	if (barId >= g_Bars.size()) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	if (!g_Bars[barId].active) {
		return false;
	}
	g_Bars[barId] = {};
	return true;
}

void ClearAll()
{
	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	g_Bars.fill({});
}

}
