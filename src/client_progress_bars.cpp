#include "client_progress_bars.h"

#include "utils.h"

#include <game_sa/CFont.h>
#include <game_sa/CHud.h>
#include <game/CRGBA.h>
#include <game_sa/CRect.h>
#include <game_sa/CSprite2d.h>
#include <MinHook.h>
#include <RenderWare.h>
#include <rwplcore.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <format>
#include <mutex>
#include <numbers>
#include <string>
#include <vector>

namespace ClientProgressBars {
namespace {

	constexpr float COORDINATE_WIDTH = 640.0f;
	constexpr float COORDINATE_HEIGHT = 448.0f;
	constexpr float MAX_BORDER_SIZE = 8.0f;
	constexpr int RADIAL_MAX_SEGMENTS = 72;

	constexpr float LERP_RATE = 12.0f;
	constexpr float MAX_FRAME_DELTA = 0.1f;

	struct BarState : BarConfig {
		bool active = false;
		float displayValue = 0.0f;
		float blinkTimer = 0.0f;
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

	void NormalizeRadialFlags(BarConfig& bar)
	{
		if (bar.direction == RADIAL_CW || bar.direction == RADIAL_CCW) {
			bar.flags |= FLAG_RADIAL;
			bar.radialClockwise = (bar.direction == RADIAL_CW);
		} else if (bar.flags & FLAG_RADIAL) {
			bar.radialClockwise = (bar.direction != LEFT && bar.direction != UP);
		}
	}

	void AdvanceAnimations(std::array<BarState, MAX_CLIENT_PROGRESS_BARS>& bars)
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

			const float rangeMin = RangeMin(bar);
			const float span = bar.maxValue - rangeMin;

			if ((bar.flags & FLAG_AUTOFILL) && std::isfinite(bar.autoFillRate) && bar.autoFillRate != 0.0f && span > 0.0f) {
				bar.value += bar.autoFillRate * dt;
				if (bar.autoFillLoop) {
					bar.value = rangeMin + std::fmod(bar.value - rangeMin, span);
					if (bar.value < rangeMin) {
						bar.value += span;
					}
				} else {
					bar.value = std::clamp(bar.value, rangeMin, bar.maxValue);
				}
			}

			if (bar.flags & FLAG_BLINK) {
				bar.blinkTimer += dt;
				if (bar.blinkTimer > 3600.0f) {
					bar.blinkTimer = std::fmod(bar.blinkTimer, std::max(0.1f, bar.blinkInterval));
				}
			} else {
				bar.blinkTimer = 0.0f;
			}

			if (!(bar.flags & FLAG_LERP)) {
				bar.displayValue = bar.value;
				continue;
			}
			const float delta = bar.value - bar.displayValue;
			const float snap = span * 0.0005f;
			bar.displayValue = (std::fabs(delta) <= snap) ? bar.value : bar.displayValue + delta * blend;
		}
	}

	bool IsBlinkVisible(const BarState& bar)
	{
		if (!(bar.flags & FLAG_BLINK)) {
			return true;
		}
		if (bar.blinkThreshold >= 0.0f && bar.value > bar.blinkThreshold) {
			return true;
		}
		const float halfPeriod = std::max(0.05f, bar.blinkInterval * 0.5f);
		const int phase = static_cast<int>(bar.blinkTimer / halfPeriod);
		return (phase % 2) == 0;
	}

	CRGBA ToColor(uint32_t color)
	{
		return CRGBA(
			static_cast<uint8_t>((color >> 24) & 0xFF),
			static_cast<uint8_t>((color >> 16) & 0xFF),
			static_cast<uint8_t>((color >> 8) & 0xFF),
			static_cast<uint8_t>(color & 0xFF));
	}

	uint32_t LerpColor(uint32_t c0, uint32_t c1, float t)
	{
		const float u = std::clamp(t, 0.0f, 1.0f);
		auto lerpChannel = [c0, c1, u](int shift) -> uint32_t {
			const float a = static_cast<float>((c0 >> shift) & 0xFF);
			const float b = static_cast<float>((c1 >> shift) & 0xFF);
			return static_cast<uint32_t>(std::round(a + (b - a) * u)) & 0xFF;
		};
		return (lerpChannel(24) << 24)
			| (lerpChannel(16) << 16)
			| (lerpChannel(8) << 8)
			| lerpChannel(0);
	}

	void SetupIm2DVertex(RwIm2DVertex& v, float x, float y, uint32_t rgba)
	{
		const float z = CSprite2d::NearScreenZ;
		const float rhw = (CSprite2d::RecipNearClip > 0.0f) ? CSprite2d::RecipNearClip : 1.0f;
		RwIm2DVertexSetScreenX(&v, x);
		RwIm2DVertexSetScreenY(&v, y);
		RwIm2DVertexSetScreenZ(&v, z);
		RwIm2DVertexSetRecipCameraZ(&v, rhw);
		RwIm2DVertexSetU(&v, 0.0f, rhw);
		RwIm2DVertexSetV(&v, 0.0f, rhw);
		RwIm2DVertexSetIntRGBA(&v,
			static_cast<RwUInt8>((rgba >> 24) & 0xFF),
			static_cast<RwUInt8>((rgba >> 16) & 0xFF),
			static_cast<RwUInt8>((rgba >> 8) & 0xFF),
			static_cast<RwUInt8>(rgba & 0xFF));
	}

	void DrawGradientQuad(float left, float top, float right, float bottom,
		uint32_t topLeft, uint32_t topRight, uint32_t bottomLeft, uint32_t bottomRight)
	{
		RwIm2DVertex verts[4] {};
		SetupIm2DVertex(verts[0], left, top, topLeft);
		SetupIm2DVertex(verts[1], right, top, topRight);
		SetupIm2DVertex(verts[2], left, bottom, bottomLeft);
		SetupIm2DVertex(verts[3], right, bottom, bottomRight);
		RwIm2DRenderPrimitive(rwPRIMTYPETRISTRIP, verts, 4);
	}

	void DrawRadialRingArc(float cx, float cy, float outerRx, float outerRy,
		float innerRx, float innerRy, float startDeg, float sweepDeg,
		uint32_t startColor, uint32_t endColor, bool gradient)
	{
		const float absSweep = std::fabs(sweepDeg);
		if (absSweep <= 0.01f || outerRx <= 0.0f || outerRy <= 0.0f) {
			return;
		}

		const int segments = std::max(8, static_cast<int>(std::ceil((absSweep / 360.0f) * RADIAL_MAX_SEGMENTS)));
		std::vector<RwIm2DVertex> verts(static_cast<size_t>(segments + 1) * 2);

		constexpr float degToRad = std::numbers::pi_v<float> / 180.0f;
		for (int i = 0; i <= segments; ++i) {
			const float t = static_cast<float>(i) / static_cast<float>(segments);
			const float rad = (startDeg + sweepDeg * t) * degToRad;
			const float cosA = std::cos(rad);
			const float sinA = std::sin(rad);
			const uint32_t col = gradient ? LerpColor(startColor, endColor, t) : startColor;

			SetupIm2DVertex(verts[static_cast<size_t>(i) * 2], cx + cosA * outerRx, cy + sinA * outerRy, col);
			SetupIm2DVertex(verts[static_cast<size_t>(i) * 2 + 1], cx + cosA * innerRx, cy + sinA * innerRy, col);
		}

		RwIm2DRenderPrimitive(rwPRIMTYPETRISTRIP, verts.data(), static_cast<RwInt32>(verts.size()));
	}

	void DrawRadialBar(const BarState& bar, float scaleX, float scaleY, float ratio)
	{
		const float x = bar.x * scaleX;
		const float y = bar.y * scaleY;
		const float width = bar.width * scaleX;
		const float height = bar.height * scaleY;
		const float outerRx = width * 0.5f;
		const float outerRy = height * 0.5f;
		const float cx = x + outerRx;
		const float cy = y + outerRy;

		const float borderX = std::min(bar.borderSize * scaleX, outerRx * 0.45f);
		const float borderY = std::min(bar.borderSize * scaleY, outerRy * 0.45f);

		const float trackOuterRx = std::max(0.0f, outerRx - borderX);
		const float trackOuterRy = std::max(0.0f, outerRy - borderY);

		float thicknessX = (bar.radialThickness > 0.0f) ? (bar.radialThickness * scaleX) : (trackOuterRx * 0.30f);
		float thicknessY = (bar.radialThickness > 0.0f) ? (bar.radialThickness * scaleY) : (trackOuterRy * 0.30f);
		thicknessX = std::min(std::max(thicknessX, 1.0f), trackOuterRx);
		thicknessY = std::min(std::max(thicknessY, 1.0f), trackOuterRy);

		const float trackInnerRx = std::max(0.0f, trackOuterRx - thicknessX);
		const float trackInnerRy = std::max(0.0f, trackOuterRy - thicknessY);

		if (bar.borderSize > 0.0f) {
			DrawRadialRingArc(cx, cy, outerRx, outerRy, trackOuterRx, trackOuterRy,
				0.0f, 360.0f, bar.borderColor, bar.borderColor, false);
			if (trackInnerRx > borderX && trackInnerRy > borderY) {
				DrawRadialRingArc(cx, cy, trackInnerRx, trackInnerRy,
					std::max(0.0f, trackInnerRx - borderX), std::max(0.0f, trackInnerRy - borderY),
					0.0f, 360.0f, bar.borderColor, bar.borderColor, false);
			}
		}

		DrawRadialRingArc(cx, cy, trackOuterRx, trackOuterRy, trackInnerRx, trackInnerRy,
			0.0f, 360.0f, bar.backgroundColor, bar.backgroundColor, false);

		if (ratio > 0.0f) {
			const float sweep = (bar.radialClockwise ? 360.0f : -360.0f) * ratio;
			const bool hasGrad = (bar.flags & FLAG_GRADIENT) != 0;
			const uint32_t endCol = hasGrad ? LerpColor(bar.fillColor, bar.fillColorEnd, ratio) : bar.fillColor;
			DrawRadialRingArc(cx, cy, trackOuterRx, trackOuterRy, trackInnerRx, trackInnerRy,
				bar.radialStartAngle, sweep, bar.fillColor, endCol, hasGrad);
		}
	}

	std::string FormatNumber(float v)
	{
		if (std::fabs(v - std::round(v)) < 0.05f) {
			return std::format("{}", static_cast<int>(std::round(v)));
		}
		return std::format("{:.1f}", v);
	}

	void ReplaceAllTokens(std::string& str, const std::string& token, const std::string& value)
	{
		size_t pos = 0;
		while ((pos = str.find(token, pos)) != std::string::npos) {
			str.replace(pos, token.size(), value);
			pos += value.size();
		}
	}

	std::string FormatBarLabel(const BarState& bar, float ratio)
	{
		std::string text = bar.label.empty() ? "{pct}%" : bar.label;
		ReplaceAllTokens(text, "{val}", FormatNumber(bar.displayValue));
		ReplaceAllTokens(text, "{max}", FormatNumber(bar.maxValue));
		ReplaceAllTokens(text, "{min}", FormatNumber(RangeMin(bar)));
		ReplaceAllTokens(text, "{pct}", std::format("{}", static_cast<int>(std::round(ratio * 100.0f))));
		return text;
	}

	void ApplyBarRenderStates()
	{
		RwRenderStateSet(rwRENDERSTATETEXTURERASTER, nullptr);
		RwRenderStateSet(rwRENDERSTATEZTESTENABLE, reinterpret_cast<void*>(FALSE));
		RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, reinterpret_cast<void*>(FALSE));
		RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, reinterpret_cast<void*>(TRUE));
		RwRenderStateSet(rwRENDERSTATESRCBLEND, reinterpret_cast<void*>(rwBLENDSRCALPHA));
		RwRenderStateSet(rwRENDERSTATEDESTBLEND, reinterpret_cast<void*>(rwBLENDINVSRCALPHA));
		RwRenderStateSet(rwRENDERSTATESHADEMODE, reinterpret_cast<void*>(rwSHADEMODEGOURAUD));
	}

	bool DrawBarLabel(const BarState& bar, float scaleX, float scaleY, float ratio)
	{
		if (!(bar.flags & FLAG_LABEL)) {
			return false;
		}

		const std::string text = FormatBarLabel(bar, ratio);
		if (text.empty()) {
			return false;
		}

		const float x = bar.x * scaleX;
		const float y = bar.y * scaleY;
		const float width = bar.width * scaleX;
		const float height = bar.height * scaleY;
		const bool isRadial = (bar.flags & FLAG_RADIAL) != 0;

		float maxTextWidth = 1.0f;
		float autoScaleH = 0.32f;

		if (isRadial) {
			const float outerRx = width * 0.5f;
			const float outerRy = height * 0.5f;
			const float borderX = std::min(bar.borderSize * scaleX, outerRx * 0.45f);
			const float borderY = std::min(bar.borderSize * scaleY, outerRy * 0.45f);
			const float trackOuterRx = std::max(0.0f, outerRx - borderX);
			const float trackOuterRy = std::max(0.0f, outerRy - borderY);
			const float thicknessX = std::clamp(
				(bar.radialThickness > 0.0f) ? (bar.radialThickness * scaleX) : (trackOuterRx * 0.30f),
				1.0f, std::max(1.0f, trackOuterRx));
			const float thicknessY = std::clamp(
				(bar.radialThickness > 0.0f) ? (bar.radialThickness * scaleY) : (trackOuterRy * 0.30f),
				1.0f, std::max(1.0f, trackOuterRy));
			const float innerRx = std::max(0.0f, trackOuterRx - thicknessX);
			const float innerRy = std::max(0.0f, trackOuterRy - thicknessY);

			const bool hasInnerHole = (innerRx > 4.0f * scaleX && innerRy > 4.0f * scaleY);
			const float availRx = hasInnerHole ? innerRx : trackOuterRx;
			const float availRy = hasInnerHole ? innerRy : trackOuterRy;

			maxTextWidth = std::max(1.0f, availRx * 1.50f);
			const float availHeightUnits = (availRy * 2.0f) / std::max(0.001f, scaleY);
			autoScaleH = std::clamp(availHeightUnits * 0.017f, 0.22f, 0.65f);
		} else {
			const float padX = std::max(3.0f * scaleX, (bar.borderSize + 2.0f) * scaleX);
			maxTextWidth = std::max(1.0f, width - 2.0f * padX);
			const float innerHeightUnits = std::max(1.0f, bar.height - 2.0f * bar.borderSize);
			autoScaleH = std::clamp(innerHeightUnits * 0.030f, 0.30f, 0.75f);
		}

		const float baseScale = (bar.labelScale > 0.0f) ? bar.labelScale : autoScaleH;
		float fontW = baseScale * 0.48f * scaleX;
		float fontH = baseScale * scaleY;

		CFont::SetBackground(false, false);
		CFont::SetProportional(true);
		CFont::SetSlant(0.0f);
		CFont::SetJustify(false);
		CFont::SetFontStyle(FONT_SUBTITLES);
		CFont::SetEdge(1);
		CFont::SetDropShadowPosition(0);
		CFont::SetScale(fontW, fontH);

		char* mutableText = const_cast<char*>(text.c_str());
		const float measuredWidth = CFont::GetStringWidth(mutableText, true, false);
		if (measuredWidth > maxTextWidth && measuredWidth > 0.0f) {
			const float fitRatio = std::clamp(maxTextWidth / measuredWidth, 0.45f, 1.0f);
			fontW *= fitRatio;
			fontH *= (0.5f + 0.5f * fitRatio);
			CFont::SetScale(fontW, fontH);
		}

		const uint8_t alpha = static_cast<uint8_t>(bar.labelColor & 0xFF);
		CFont::SetDropColor(CRGBA(0, 0, 0, alpha));
		CFont::SetColor(ToColor(bar.labelColor));

		// Center visible glyph ink vertically inside the bar bounds.
		const float lineHeight = fontH * 22.0f;
		const float boxCenterX = x + width * 0.5f;
		const float boxCenterY = y + height * 0.5f;
		const float textY = boxCenterY - lineHeight * 0.5f;
		const float padX = std::max(3.0f * scaleX, (bar.borderSize + 2.0f) * scaleX);

		float textX = boxCenterX;
		if (!isRadial && bar.labelAlign == ALIGN_LEFT) {
			CFont::SetOrientation(::ALIGN_LEFT);
			CFont::SetWrapx(std::max(x + padX + 1.0f, x + width - padX));
			textX = x + padX;
		} else if (!isRadial && bar.labelAlign == ALIGN_RIGHT) {
			CFont::SetOrientation(::ALIGN_RIGHT);
			CFont::SetRightJustifyWrap(x + padX);
			textX = x + width - padX;
		} else {
			CFont::SetOrientation(::ALIGN_CENTER);
			CFont::SetCentreSize(std::max(maxTextWidth, 64.0f * scaleX));
			textX = boxCenterX;
		}

		CFont::PrintString(textX, textY, mutableText);
		return true;
	}
	void DrawBar(const BarState& bar, float scaleX, float scaleY)
	{
		if (!IsBlinkVisible(bar)) {
			return;
		}

		const float rangeMin = RangeMin(bar);
		const float ratio = std::clamp((bar.displayValue - rangeMin) / (bar.maxValue - rangeMin), 0.0f, 1.0f);

		if (bar.flags & FLAG_RADIAL) {
			DrawRadialBar(bar, scaleX, scaleY, ratio);
			if (DrawBarLabel(bar, scaleX, scaleY, ratio)) {
				CFont::DrawFonts();
				ApplyBarRenderStates();
			}
			return;
		}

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

		if (ratio > 0.0f && innerWidth > 0.0f && innerHeight > 0.0f) {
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

			if (bar.flags & FLAG_GRADIENT) {
				const uint32_t cStart = bar.fillColor;
				const uint32_t cEnd = LerpColor(bar.fillColor, bar.fillColorEnd, ratio);
				switch (bar.direction) {
				case LEFT:
					DrawGradientQuad(fillLeft, fillTop, fillRight, fillBottom, cEnd, cStart, cEnd, cStart);
					break;
				case UP:
					DrawGradientQuad(fillLeft, fillTop, fillRight, fillBottom, cEnd, cEnd, cStart, cStart);
					break;
				case DOWN:
					DrawGradientQuad(fillLeft, fillTop, fillRight, fillBottom, cStart, cStart, cEnd, cEnd);
					break;
				case RIGHT:
				default:
					DrawGradientQuad(fillLeft, fillTop, fillRight, fillBottom, cStart, cEnd, cStart, cEnd);
					break;
				}
			} else {
				CSprite2d::DrawRect(CRect(fillLeft, fillTop, fillRight, fillBottom), ToColor(bar.fillColor));
			}
		}

		if (DrawBarLabel(bar, scaleX, scaleY, ratio)) {
			CFont::DrawFonts();
			ApplyBarRenderStates();
		}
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
		AdvanceAnimations(g_Bars);
		bars = g_Bars;
	}

	if (std::none_of(bars.begin(), bars.end(), [](const BarState& bar) {
			return bar.active && bar.visible;
		})) {
		return;
	}

	const float screenWidth = static_cast<float>(RsGlobal.maximumWidth);
	const float screenHeight = static_cast<float>(RsGlobal.maximumHeight);
	if (screenWidth <= 0.0f || screenHeight <= 0.0f) {
		return;
	}

	ApplyBarRenderStates();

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
		|| !std::isfinite(config.minValue)
		|| !std::isfinite(config.borderSize)
		|| config.x < 0.0f || config.y < 0.0f
		|| config.width <= 0.0f || config.height <= 0.0f
		|| config.x + config.width > COORDINATE_WIDTH
		|| config.y + config.height > COORDINATE_HEIGHT
		|| !(config.maxValue > RangeMin(config))
		|| config.borderSize < 0.0f || config.borderSize > MAX_BORDER_SIZE
		|| config.direction > RADIAL_CCW
		|| (config.flags & ~SUPPORTED_FLAGS) != 0) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	static_cast<BarConfig&>(bar) = config;
	NormalizeRadialFlags(bar);
	const float rangeMin = RangeMin(bar);
	bar.value = std::clamp(config.value, rangeMin, bar.maxValue);
	bar.displayValue = bar.value;
	bar.blinkTimer = 0.0f;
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
	const float rangeMin = RangeMin(bar);
	bar.value = std::clamp(value, rangeMin, bar.maxValue);
	if (!(bar.flags & FLAG_LERP)) {
		bar.displayValue = bar.value;
	}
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

bool SetLabel(uint8_t barId, const std::string& label, uint32_t color, float scale, uint8_t align)
{
	if (barId >= g_Bars.size() || label.size() > 63 || !std::isfinite(scale) || scale < 0.0f || scale > 3.0f || align > ALIGN_RIGHT) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.label = label;
	bar.labelColor = color;
	bar.labelScale = scale;
	bar.labelAlign = align;
	if (!label.empty()) {
		bar.flags |= FLAG_LABEL;
	} else {
		bar.flags &= ~FLAG_LABEL;
	}
	return true;
}

bool SetLabelText(uint8_t barId, const std::string& label)
{
	if (barId >= g_Bars.size() || label.size() > 63) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.label = label;
	if (!label.empty()) {
		bar.flags |= FLAG_LABEL;
	}
	return true;
}

bool SetLabelStyle(uint8_t barId, uint32_t color, float scale, uint8_t align)
{
	if (barId >= g_Bars.size() || !std::isfinite(scale) || scale < 0.0f || scale > 3.0f || align > ALIGN_RIGHT) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.labelColor = color;
	bar.labelScale = scale;
	bar.labelAlign = align;
	return true;
}

bool SetGradient(uint8_t barId, bool enable, uint32_t startColor, uint32_t endColor)
{
	if (barId >= g_Bars.size()) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	if (enable) {
		bar.flags |= FLAG_GRADIENT;
		bar.fillColor = startColor;
		bar.fillColorEnd = endColor;
	} else {
		bar.flags &= ~FLAG_GRADIENT;
	}
	return true;
}

bool SetRadial(uint8_t barId, bool enable, bool clockwise, float thickness, float startAngleDeg)
{
	if (barId >= g_Bars.size() || !std::isfinite(thickness) || thickness < 0.0f || thickness > 320.0f || !std::isfinite(startAngleDeg)) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	if (enable) {
		bar.flags |= FLAG_RADIAL;
		bar.radialClockwise = clockwise;
		bar.radialThickness = thickness;
		bar.radialStartAngle = startAngleDeg;
		bar.direction = clockwise ? RADIAL_CW : RADIAL_CCW;
	} else {
		bar.flags &= ~FLAG_RADIAL;
		if (bar.direction == RADIAL_CW || bar.direction == RADIAL_CCW) {
			bar.direction = RIGHT;
		}
	}
	return true;
}

bool SetAutoFill(uint8_t barId, bool enable, bool loop, float ratePerSecond)
{
	if (barId >= g_Bars.size() || !std::isfinite(ratePerSecond) || std::fabs(ratePerSecond) > 1.0e6f) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	if (enable) {
		bar.flags |= FLAG_AUTOFILL;
		bar.autoFillLoop = loop;
		bar.autoFillRate = ratePerSecond;
	} else {
		bar.flags &= ~FLAG_AUTOFILL;
	}
	return true;
}

bool SetBlink(uint8_t barId, bool enable, float intervalSeconds, float threshold)
{
	if (barId >= g_Bars.size() || !std::isfinite(intervalSeconds) || intervalSeconds < 0.34f || !std::isfinite(threshold)) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	if (enable) {
		bar.flags |= FLAG_BLINK;
		bar.blinkInterval = intervalSeconds;
		bar.blinkThreshold = threshold;
		bar.blinkTimer = 0.0f;
	} else {
		bar.flags &= ~FLAG_BLINK;
		bar.blinkTimer = 0.0f;
	}
	return true;
}

bool SetPosition(uint8_t barId, float x, float y, float width, float height)
{
	if (barId >= g_Bars.size()
		|| !std::isfinite(x) || !std::isfinite(y)
		|| !std::isfinite(width) || !std::isfinite(height)
		|| x < 0.0f || y < 0.0f
		|| width <= 0.0f || height <= 0.0f
		|| x + width > COORDINATE_WIDTH
		|| y + height > COORDINATE_HEIGHT) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	bar.x = x;
	bar.y = y;
	bar.width = width;
	bar.height = height;
	return true;
}

bool SetStyle(uint8_t barId, uint8_t direction, uint32_t fillColor, uint32_t bgColor, uint32_t borderColor, float borderSize, uint8_t flags)
{
	if (barId >= g_Bars.size()
		|| direction > RADIAL_CCW
		|| !std::isfinite(borderSize) || borderSize < 0.0f || borderSize > MAX_BORDER_SIZE
		|| (flags & ~SUPPORTED_FLAGS) != 0) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	BarState& bar = g_Bars[barId];
	const float newRangeMin = (flags & FLAG_CUSTOM_RANGE) ? bar.minValue : 0.0f;
	if (!bar.active || !(bar.maxValue > newRangeMin)) {
		return false;
	}
	bar.direction = direction;
	bar.fillColor = fillColor;
	bar.backgroundColor = bgColor;
	bar.borderColor = borderColor;
	bar.borderSize = borderSize;
	constexpr uint8_t kPreservedFeatureFlags = FLAG_LABEL | FLAG_GRADIENT | FLAG_AUTOFILL | FLAG_BLINK;
	bar.flags = (bar.flags & kPreservedFeatureFlags) | (flags & ~kPreservedFeatureFlags);
	// bar.value = std::clamp(bar.value, newRangeMin, bar.maxValue);
	// bar.displayValue = std::clamp(bar.displayValue, newRangeMin, bar.maxValue);
	NormalizeRadialFlags(bar);
	const float rangeMin = RangeMin(bar);
	bar.value = std::clamp(bar.value, rangeMin, bar.maxValue);
	bar.displayValue = std::clamp(bar.displayValue, rangeMin, bar.maxValue);
	return true;
}

bool GetConfig(uint8_t barId, BarConfig& outConfig, float* outDisplayValue)
{
	if (barId >= g_Bars.size()) {
		return false;
	}

	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	const BarState& bar = g_Bars[barId];
	if (!bar.active) {
		return false;
	}
	outConfig = static_cast<const BarConfig&>(bar);
	if (outDisplayValue) {
		*outDisplayValue = bar.displayValue;
	}
	return true;
}

void ClearAll()
{
	const std::lock_guard<std::mutex> lock(g_BarsMutex);
	g_Bars.fill({});
}

}
