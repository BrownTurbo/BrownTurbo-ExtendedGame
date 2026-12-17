#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "wanted_star_fx.h"
#include "utils.h"

#include <game_sa/CFont.h>
#include <game/CRGBA.h>
#include <game/CVector.h>
#include <game_sa/CWanted.h>
#include <MinHook.h>
#include <Patch.h>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <format>

namespace WantedStarFX {
namespace {

constexpr float        kTwoPi          = 6.28318530717958647692f;
constexpr std::uint32_t kMinPeriodMs   = 50u;
constexpr int          kMaxEdgeSize    = 16;

using PrintStringFn      = void(__cdecl*)(float, float, const char*);
using FindPlayerWantedFn = CWanted*(__cdecl*)(int);

using AreRequiredFn    = bool(__thiscall*)(CWanted*);
using NumHelisFn       = int(__thiscall*)(CWanted*);
using SetWantedLevelFn = void(__thiscall*)(CWanted*, int);
using NoArgWantedFn    = void(__thiscall*)(CWanted*);
using ReportCrimeNowFn = void(__thiscall*)(CWanted*, int, const CVector*, bool);
using RegisterCrimeFn  = void(__thiscall*)(CWanted*, int, const CVector*, std::uint32_t, bool);
using SetMaxWantedLevelFn = void(__cdecl*)(int);

// Forward declarations for hooks referenced in g_wantedDetours[] and PatchCall
void __cdecl    Hook_PrintStar(float x, float y, const char* text);
void __fastcall Hook_SetWantedLevel(CWanted* self, void* edx, int level);
void __fastcall Hook_SetWantedLevelNoDrop(CWanted* self, void* edx, int level);
void __fastcall Hook_CheatWantedLevel(CWanted* self, void* edx, int level);
void __fastcall Hook_ClearWantedParole(CWanted* self, void* edx);
void __fastcall Hook_ResetWanted(CWanted* self, void* edx);
void __fastcall Hook_ReportCrimeNow(CWanted* self, void* edx, int crimeType, const CVector* pos, bool bCopWitness);
void __fastcall Hook_RegisterCrime(CWanted* self, void* edx, int crimeType, const CVector* pos, std::uint32_t pedId, bool bPoliceDontReallyCare);
void __fastcall Hook_RegisterCrimeImmediate(CWanted* self, void* edx, int crimeType, const CVector* pos, std::uint32_t pedId, bool bPoliceDontReallyCare);
void __fastcall Hook_UpdateWantedLevel(CWanted* self, void* edx);
void __cdecl Hook_SetMaximumWantedLevel(int level);

// Original MinHook trampolines
SetWantedLevelFn g_origSetWantedLevel       = nullptr;
SetWantedLevelFn g_origSetWantedLevelNoDrop = nullptr;
SetWantedLevelFn g_origCheatWantedLevel     = nullptr;
NoArgWantedFn    g_origClearParole          = nullptr;
NoArgWantedFn    g_origReset                = nullptr;
ReportCrimeNowFn g_origReportCrimeNow       = nullptr;
RegisterCrimeFn  g_origRegisterCrime        = nullptr;
RegisterCrimeFn  g_origRegisterCrimeImm     = nullptr;
NoArgWantedFn    g_origUpdateWantedLevel    = nullptr;
SetMaxWantedLevelFn g_origSetMaximumWantedLevel = nullptr;

// Track which CWanted hooks actually succeeded so teardown never touches failed slots
struct DetourEntry {
    std::uintptr_t addr;
    void*          detour;
    void**         orig;
    const char*    name;
    bool           created;
};

DetourEntry g_wantedDetours[] = {
	{ Addresses::Wanted::SetWantedLevel, reinterpret_cast<void*>(&Hook_SetWantedLevel), reinterpret_cast<void**>(&g_origSetWantedLevel), "CWanted::SetWantedLevel", false },
	{ Addresses::Wanted::SetWantedLevelNoDrop, reinterpret_cast<void*>(&Hook_SetWantedLevelNoDrop), reinterpret_cast<void**>(&g_origSetWantedLevelNoDrop), "CWanted::SetWantedLevelNoDrop", false },
	{ Addresses::Wanted::CheatWantedLevel, reinterpret_cast<void*>(&Hook_CheatWantedLevel), reinterpret_cast<void**>(&g_origCheatWantedLevel), "CWanted::CheatWantedLevel", false },
	{ Addresses::Wanted::ClearWantedLevelAndGoOnParole, reinterpret_cast<void*>(&Hook_ClearWantedParole), reinterpret_cast<void**>(&g_origClearParole), "CWanted::ClearWantedLevelAndGoOnParole", false },
	{ Addresses::Wanted::Reset, reinterpret_cast<void*>(&Hook_ResetWanted), reinterpret_cast<void**>(&g_origReset), "CWanted::Reset", false },
	{ Addresses::Wanted::ReportCrimeNow, reinterpret_cast<void*>(&Hook_ReportCrimeNow), reinterpret_cast<void**>(&g_origReportCrimeNow), "CWanted::ReportCrimeNow", false },
	{ Addresses::Wanted::RegisterCrime, reinterpret_cast<void*>(&Hook_RegisterCrime), reinterpret_cast<void**>(&g_origRegisterCrime), "CWanted::RegisterCrime", false },
	{ Addresses::Wanted::RegisterCrime_Immediately, reinterpret_cast<void*>(&Hook_RegisterCrimeImmediate), reinterpret_cast<void**>(&g_origRegisterCrimeImm), "CWanted::RegisterCrime_Immediately", false },
	{ Addresses::Wanted::UpdateWantedLevel, reinterpret_cast<void*>(&Hook_UpdateWantedLevel), reinterpret_cast<void**>(&g_origUpdateWantedLevel), "CWanted::UpdateWantedLevel", false },
	{ Addresses::Wanted::SetMaximumWantedLevel, reinterpret_cast<void*>(&Hook_SetMaximumWantedLevel), reinterpret_cast<void**>(&g_origSetMaximumWantedLevel), "CWanted::SetMaximumWantedLevel", false },
};

// ============================================================================
// Memory Safety Helpers (Win32 VirtualQuery / VirtualProtect)
// ============================================================================
bool IsRangeReadable(std::uintptr_t addr, std::size_t size) noexcept {
    if (addr == 0 || size == 0) return false;
    std::uintptr_t cursor = addr;
    const std::uintptr_t end = addr + size;
    if (end < addr) return false;

    while (cursor < end) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<const void*>(cursor), &mbi, sizeof(mbi)) == 0) {
            return false;
        }
        if (mbi.State != MEM_COMMIT) return false;
        if ((mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) != 0) return false;

        constexpr DWORD kReadableMask =
            PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
            PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        if ((mbi.Protect & kReadableMask) == 0) return false;

        const std::uintptr_t regionEnd =
            reinterpret_cast<std::uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
        if (regionEnd <= cursor) return false;
        cursor = regionEnd;
    }
    return true;
}

bool IsRangeExecutable(std::uintptr_t addr, std::size_t size = 1) noexcept {
    if (addr == 0 || size == 0) return false;
    std::uintptr_t cursor = addr;
    const std::uintptr_t end = addr + size;
    if (end < addr) return false;

    while (cursor < end) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<const void*>(cursor), &mbi, sizeof(mbi)) == 0) {
            return false;
        }
        if (mbi.State != MEM_COMMIT) return false;
        if ((mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) != 0) return false;

        constexpr DWORD kExecMask =
            PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        if ((mbi.Protect & kExecMask) == 0) return false;

        const std::uintptr_t regionEnd =
            reinterpret_cast<std::uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
        if (regionEnd <= cursor) return false;
        cursor = regionEnd;
    }
    return true;
}

bool PatchRel32Call(std::uintptr_t callSite, std::uintptr_t newTarget) noexcept {
    if (!IsRangeReadable(callSite, 5) || newTarget == 0) return false;

    std::uint8_t opcode = 0;
    std::memcpy(&opcode, reinterpret_cast<const void*>(callSite), 1);
    if (opcode != 0xE8) return false;

    const std::intptr_t diff =
        static_cast<std::intptr_t>(newTarget) - static_cast<std::intptr_t>(callSite + 5);
    const std::int32_t rel = static_cast<std::int32_t>(diff);
    if (static_cast<std::intptr_t>(rel) != diff) return false;

    DWORD oldProt = 0;
    auto* patchAddr = reinterpret_cast<void*>(callSite + 1);
    if (!VirtualProtect(patchAddr, sizeof(rel), PAGE_EXECUTE_READWRITE, &oldProt)) {
        return false;
    }

    std::memcpy(patchAddr, &rel, sizeof(rel));

    DWORD ignored = 0;
    VirtualProtect(patchAddr, sizeof(rel), oldProt, &ignored);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<const void*>(callSite), 5);
    return true;
}

// ============================================================================
// Hook Entry Points
// ============================================================================
void __cdecl Hook_PrintStar(float x, float y, const char* text) {
    WantedLvlManager::Instance().OnPrintStar(x, y, text);
}

void __fastcall Hook_SetWantedLevel(CWanted* self, void*, int level) {
    if (const auto orig = g_origSetWantedLevel) {
        orig(self, level);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::None, self, level);
}

void __fastcall Hook_SetWantedLevelNoDrop(CWanted* self, void*, int level) {
    if (const auto orig = g_origSetWantedLevelNoDrop) {
        orig(self, level);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::None, self, level);
}

void __fastcall Hook_CheatWantedLevel(CWanted* self, void*, int level) {
    if (const auto orig = g_origCheatWantedLevel) {
        orig(self, level);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::CheatTriggered, self, level);
}

void __fastcall Hook_ClearWantedParole(CWanted* self, void*) {
    if (const auto orig = g_origClearParole) {
        orig(self);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::LevelCleared, self, 0);
}

void __fastcall Hook_ResetWanted(CWanted* self, void*) {
    if (const auto orig = g_origReset) {
        orig(self);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::LevelCleared, self, 0);
}

void __fastcall Hook_ReportCrimeNow(CWanted* self, void*, int crimeType, const CVector* pos, bool bCopWitness) {
    if (const auto orig = g_origReportCrimeNow) {
        orig(self, crimeType, pos, bCopWitness);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::CrimeReported, self, -1);
}

void __fastcall Hook_RegisterCrime(CWanted* self, void*, int crimeType, const CVector* pos, std::uint32_t pedId, bool bPoliceDontReallyCare) {
    if (const auto orig = g_origRegisterCrime) {
        orig(self, crimeType, pos, pedId, bPoliceDontReallyCare);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::CrimeReported, self, -1);
}

void __fastcall Hook_RegisterCrimeImmediate(CWanted* self, void*, int crimeType, const CVector* pos, std::uint32_t pedId, bool bPoliceDontReallyCare) {
    if (const auto orig = g_origRegisterCrimeImm) {
        orig(self, crimeType, pos, pedId, bPoliceDontReallyCare);
    }
    WantedLvlManager::Instance().OnWantedEvent(BurstEventType::CrimeReported, self, -1);
}

void __fastcall Hook_UpdateWantedLevel(CWanted* self, void*) {
    if (const auto orig = g_origUpdateWantedLevel) {
        orig(self);
    }
    WantedLvlManager::Instance().OnUpdateWantedLevel(self);
}

void __cdecl Hook_SetMaximumWantedLevel(int level) {
    if (const auto orig = g_origSetMaximumWantedLevel) {
        orig(level);
    }
    WantedLvlManager::Instance().OnMaximumWantedLevelChanged(level);
}

// ============================================================================
// Color Math & Style Sanitization Helpers (RGBA + Shortest-Arc HSV)
// ============================================================================
struct HSV {
    float h = 0.0f; // [0, 360)
    float s = 0.0f; // [0, 1]
    float v = 0.0f; // [0, 1]
    float a = 1.0f; // [0, 1]
};

HSV RgbToHsv(RGBA c) noexcept {
    const float r = c.r / 255.0f;
    const float g = c.g / 255.0f;
    const float b = c.b / 255.0f;
    const float maxC = (std::max)({ r, g, b });
    const float minC = (std::min)({ r, g, b });
    const float delta = maxC - minC;

    HSV out{};
    out.v = maxC;
    out.s = (maxC > 0.0f) ? (delta / maxC) : 0.0f;
    out.a = c.a / 255.0f;

    if (delta <= 1e-6f) {
        out.h = 0.0f;
    } else if (maxC == r) {
        out.h = 60.0f * std::fmod(((g - b) / delta) + 6.0f, 6.0f);
    } else if (maxC == g) {
        out.h = 60.0f * (((b - r) / delta) + 2.0f);
    } else {
        out.h = 60.0f * (((r - g) / delta) + 4.0f);
    }
    return out;
}

RGBA HsvToRgb(HSV hsv) noexcept {
    float h = std::fmod(hsv.h, 360.0f);
    if (h < 0.0f) h += 360.0f;
    const float s = std::clamp(hsv.s, 0.0f, 1.0f);
    const float v = std::clamp(hsv.v, 0.0f, 1.0f);
    const float c = v * s;
    const float x = c * (1.0f - std::fabs(std::fmod(h / 60.0f, 2.0f) - 1.0f));
    const float m = v - c;

    float r = 0.0f, g = 0.0f, b = 0.0f;
    if (h < 60.0f)       { r = c; g = x; b = 0; }
    else if (h < 120.0f) { r = x; g = c; b = 0; }
    else if (h < 180.0f) { r = 0; g = c; b = x; }
    else if (h < 240.0f) { r = 0; g = x; b = c; }
    else if (h < 300.0f) { r = x; g = 0; b = c; }
    else                 { r = c; g = 0; b = x; }

    return {
        static_cast<std::uint8_t>(std::lround(std::clamp(r + m, 0.0f, 1.0f) * 255.0f)),
        static_cast<std::uint8_t>(std::lround(std::clamp(g + m, 0.0f, 1.0f) * 255.0f)),
        static_cast<std::uint8_t>(std::lround(std::clamp(b + m, 0.0f, 1.0f) * 255.0f)),
        static_cast<std::uint8_t>(std::lround(std::clamp(hsv.a, 0.0f, 1.0f) * 255.0f))
    };
}

RGBA BlendRgba(RGBA a, RGBA b, float t, bool useHsv) noexcept {
    t = std::clamp(t, 0.0f, 1.0f);
    if (!useHsv) {
        return {
            static_cast<std::uint8_t>(std::lround(a.r + (b.r - a.r) * t)),
            static_cast<std::uint8_t>(std::lround(a.g + (b.g - a.g) * t)),
            static_cast<std::uint8_t>(std::lround(a.b + (b.b - a.b) * t)),
            static_cast<std::uint8_t>(std::lround(a.a + (b.a - a.a) * t))
        };
    }

    HSV ha = RgbToHsv(a);
    HSV hb = RgbToHsv(b);
    // Prevent hue swinging through red when blending to/from black, white, or gray
    if (ha.s <= 1e-5f) {
        ha.h = hb.h;
    } else if (hb.s <= 1e-5f) {
        hb.h = ha.h;
    }

    float dh = hb.h - ha.h;
    if (dh > 180.0f)  dh -= 360.0f;
    if (dh < -180.0f) dh += 360.0f;

    HSV out{};
    out.h = ha.h + dh * t;
    out.s = ha.s + (hb.s - ha.s) * t;
    out.v = ha.v + (hb.v - ha.v) * t;
    out.a = ha.a + (hb.a - ha.a) * t;
    return HsvToRgb(out);
}

RGBA ScaleAlpha(RGBA c, float factor) noexcept {
    c.a = static_cast<std::uint8_t>(std::lround(std::clamp(c.a * factor, 0.0f, 255.0f)));
    return c;
}

float EvaluateWaveform(const StarStyle& style, float phase) noexcept {
    if (!std::isfinite(phase)) {
        phase = 0.0f;
    }
    phase -= std::floor(phase); // wrap to [0, 1)
    if (phase < 0.0f || phase >= 1.0f) {
        phase = 0.0f;
    }

    switch (style.waveform) {
    case FlashWaveform::Solid:
        return 1.0f;
    case FlashWaveform::Square:
        return (phase < std::clamp(style.dutyCycle, 0.0f, 1.0f)) ? 1.0f : 0.0f;
    case FlashWaveform::Sine:
        return 0.5f + 0.5f * std::sin(phase * kTwoPi);
    case FlashWaveform::Triangle:
        return (phase < 0.5f) ? (phase * 2.0f) : (2.0f - phase * 2.0f);
    case FlashWaveform::Sawtooth:
        return 1.0f - phase;
    case FlashWaveform::DoubleStrobe:
        if (phase < 0.12f) return 1.0f;
        if (phase < 0.24f) return 0.0f;
        if (phase < 0.36f) return 1.0f;
        return 0.0f;
    case FlashWaveform::PoliceSiren:
        if (phase < 0.44f) return 0.0f;
        if (phase < 0.50f) return (phase - 0.44f) / 0.06f;
        if (phase < 0.94f) return 1.0f;
        return 1.0f - (phase - 0.94f) / 0.06f;
    case FlashWaveform::RainbowHue:
        return 1.0f;
    }
    return 1.0f;
}

StarStyle SanitizeStyle(StarStyle style, std::uint32_t minPeriodMs = 1u) noexcept {
    style.edgeSize = std::clamp(style.edgeSize, -1, kMaxEdgeSize);

    const int wf = static_cast<int>(style.waveform);
    if (wf < 0 || wf > static_cast<int>(FlashWaveform::RainbowHue)) {
        style.waveform = FlashWaveform::Solid;
    }

    const int sc = static_cast<int>(style.scope);
    if (sc < 0 || sc > static_cast<int>(StarScope::AlternatingEvenOdd)) {
        style.scope = StarScope::AllActive;
    }

    style.periodMs       = (std::max)(minPeriodMs, style.periodMs);
    style.dutyCycle      = std::isfinite(style.dutyCycle) ? std::clamp(style.dutyCycle, 0.0f, 1.0f) : 0.5f;
    style.phaseStep      = std::isfinite(style.phaseStep) ? style.phaseStep : 0.0f;
    style.minAlphaFactor = std::isfinite(style.minAlphaFactor) ? std::clamp(style.minAlphaFactor, 0.0f, 1.0f) : 1.0f;
    style.maxAlphaFactor = std::isfinite(style.maxAlphaFactor) ? std::clamp(style.maxAlphaFactor, 0.0f, 1.0f) : 1.0f;
    style.rainbowSpeedHz = std::isfinite(style.rainbowSpeedHz) ? (std::max)(0.01f, style.rainbowSpeedHz) : 0.35f;
    return style;
}

void ApplyFontStyle(RGBA color, bool overrideDrop, RGBA dropColor, int edgeSize) noexcept {
    CFont::SetColor(CRGBA(color.r, color.g, color.b, color.a));
    if (overrideDrop) {
        CFont::SetDropColor(CRGBA(dropColor.r, dropColor.g, dropColor.b, dropColor.a));
    }
    if (edgeSize >= 0) {
        CFont::SetEdge(static_cast<short>(std::clamp(edgeSize, 0, kMaxEdgeSize)));
    }
}

void ApplyStarColorOnly(RGBA color) noexcept {
    CFont::SetColor(CRGBA(color.r, color.g, color.b, color.a));
}

bool RenderStyledStar(const StarStyle& style,
                      std::size_t logicalSlot,
                      std::size_t activeCount,
                      std::uint64_t elapsedMs,
                      float x,
                      float y,
                      const char* text,
                      PrintStringFn printFn) noexcept {
    float phaseOffset = 0.0f;
    switch (style.scope) {
    case StarScope::AllActive:
        break;
    case StarScope::TopStarOnly:
        if (activeCount == 0 || logicalSlot + 1 != activeCount) {
            return false;
        }
        break;
    case StarScope::PerStarWave:
        phaseOffset = static_cast<float>(logicalSlot) * style.phaseStep;
        break;
    case StarScope::AlternatingEvenOdd:
        phaseOffset = ((logicalSlot % 2u) == 0u) ? 0.0f : 0.5f;
        break;
    }

    RGBA color = style.primary;
    if (style.waveform == FlashWaveform::RainbowHue) {
        const HSV base = RgbToHsv(style.primary);
        HSV out{};
        out.h = (static_cast<float>(elapsedMs) * 0.001f * style.rainbowSpeedHz + phaseOffset) * 360.0f;
        out.s = (base.s > 0.05f) ? base.s : 1.0f;
        out.v = (base.v > 0.05f) ? base.v : 1.0f;
        out.a = style.primary.a / 255.0f;
        color = HsvToRgb(out);
    } else {
        const float period = static_cast<float>((std::max)(1u, style.periodMs));
        const float phase = (static_cast<float>(elapsedMs) / period) + phaseOffset;
        const float wave = EvaluateWaveform(style, phase);

        if (style.hideOnOffPhase && wave <= 0.001f) {
            return true; // Intentionally suppressed this frame
        }

        color = BlendRgba(style.secondary, style.primary, wave, style.useHsvBlend);
        const float alphaFactor =
            style.minAlphaFactor + (style.maxAlphaFactor - style.minAlphaFactor) * wave;
        color = ScaleAlpha(color, alphaFactor);
    }

    ApplyFontStyle(color, style.overrideDropColor, style.dropColor, style.edgeSize);
    printFn(x, y, text);
    return true;
}

// ============================================================================
// INI Parsing & Writing Helpers
// ============================================================================
bool ParseHexColor(const char* text, RGBA& out) noexcept {
    if (!text || !text[0]) return false;
    while (*text == ' ' || *text == '\t') ++text;

    if (*text == '#') {
        ++text;
    } else if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) {
        text += 2;
    }

    const char* p = text;
    std::size_t digits = 0;
    while (std::isxdigit(static_cast<unsigned char>(*p))) {
        ++digits;
        ++p;
    }
    while (*p == ' ' || *p == '\t') ++p;
    if (*p != '\0' || (digits != 6 && digits != 8)) {
        return false;
    }

    char* end = nullptr;
    errno = 0;
    const unsigned long value = std::strtoul(text, &end, 16);
    if (end == text || errno == ERANGE) return false;

    out = (digits == 6)
        ? RGBA::FromHex((static_cast<std::uint32_t>(value) << 8) | 0xFFu)
        : RGBA::FromHex(static_cast<std::uint32_t>(value));
    return true;
}

int ReadIniInt(const char* section, const char* key, int def, const char* path) noexcept {
    char buf[64]{};
    const DWORD len = GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), path);
    if (len == 0) return def;

    const char* p = buf;
    while (*p == ' ' || *p == '\t') ++p;
    if (*p == '\0') return def;

    char* end = nullptr;
    errno = 0;
    const long v = std::strtol(p, &end, 10);
    if (end == p || errno == ERANGE || v < INT_MIN || v > INT_MAX) return def;
    while (*end == ' ' || *end == '\t') ++end;
    if (*end != '\0') return def;

    return static_cast<int>(v);
}

float ReadIniFloat(const char* section, const char* key, float def, const char* path) noexcept {
    char buf[64]{};
    const DWORD len = GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), path);
    if (len == 0) return def;

    const char* p = buf;
    while (*p == ' ' || *p == '\t') ++p;
    if (*p == '\0') return def;

    char* end = nullptr;
    errno = 0;
    const double v = std::strtod(p, &end);
    if (end == p || errno == ERANGE || !std::isfinite(v)) return def;
    while (*end == ' ' || *end == '\t') ++end;
    if (*end != '\0') return def;

    return static_cast<float>(v);
}

const char* TierSectionName(EscalationTier tier) noexcept {
    switch (tier) {
    case EscalationTier::Level1:           return "Tier1";
    case EscalationTier::Level2:           return "Tier2";
    case EscalationTier::Level3_AirOrVice: return "Tier3";
    case EscalationTier::Level4_Swat:      return "Tier4";
    case EscalationTier::Level5_Fbi:       return "Tier5";
    case EscalationTier::Level6_Army:      return "Tier6";
    default:                               return "Tier0";
    }
}

const char* BurstSectionName(BurstEventType type) noexcept {
    switch (type) {
    case BurstEventType::LevelIncreased: return "BurstLevelIncreased";
    case BurstEventType::LevelDecreased: return "BurstLevelDecreased";
    case BurstEventType::LevelCleared:   return "BurstLevelCleared";
    case BurstEventType::CrimeReported:  return "BurstCrimeReported";
    case BurstEventType::CheatTriggered: return "BurstCheatTriggered";
    default:                             return nullptr;
    }
}

void LoadStyleFromIni(const char* section, const char* path, StarStyle& style) {
    char buf[64]{};
    auto readColor = [&](const char* key, RGBA& dst) {
        GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), path);
        ParseHexColor(buf, dst);
    };

    readColor("Primary", style.primary);
    readColor("Secondary", style.secondary);
    readColor("DropColor", style.dropColor);
    style.overrideDropColor = ReadIniInt(section, "OverrideDropColor", style.overrideDropColor ? 1 : 0, path) != 0;
    style.edgeSize          = ReadIniInt(section, "EdgeSize", style.edgeSize, path);
    style.waveform          = static_cast<FlashWaveform>(std::clamp(
        ReadIniInt(section, "Waveform", static_cast<int>(style.waveform), path),
        0, static_cast<int>(FlashWaveform::RainbowHue)));
    style.scope             = static_cast<StarScope>(std::clamp(
        ReadIniInt(section, "Scope", static_cast<int>(style.scope), path),
        0, static_cast<int>(StarScope::AlternatingEvenOdd)));

    const int rawPeriod     = ReadIniInt(section, "PeriodMs", static_cast<int>(style.periodMs), path);
    style.periodMs          = static_cast<std::uint32_t>((std::max)(static_cast<int>(kMinPeriodMs), rawPeriod));

    style.dutyCycle         = ReadIniFloat(section, "DutyCycle", style.dutyCycle, path);
    style.phaseStep         = ReadIniFloat(section, "PhaseStep", style.phaseStep, path);
    style.minAlphaFactor    = ReadIniFloat(section, "MinAlpha", style.minAlphaFactor, path);
    style.maxAlphaFactor    = ReadIniFloat(section, "MaxAlpha", style.maxAlphaFactor, path);
    style.hideOnOffPhase    = ReadIniInt(section, "HideOnOffPhase", style.hideOnOffPhase ? 1 : 0, path) != 0;
    style.useHsvBlend       = ReadIniInt(section, "UseHsvBlend", style.useHsvBlend ? 1 : 0, path) != 0;
    style.rainbowSpeedHz    = ReadIniFloat(section, "RainbowSpeedHz", style.rainbowSpeedHz, path);
    style.allowInactive     = ReadIniInt(section, "AllowInactive", style.allowInactive ? 1 : 0, path) != 0;

    style = SanitizeStyle(style, kMinPeriodMs);
}

void WriteStyleToIni(std::FILE* fp, const char* section, const StarStyle& style) {
    const std::string text = std::format(
        "[{}]\n"
        "Primary=#{:08X}\n"
        "Secondary=#{:08X}\n"
        "DropColor=#{:08X}\n"
        "OverrideDropColor={}\n"
        "EdgeSize={}\n"
        "Waveform={}\n"
        "Scope={}\n"
        "PeriodMs={}\n"
        "DutyCycle={:.4f}\n"
        "PhaseStep={:.4f}\n"
        "MinAlpha={:.4f}\n"
        "MaxAlpha={:.4f}\n"
        "HideOnOffPhase={}\n"
        "UseHsvBlend={}\n"
        "RainbowSpeedHz={:.4f}\n"
        "AllowInactive={}\n\n",
        section,
        style.primary.ToHex(),
        style.secondary.ToHex(),
        style.dropColor.ToHex(),
        style.overrideDropColor ? 1 : 0,
        style.edgeSize,
        static_cast<int>(style.waveform),
        static_cast<int>(style.scope),
        style.periodMs,
        style.dutyCycle,
        style.phaseStep,
        style.minAlphaFactor,
        style.maxAlphaFactor,
        style.hideOnOffPhase ? 1 : 0,
        style.useHsvBlend ? 1 : 0,
        style.rainbowSpeedHz,
        style.allowInactive ? 1 : 0
    );
    std::fwrite(text.data(), 1, text.size(), fp);
}

std::uint32_t ReadFrameCounterSafe() noexcept {
    if (!IsRangeReadable(Addresses::Timer::FrameCounter, sizeof(std::uint32_t))) {
        return 0;
    }
    return *reinterpret_cast<const volatile std::uint32_t*>(Addresses::Timer::FrameCounter);
}

} // namespace

// ============================================================================
// Manager Implementation
// ============================================================================
WantedLvlManager& WantedLvlManager::Instance() noexcept {
    static WantedLvlManager s_instance;
    return s_instance;
}

WantedLvlManager::WantedLvlManager()
	: m_settings(GetDefaultSettings())
{
	m_snapshot.maxStars = 6;
    m_snapshot.enabled  = m_settings.enabled;
}

std::uintptr_t WantedLvlManager::ResolveRelCallTargetSafe(std::uintptr_t callSite) noexcept {
    if (!IsRangeReadable(callSite, 5)) return 0;

    std::uint8_t opcode = 0;
    std::memcpy(&opcode, reinterpret_cast<const void*>(callSite), 1);
    if (opcode != 0xE8) return 0;

    std::int32_t rel = 0;
    std::memcpy(&rel, reinterpret_cast<const void*>(callSite + 1), sizeof(rel));

    const std::uintptr_t target = static_cast<std::uintptr_t>(
        static_cast<std::intptr_t>(callSite + 5) + static_cast<std::intptr_t>(rel)
    );
    return IsRangeExecutable(target, 1) ? target : 0;
}

std::uint8_t WantedLvlManager::ReadMaxStarsRaw() noexcept {
    if (!IsRangeReadable(Addresses::Hud::DrawWantedMaxStarsByte, sizeof(std::uint8_t))) {
        return 6;
    }
    const std::uint8_t raw = *reinterpret_cast<const volatile std::uint8_t*>(
        Addresses::Hud::DrawWantedMaxStarsByte
    );
    return static_cast<std::uint8_t>(std::clamp<int>(raw, 1, static_cast<int>(kMaxStarSlots)));
}

CWanted* WantedLvlManager::GetLocalWanted() noexcept {
    if (!IsRangeExecutable(Addresses::Player::FindPlayerWanted, 1)) {
        return nullptr;
    }
    const auto fn = reinterpret_cast<FindPlayerWantedFn>(Addresses::Player::FindPlayerWanted);
    return fn(-1);
}

EscalationTier WantedLvlManager::ClassifyTier(const WantedSnapshot& snap, bool usePredicates) noexcept {
    if (snap.wantedLevel <= 0) {
        return EscalationTier::None;
    }

    if (usePredicates) {
        if (snap.army) return EscalationTier::Level6_Army;
        if (snap.fbi)  return EscalationTier::Level5_Fbi;
        if (snap.swat) return EscalationTier::Level4_Swat;
        if (snap.miamiVice || snap.numHelis > 0) return EscalationTier::Level3_AirOrVice;
    }

    const int clamped = std::clamp(snap.wantedLevel, 1, 6);
    return static_cast<EscalationTier>(clamped);
}

std::string WantedLvlManager::ResolveSiblingIniPath(HMODULE pluginModule) {
    if (!pluginModule) {
        GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(&WantedLvlManager::ResolveSiblingIniPath),
            &pluginModule
        );
    }
    if (!pluginModule) {
        return "wanted_star_fx.ini";
    }

    std::string buf(MAX_PATH, '\0');
    for (;;) {
        const DWORD len = GetModuleFileNameA(pluginModule, buf.data(), static_cast<DWORD>(buf.size()));
        if (len == 0) {
            return "wanted_star_fx.ini";
        }
        if (len < buf.size()) {
            buf.resize(len);
            break;
        }
        if (buf.size() >= 32768) {
            return "wanted_star_fx.ini";
        }
        buf.resize(buf.size() * 2);
    }

    const std::size_t slashPos = buf.find_last_of("\\/");
    const std::size_t dotPos   = buf.find_last_of('.');
    if (dotPos != std::string::npos && (slashPos == std::string::npos || dotPos > slashPos)) {
        buf.replace(dotPos, buf.size() - dotPos, ".ini");
    } else {
        buf += ".ini";
    }
    return buf;
}

std::uint64_t WantedLvlManager::ReadClockMsLocked(ClockSource src) noexcept {
    if (src == ClockSource::RealTimeMs) {
        return static_cast<std::uint64_t>(GetTickCount64());
    }

    if (!IsRangeReadable(Addresses::Timer::TimeInMilliseconds, sizeof(std::uint32_t))) {
        return m_accumulatedGameMs;
    }

    const std::uint32_t raw = *reinterpret_cast<const volatile std::uint32_t*>(
        Addresses::Timer::TimeInMilliseconds
    );
    if (!m_gameClockInitialized) {
        m_gameClockInitialized = true;
        m_lastRawGameMs        = raw;
        return m_accumulatedGameMs;
    }

    const std::uint32_t delta = raw - m_lastRawGameMs;
    m_lastRawGameMs = raw;
    // Ignore backwards timer jumps while still handling 32-bit wrap-around cleanly
    if (delta <= 0x80000000u) {
        m_accumulatedGameMs += delta;
    }
    return m_accumulatedGameMs;
}

void WantedLvlManager::RebaseTimersLocked(ClockSource oldSrc, ClockSource newSrc) noexcept {
    if (oldSrc == newSrc) return;

    const std::uint64_t oldNow = ReadClockMsLocked(oldSrc);
    const std::uint64_t newNow = ReadClockMsLocked(newSrc);

    auto rebaseExpiry = [&](std::uint64_t& expireAt) {
        if (expireAt == 0) return;
        if (expireAt <= oldNow) {
            expireAt = 1; // Expired immediately; never convert to 0 (persistent)
        } else {
            expireAt = newNow + (expireAt - oldNow);
        }
    };

    if (m_manualOverride) {
        rebaseExpiry(m_manualOverride->expireAtMs);
    }
    for (auto& slot : m_perStarOverrides) {
        if (slot) {
            rebaseExpiry(slot->expireAtMs);
        }
    }

    if (m_activeBurstType != BurstEventType::None) {
        if (m_activeBurstExpireMs <= oldNow) {
            m_activeBurstType     = BurstEventType::None;
            m_activeBurstStartMs  = 0;
            m_activeBurstExpireMs = 0;
        } else {
            const std::uint64_t elapsed   = (oldNow >= m_activeBurstStartMs) ? (oldNow - m_activeBurstStartMs) : 0;
            const std::uint64_t remaining = m_activeBurstExpireMs - oldNow;
            m_activeBurstStartMs  = (newNow >= elapsed) ? (newNow - elapsed) : 0;
            m_activeBurstExpireMs = newNow + remaining;
        }
    }
}

void WantedLvlManager::PruneExpiredLocked(std::uint64_t nowMs) noexcept {
    if (m_manualOverride && m_manualOverride->expireAtMs != 0 && nowMs >= m_manualOverride->expireAtMs) {
        m_manualOverride.reset();
    }
    for (auto& slot : m_perStarOverrides) {
        if (slot && slot->expireAtMs != 0 && nowMs >= slot->expireAtMs) {
            slot.reset();
        }
    }
    if (m_activeBurstType != BurstEventType::None && nowMs >= m_activeBurstExpireMs) {
        m_activeBurstType     = BurstEventType::None;
        m_activeBurstStartMs  = 0;
        m_activeBurstExpireMs = 0;
    }
}

void WantedLvlManager::RefreshWantedSnapshotLocked(std::uint64_t nowMs) {
    PruneExpiredLocked(nowMs);

    m_snapshot.maxStars      = ReadMaxStarsRaw();
    m_snapshot.enabled       = m_settings.enabled;
    m_snapshot.installed     = m_installed;
    m_snapshot.detoursActive = m_detoursInstalled;
    m_snapshot.activeBurst   = m_activeBurstType;
    m_snapshot.numHelis      = 0;
    m_snapshot.miamiVice     = false;
    m_snapshot.swat          = false;
    m_snapshot.fbi           = false;
    m_snapshot.army          = false;
    m_snapshot.logicMaxStars = static_cast<std::uint8_t>(std::clamp<unsigned int>(CWanted::nMaximumWantedLevel, 0u, static_cast<unsigned int>(kMaxStarSlots)));

    if (m_settings.useCWantedPredicates) {
        if (CWanted* wanted = GetLocalWanted()) {
            const auto callPred = [wanted](std::uintptr_t addr) noexcept -> bool {
                return IsRangeExecutable(addr, 1) && reinterpret_cast<AreRequiredFn>(addr)(wanted);
            };
            m_snapshot.miamiVice = callPred(Addresses::Wanted::AreMiamiViceRequired);
            m_snapshot.swat      = callPred(Addresses::Wanted::AreSwatRequired);
            m_snapshot.fbi       = callPred(Addresses::Wanted::AreFbiRequired);
            m_snapshot.army      = callPred(Addresses::Wanted::AreArmyRequired);
            if (IsRangeExecutable(Addresses::Wanted::NumOfHelisRequired, 1)) {
                m_snapshot.numHelis = reinterpret_cast<NumHelisFn>(Addresses::Wanted::NumOfHelisRequired)(wanted);
            }
        }
    }

    m_snapshot.tier = ClassifyTier(m_snapshot, m_settings.useCWantedPredicates);
}

bool WantedLvlManager::InstallDetoursLocked() {
    if (m_detoursInstalled) return true;

    std::size_t enabledCount = 0;
    for (auto& entry : g_wantedDetours) {
        if (!IsRangeExecutable(entry.addr, 1)) {
            continue;
        }

        const MH_STATUS createSt = MH_CreateHook(
            reinterpret_cast<void*>(entry.addr),
            entry.detour,
            entry.orig
        );
        if (createSt == MH_OK || createSt == MH_ERROR_ALREADY_CREATED) {
            entry.created = (createSt == MH_OK) || entry.created;
            if (MH_EnableHook(reinterpret_cast<void*>(entry.addr)) == MH_OK) {
                ++enabledCount;
            } else if (entry.created) {
                MH_RemoveHook(reinterpret_cast<void*>(entry.addr));
                entry.created = false;
                if (entry.orig) *entry.orig = nullptr;
            }
        }
    }

    m_detoursInstalled       = (enabledCount > 0);
    m_snapshot.detoursActive = m_detoursInstalled;
    return m_detoursInstalled;
}

void WantedLvlManager::RemoveDetoursLocked() {
    for (auto& entry : g_wantedDetours) {
        if (!entry.created) continue;
        MH_DisableHook(reinterpret_cast<void*>(entry.addr));
        MH_RemoveHook(reinterpret_cast<void*>(entry.addr));
        entry.created = false;
        if (entry.orig) *entry.orig = nullptr;
    }
    m_detoursInstalled       = false;
    m_snapshot.detoursActive = false;
}

bool WantedLvlManager::Install(HMODULE pluginModule) {
    const std::string iniPath = ResolveSiblingIniPath(pluginModule);
    SaveDefaultIniIfMissing(iniPath);
    LoadFromIni(iniPath);

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_installed) return true;

    m_iniPath = iniPath;

    const std::uintptr_t target = ResolveRelCallTargetSafe(Addresses::Hud::DrawWantedPrintCall);
    const std::uintptr_t hookFn = reinterpret_cast<std::uintptr_t>(&Hook_PrintStar);
    if (target != 0 && target != hookFn) {
        m_originalPrintString = target;
        if (PatchRel32Call(Addresses::Hud::DrawWantedPrintCall, hookFn)) {
            m_printHookInstalled = true;
        } else {
            m_originalPrintString = 0;
        }
    }

    if (m_settings.useCWantedDetours) {
        InstallDetoursLocked();
    }

    m_installed          = m_printHookInstalled || m_detoursInstalled;
    m_snapshot.installed = m_installed;
    m_snapshot.maxStars  = ReadMaxStarsRaw();
    return m_installed;
}

void WantedLvlManager::Uninstall() {
    std::lock_guard<std::mutex> lock(m_mutex);

    RemoveDetoursLocked();

    if (m_printHookInstalled && m_originalPrintString != 0) {
        const std::uintptr_t currentTarget =
            ResolveRelCallTargetSafe(Addresses::Hud::DrawWantedPrintCall);
        // Only unhook if another mod hasn't chained/overwritten the call site after us
        if (currentTarget == reinterpret_cast<std::uintptr_t>(&Hook_PrintStar)) {
            PatchRel32Call(Addresses::Hud::DrawWantedPrintCall, m_originalPrintString);
        }
        m_printHookInstalled  = false;
        m_originalPrintString = 0;
    }

    m_inDrawWanted           = false;
    m_currentStarSlot        = 0;
    m_installed              = false;
    m_snapshot.installed     = false;
    m_snapshot.detoursActive = false;
}

bool WantedLvlManager::IsInstalled() const noexcept {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_installed;
}

bool WantedLvlManager::IsPrintHookInstalled() const noexcept {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_printHookInstalled;
}

bool WantedLvlManager::AreDetoursInstalled() const noexcept {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_detoursInstalled;
}

void WantedLvlManager::SetLegacyStarProvider(LegacyStarProviderFn provider) noexcept {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_legacyProvider = provider;
}

Settings WantedLvlManager::GetDefaultSettings() const {
    Settings s{};
    s.enabled              = true;
    s.rightToLeftLayout    = true;
    s.clockSource          = ClockSource::RealTimeMs;
    s.inactivePolicy       = InactiveStarPolicy::KeepVanilla;
    s.inactiveColor        = RGBA::FromHex(0x3A404A90);
    s.inactiveDropColor    = RGBA::FromHex(0x00000080);
    s.inactiveEdgeSize     = 1;
    s.showInactiveWhenZero = false;
    s.enableBurstEffects   = true;
    s.useCWantedPredicates = true;
    s.useCWantedDetours    = true;

    auto& t = s.tierStyles;
    t[static_cast<std::size_t>(EscalationTier::None)].primary = RGBA::FromHex(0xFFD166FF);
    t[static_cast<std::size_t>(EscalationTier::None)].waveform = FlashWaveform::Solid;

    // Tier 1: steady warm gold
    t[static_cast<std::size_t>(EscalationTier::Level1)].primary  = RGBA::FromHex(0xFFD166FF);
    t[static_cast<std::size_t>(EscalationTier::Level1)].waveform = FlashWaveform::Solid;

    // Tier 2: gentle amber pulse
    t[static_cast<std::size_t>(EscalationTier::Level2)].primary        = RGBA::FromHex(0xFFBE3BFF);
    t[static_cast<std::size_t>(EscalationTier::Level2)].secondary      = RGBA::FromHex(0xD98218FF);
    t[static_cast<std::size_t>(EscalationTier::Level2)].waveform       = FlashWaveform::Sine;
    t[static_cast<std::size_t>(EscalationTier::Level2)].periodMs       = 1100;
    t[static_cast<std::size_t>(EscalationTier::Level2)].minAlphaFactor = 0.78f;

    // Tier 3 (Air/Vice): crisp gold/cyan pulse
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].primary   = RGBA::FromHex(0xFFD166FF);
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].secondary = RGBA::FromHex(0x38BDF8FF);
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].waveform  = FlashWaveform::Sine;
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].scope     = StarScope::PerStarWave;
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].periodMs  = 850;
    t[static_cast<std::size_t>(EscalationTier::Level3_AirOrVice)].useHsvBlend = true;

    // Tier 4 (SWAT): alternating police siren
    t[static_cast<std::size_t>(EscalationTier::Level4_Swat)].primary   = RGBA::FromHex(0xFF3333FF);
    t[static_cast<std::size_t>(EscalationTier::Level4_Swat)].secondary = RGBA::FromHex(0x2E86FFFF);
    t[static_cast<std::size_t>(EscalationTier::Level4_Swat)].waveform  = FlashWaveform::PoliceSiren;
    t[static_cast<std::size_t>(EscalationTier::Level4_Swat)].scope     = StarScope::AlternatingEvenOdd;
    t[static_cast<std::size_t>(EscalationTier::Level4_Swat)].periodMs  = 700;

    // Tier 5 (FBI): faster siren
    t[static_cast<std::size_t>(EscalationTier::Level5_Fbi)].primary   = RGBA::FromHex(0xFF2A2AFF);
    t[static_cast<std::size_t>(EscalationTier::Level5_Fbi)].secondary = RGBA::FromHex(0x1E64FFFF);
    t[static_cast<std::size_t>(EscalationTier::Level5_Fbi)].waveform  = FlashWaveform::PoliceSiren;
    t[static_cast<std::size_t>(EscalationTier::Level5_Fbi)].scope     = StarScope::AlternatingEvenOdd;
    t[static_cast<std::size_t>(EscalationTier::Level5_Fbi)].periodMs  = 460;

    // Tier 6 (Army): urgent double strobe
    t[static_cast<std::size_t>(EscalationTier::Level6_Army)].primary   = RGBA::FromHex(0xFFFFFFFF);
    t[static_cast<std::size_t>(EscalationTier::Level6_Army)].secondary = RGBA::FromHex(0xFF1F1FFF);
    t[static_cast<std::size_t>(EscalationTier::Level6_Army)].waveform  = FlashWaveform::DoubleStrobe;
    t[static_cast<std::size_t>(EscalationTier::Level6_Army)].scope     = StarScope::AlternatingEvenOdd;
    t[static_cast<std::size_t>(EscalationTier::Level6_Army)].periodMs  = 420;

    auto& b = s.burstProfiles;
    b[static_cast<std::size_t>(BurstEventType::None)].enabled = false;

    auto& inc = b[static_cast<std::size_t>(BurstEventType::LevelIncreased)];
    inc.enabled             = true;
    inc.durationMs          = 1800;
    inc.style.primary       = RGBA::FromHex(0xFFFFFFFF);
    inc.style.secondary     = RGBA::FromHex(0xFF3333FF);
    inc.style.waveform      = FlashWaveform::DoubleStrobe;
    inc.style.periodMs      = 360;
    inc.style.allowInactive = false;

    auto& dec = b[static_cast<std::size_t>(BurstEventType::LevelDecreased)];
    dec.enabled             = true;
    dec.durationMs          = 1400;
    dec.style.primary       = RGBA::FromHex(0x6EE7B7FF);
    dec.style.secondary     = RGBA::FromHex(0xFFD166FF);
    dec.style.waveform      = FlashWaveform::Sine;
    dec.style.periodMs      = 500;
    dec.style.allowInactive = false;

    auto& clr = b[static_cast<std::size_t>(BurstEventType::LevelCleared)];
    clr.enabled             = true;
    clr.durationMs          = 1800;
    clr.style.primary       = RGBA::FromHex(0x34D399FF);
    clr.style.secondary     = RGBA::FromHex(0x34D39940);
    clr.style.waveform      = FlashWaveform::Sine;
    clr.style.periodMs      = 600;
    clr.style.allowInactive = true;

    auto& crm = b[static_cast<std::size_t>(BurstEventType::CrimeReported)];
    crm.enabled             = true;
    crm.durationMs          = 1200;
    crm.style.primary       = RGBA::FromHex(0xFF9F1CFF);
    crm.style.secondary     = RGBA::FromHex(0xFF3333FF);
    crm.style.waveform      = FlashWaveform::Square;
    crm.style.scope         = StarScope::TopStarOnly;
    crm.style.periodMs      = 240;
    crm.style.allowInactive = false;

    auto& cht = b[static_cast<std::size_t>(BurstEventType::CheatTriggered)];
    cht.enabled              = true;
    cht.durationMs           = 2200;
    cht.style.primary        = RGBA::FromHex(0xFFFFFFFF);
    cht.style.waveform       = FlashWaveform::RainbowHue;
    cht.style.scope          = StarScope::PerStarWave;
    cht.style.phaseStep      = 0.14f;
    cht.style.rainbowSpeedHz = 1.6f;
    cht.style.allowInactive  = true;

    return s;
}

void WantedLvlManager::ApplySettings(const Settings& settings) {
    Settings next = settings;
    next.inactiveEdgeSize = std::clamp(next.inactiveEdgeSize, -1, kMaxEdgeSize);
    for (auto& st : next.tierStyles) {
        st = SanitizeStyle(st, 1u);
    }
    for (auto& bp : next.burstProfiles) {
        bp.durationMs = (std::max)(kMinPeriodMs, bp.durationMs);
        bp.style      = SanitizeStyle(bp.style, 1u);
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    const ClockSource oldClock   = m_settings.clockSource;
    const bool        oldDetours = m_settings.useCWantedDetours;

    if (oldClock != next.clockSource) {
        RebaseTimersLocked(oldClock, next.clockSource);
    }

    m_settings         = next;
    m_snapshot.enabled = m_settings.enabled;

    if (m_installed && oldDetours != m_settings.useCWantedDetours) {
        if (m_settings.useCWantedDetours) {
            InstallDetoursLocked();
        } else {
            RemoveDetoursLocked();
        }
    }
}

Settings WantedLvlManager::GetSettingsCopy() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_settings;
}

bool WantedLvlManager::LoadFromIni(const std::string& iniPath) {
    if (iniPath.empty()) return false;
    const DWORD attrs = GetFileAttributesA(iniPath.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES || (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return false;
    }

    // Parse all disk I/O into a local copy outside m_mutex
    Settings next = GetDefaultSettings();
    const char* path = iniPath.c_str();
    char buf[64]{};

    next.enabled              = ReadIniInt("General", "Enabled", next.enabled ? 1 : 0, path) != 0;
    next.rightToLeftLayout    = ReadIniInt("General", "RightToLeftLayout", next.rightToLeftLayout ? 1 : 0, path) != 0;
    next.clockSource          = static_cast<ClockSource>(std::clamp(
        ReadIniInt("General", "ClockSource", static_cast<int>(next.clockSource), path), 0, 1));
    next.inactivePolicy       = static_cast<InactiveStarPolicy>(std::clamp(
        ReadIniInt("General", "InactivePolicy", static_cast<int>(next.inactivePolicy), path), 0, 2));

    GetPrivateProfileStringA("General", "InactiveColor", "", buf, sizeof(buf), path);
    ParseHexColor(buf, next.inactiveColor);
    GetPrivateProfileStringA("General", "InactiveDropColor", "", buf, sizeof(buf), path);
    ParseHexColor(buf, next.inactiveDropColor);

    next.inactiveEdgeSize     = std::clamp(
        ReadIniInt("General", "InactiveEdgeSize", next.inactiveEdgeSize, path), -1, kMaxEdgeSize);
    next.showInactiveWhenZero = ReadIniInt("General", "ShowInactiveWhenZero", next.showInactiveWhenZero ? 1 : 0, path) != 0;
    next.enableBurstEffects   = ReadIniInt("General", "EnableBurstEffects", next.enableBurstEffects ? 1 : 0, path) != 0;
    next.useCWantedPredicates = ReadIniInt("General", "UseCWantedPredicates", next.useCWantedPredicates ? 1 : 0, path) != 0;
    next.useCWantedDetours    = ReadIniInt("General", "UseCWantedDetours", next.useCWantedDetours ? 1 : 0, path) != 0;

    for (std::size_t i = 0; i < static_cast<std::size_t>(EscalationTier::Count); ++i) {
        LoadStyleFromIni(TierSectionName(static_cast<EscalationTier>(i)), path, next.tierStyles[i]);
    }

    for (std::size_t i = 1; i < kBurstTypeCount; ++i) {
        const char* sec = BurstSectionName(static_cast<BurstEventType>(i));
        if (!sec) continue;
        auto& bp = next.burstProfiles[i];
        bp.enabled = ReadIniInt(sec, "Enabled", bp.enabled ? 1 : 0, path) != 0;
        const int rawDur = ReadIniInt(sec, "DurationMs", static_cast<int>(bp.durationMs), path);
        bp.durationMs = static_cast<std::uint32_t>((std::max)(static_cast<int>(kMinPeriodMs), rawDur));
        LoadStyleFromIni(sec, path, bp.style);
    }

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const ClockSource oldClock   = m_settings.clockSource;
        const bool        oldDetours = m_settings.useCWantedDetours;

        if (oldClock != next.clockSource) {
            RebaseTimersLocked(oldClock, next.clockSource);
        }

        m_iniPath          = iniPath;
        m_settings         = next;
        m_snapshot.enabled = m_settings.enabled;

        if (m_installed && oldDetours != m_settings.useCWantedDetours) {
            if (m_settings.useCWantedDetours) {
                InstallDetoursLocked();
            } else {
                RemoveDetoursLocked();
            }
        }
    }
    return true;
}

bool WantedLvlManager::ReloadConfiguredIni() {
    std::string pathCopy;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        pathCopy = m_iniPath;
    }
    return LoadFromIni(pathCopy);
}

bool WantedLvlManager::SaveDefaultIniIfMissing(const std::string& iniPath) const {
    if (iniPath.empty()) return false;
    if (GetFileAttributesA(iniPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return true;
    }

    std::FILE* fp = std::fopen(iniPath.c_str(), "wb");
    if (!fp) return false;

    const Settings def = GetDefaultSettings();
    const std::string header = std::format(
        "; WantedStarFX Configuration\n"
        "; ClockSource: 0=GameTimeMs, 1=RealTimeMs\n"
        "; InactivePolicy: 0=KeepVanilla, 1=CustomColor, 2=Hide\n"
        "; Waveform: 0=Solid, 1=Square, 2=Sine, 3=Triangle, 4=Sawtooth, 5=DoubleStrobe, 6=PoliceSiren, 7=RainbowHue\n"
        "; Scope: 0=AllActive, 1=TopStarOnly, 2=PerStarWave, 3=AlternatingEvenOdd\n\n"
        "[General]\n"
        "Enabled={}\n"
        "RightToLeftLayout={}\n"
        "ClockSource={}\n"
        "InactivePolicy={}\n"
        "InactiveColor=#{:08X}\n"
        "InactiveDropColor=#{:08X}\n"
        "InactiveEdgeSize={}\n"
        "ShowInactiveWhenZero={}\n"
        "EnableBurstEffects={}\n"
        "UseCWantedPredicates={}\n"
        "UseCWantedDetours={}\n\n",
        def.enabled ? 1 : 0,
        def.rightToLeftLayout ? 1 : 0,
        static_cast<int>(def.clockSource),
        static_cast<int>(def.inactivePolicy),
        def.inactiveColor.ToHex(),
        def.inactiveDropColor.ToHex(),
        def.inactiveEdgeSize,
        def.showInactiveWhenZero ? 1 : 0,
        def.enableBurstEffects ? 1 : 0,
        def.useCWantedPredicates ? 1 : 0,
        def.useCWantedDetours ? 1 : 0
    );
    std::fwrite(header.data(), 1, header.size(), fp);

    for (std::size_t i = 0; i < static_cast<std::size_t>(EscalationTier::Count); ++i) {
        WriteStyleToIni(fp, TierSectionName(static_cast<EscalationTier>(i)), def.tierStyles[i]);
    }

    for (std::size_t i = 1; i < kBurstTypeCount; ++i) {
        const char* sec = BurstSectionName(static_cast<BurstEventType>(i));
        if (!sec) continue;
        const auto& bp = def.burstProfiles[i];
        const std::string meta = std::format(
            "[{}]\nEnabled={}\nDurationMs={}\n",
            sec, bp.enabled ? 1 : 0, bp.durationMs
        );
        std::fwrite(meta.data(), 1, meta.size(), fp);
        const std::string styleText = std::format(
            "Primary=#{:08X}\n"
            "Secondary=#{:08X}\n"
            "DropColor=#{:08X}\n"
            "OverrideDropColor={}\n"
            "EdgeSize={}\n"
            "Waveform={}\n"
            "Scope={}\n"
            "PeriodMs={}\n"
            "DutyCycle={:.4f}\n"
            "PhaseStep={:.4f}\n"
            "MinAlpha={:.4f}\n"
            "MaxAlpha={:.4f}\n"
            "HideOnOffPhase={}\n"
            "UseHsvBlend={}\n"
            "RainbowSpeedHz={:.4f}\n"
            "AllowInactive={}\n\n",
            bp.style.primary.ToHex(),
            bp.style.secondary.ToHex(),
            bp.style.dropColor.ToHex(),
            bp.style.overrideDropColor ? 1 : 0,
            bp.style.edgeSize,
            static_cast<int>(bp.style.waveform),
            static_cast<int>(bp.style.scope),
            bp.style.periodMs,
            bp.style.dutyCycle,
            bp.style.phaseStep,
            bp.style.minAlphaFactor,
            bp.style.maxAlphaFactor,
            bp.style.hideOnOffPhase ? 1 : 0,
            bp.style.useHsvBlend ? 1 : 0,
            bp.style.rainbowSpeedHz,
            bp.style.allowInactive ? 1 : 0
        );
        std::fwrite(styleText.data(), 1, styleText.size(), fp);
    }

    std::fclose(fp);
    return true;
}

void WantedLvlManager::ConfigureRuntime(bool enabled,
                               ClockSource clockSource,
                               InactiveStarPolicy inactivePolicy,
                               RGBA inactiveColor,
                               RGBA inactiveDropColor,
                               int inactiveEdgeSize,
                               bool rightToLeftLayout,
                               bool enableBurstEffects,
                               bool useCWantedPredicates,
                               bool showInactiveWhenZero) {
    std::lock_guard<std::mutex> lock(m_mutex);
    const ClockSource oldClock = m_settings.clockSource;
    if (oldClock != clockSource) {
        RebaseTimersLocked(oldClock, clockSource);
    }

    m_settings.enabled              = enabled;
    m_settings.clockSource          = clockSource;
    m_settings.inactivePolicy       = inactivePolicy;
    m_settings.inactiveColor        = inactiveColor;
    m_settings.inactiveDropColor    = inactiveDropColor;
    m_settings.inactiveEdgeSize     = std::clamp(inactiveEdgeSize, -1, kMaxEdgeSize);
    m_settings.rightToLeftLayout    = rightToLeftLayout;
    m_settings.enableBurstEffects   = enableBurstEffects;
    m_settings.useCWantedPredicates = useCWantedPredicates;
    m_settings.showInactiveWhenZero = showInactiveWhenZero;
    m_snapshot.enabled              = enabled;
}

void WantedLvlManager::SetEnabled(bool enabled) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_settings.enabled = enabled;
    m_snapshot.enabled = enabled;
}

void WantedLvlManager::SetManualOverride(const StarStyle& style, std::uint32_t ttlMs) {
    std::lock_guard<std::mutex> lock(m_mutex);
    const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);
    m_manualOverride = TimedStyle{
        SanitizeStyle(style, 1u),
        (ttlMs == 0) ? 0 : (nowMs + ttlMs)
    };
}

void WantedLvlManager::ClearManualOverride() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_manualOverride.reset();
}

void WantedLvlManager::SetTierStyle(EscalationTier tier, const StarStyle& style) {
    const std::size_t idx = static_cast<std::size_t>(tier);
    if (idx >= static_cast<std::size_t>(EscalationTier::Count)) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    m_settings.tierStyles[idx] = SanitizeStyle(style, 1u);
}

void WantedLvlManager::TriggerBurst(BurstEventType type, std::optional<std::uint32_t> overrideDurationMs) {
    const std::size_t idx = static_cast<std::size_t>(type);
    if (type == BurstEventType::None || idx >= kBurstTypeCount) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_settings.enableBurstEffects) return;

    const BurstProfile& profile = m_settings.burstProfiles[idx];
    if (!profile.enabled && !overrideDurationMs.has_value()) return;

    const std::uint32_t duration = overrideDurationMs.value_or(profile.durationMs);
    if (duration == 0) return;

    const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);
    m_activeBurstType      = type;
    m_activeBurstStartMs   = nowMs;
    m_activeBurstExpireMs  = nowMs + (std::max)(kMinPeriodMs, duration);
    m_snapshot.activeBurst = type;
}

void WantedLvlManager::ClearActiveBurst() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_activeBurstType      = BurstEventType::None;
    m_activeBurstStartMs   = 0;
    m_activeBurstExpireMs  = 0;
    m_snapshot.activeBurst = BurstEventType::None;
}

void WantedLvlManager::SetPerStarOverride(std::size_t starIndex, const StarStyle& style, std::uint32_t ttlMs) {
    if (starIndex >= kMaxStarSlots) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);
    m_perStarOverrides[starIndex] = TimedStyle{
        SanitizeStyle(style, 1u),
        (ttlMs == 0) ? 0 : (nowMs + ttlMs)
    };
}

void WantedLvlManager::ClearPerStarOverride(std::size_t starIndex) {
    if (starIndex >= kMaxStarSlots) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    m_perStarOverrides[starIndex].reset();
}

void WantedLvlManager::ClearAllPerStarOverrides() {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& slot : m_perStarOverrides) {
        slot.reset();
    }
}

void WantedLvlManager::ClearAllTransientState() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_manualOverride.reset();
    for (auto& slot : m_perStarOverrides) {
        slot.reset();
    }
    m_activeBurstType      = BurstEventType::None;
    m_activeBurstStartMs   = 0;
    m_activeBurstExpireMs  = 0;
    m_prevWantedLevel      = 0;
    m_snapshotInitialized  = false;
    m_inDrawWanted         = false;
    m_currentStarSlot      = 0;
    m_snapshot.wantedLevel = 0;
    m_snapshot.tier        = EscalationTier::None;
    m_snapshot.activeBurst = BurstEventType::None;
}

std::uint8_t WantedLvlManager::BeginDrawWanted(std::uint32_t realWantedLevel,
                                      bool& outForceAllSlots,
                                      bool& outSuppressVanillaBlink) {
    outForceAllSlots        = false;
    outSuppressVanillaBlink = false;

    LegacyStarProviderFn legacyFn = nullptr;
    std::uint8_t         maxStars = 6;
    bool                 enabled  = false;

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);
        RefreshWantedSnapshotLocked(nowMs);

        m_inDrawWanted     = true;
        m_currentStarSlot  = 0;
        m_lastStarX        = 0.0f;
        m_lastStarY        = 0.0f;
        m_lastFrameCounter = ReadFrameCounterSafe();

        const int level = static_cast<int>(realWantedLevel);
        m_snapshot.wantedLevel = level;
        m_snapshot.tier        = ClassifyTier(m_snapshot, m_settings.useCWantedPredicates);

        // Fallback level-transition detection when CWanted detours aren't active (e.g., SA-MP sync)
        if (m_snapshotInitialized && level != m_prevWantedLevel && m_settings.enableBurstEffects) {
            BurstEventType inferred = BurstEventType::None;
            if (level == 0 && m_prevWantedLevel > 0) {
                inferred = BurstEventType::LevelCleared;
            } else if (level > m_prevWantedLevel) {
                inferred = BurstEventType::LevelIncreased;
            } else if (level < m_prevWantedLevel) {
                inferred = BurstEventType::LevelDecreased;
            }

            if (inferred != BurstEventType::None) {
                const auto& bp = m_settings.burstProfiles[static_cast<std::size_t>(inferred)];
                if (bp.enabled && bp.durationMs > 0) {
                    m_activeBurstType      = inferred;
                    m_activeBurstStartMs   = nowMs;
                    m_activeBurstExpireMs  = nowMs + (std::max)(kMinPeriodMs, bp.durationMs);
                    m_snapshot.activeBurst = inferred;
                }
            }
        }
        m_prevWantedLevel     = level;
        m_snapshotInitialized = true;

        maxStars = m_snapshot.maxStars;
        enabled  = m_settings.enabled;
        legacyFn = m_legacyProvider;

        if (enabled) {
            outSuppressVanillaBlink = true;

            bool forceSlots = m_settings.showInactiveWhenZero
                || (m_settings.inactivePolicy != InactiveStarPolicy::KeepVanilla);

            if (!forceSlots && m_manualOverride && m_manualOverride->style.allowInactive) {
                forceSlots = true;
            }
            if (!forceSlots && m_activeBurstType != BurstEventType::None) {
                const auto& bp = m_settings.burstProfiles[static_cast<std::size_t>(m_activeBurstType)];
                if (bp.style.allowInactive) {
                    forceSlots = true;
                }
            }
            if (!forceSlots) {
                for (const auto& ov : m_perStarOverrides) {
                    if (ov && ov->style.allowInactive) {
                        forceSlots = true;
                        break;
                    }
                }
            }
            outForceAllSlots = forceSlots;
        }
    }

    // Query legacy provider outside WantedLvlManager::m_mutex (zero lock nesting)
    if (enabled && !outForceAllSlots && legacyFn) {
        if (legacyFn(0).forcedInactiveSlots) {
            outForceAllSlots = true;
        }
    }

    return maxStars;
}

void WantedLvlManager::EndDrawWanted() {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_inDrawWanted    = false;
    m_currentStarSlot = 0;
}

WantedSnapshot WantedLvlManager::GetLastSnapshot() const {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_snapshot;
}

std::uint8_t WantedLvlManager::GetMaxStars() const noexcept {
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_installed && m_snapshot.maxStars >= 1 && m_snapshot.maxStars <= kMaxStarSlots) {
            return m_snapshot.maxStars;
        }
    }
    return ReadMaxStarsRaw();
}

void WantedLvlManager::OnPrintStar(float x, float y, const char* text) {
    PrintStringFn        printFn           = nullptr;
    LegacyStarProviderFn legacyFn          = nullptr;
    bool                 enabled           = false;
    bool                 isActive          = false;
    std::size_t          logicalSlot       = 0;
    std::size_t          activeCount       = 0;
    std::uint64_t        nowMs             = 0;
    std::uint64_t        burstStartMs      = 0;
    bool                 hasBurst          = false;
    StarStyle            burstStyle{};
    std::optional<StarStyle> manualStyle{};
    std::optional<StarStyle> perStarStyle{};
    StarStyle            tierStyle{};
    InactiveStarPolicy   inactivePolicy    = InactiveStarPolicy::KeepVanilla;
    RGBA                 inactiveColor{};
    RGBA                 inactiveDropColor{};
    int                  inactiveEdgeSize  = -1;

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        printFn  = reinterpret_cast<PrintStringFn>(m_originalPrintString);
        legacyFn = m_legacyProvider;
        enabled  = m_settings.enabled;

        const std::uint32_t frame = ReadFrameCounterSafe();
        if (!m_inDrawWanted && frame != m_lastFrameCounter) {
            m_currentStarSlot  = 0;
            m_lastFrameCounter = frame;
        }

        const std::size_t rawSlot = m_currentStarSlot++;
        m_lastStarX = x;
        m_lastStarY = y;

        if (!printFn || !text) return;
        if (!enabled) {
            // Release lock before invoking original PrintString
        } else {
            nowMs = ReadClockMsLocked(m_settings.clockSource);
            PruneExpiredLocked(nowMs);

            const std::size_t maxStars = (std::max<std::size_t>)(1, m_snapshot.maxStars);
            logicalSlot = m_settings.rightToLeftLayout
                ? rawSlot
                : ((rawSlot < maxStars) ? (maxStars - 1 - rawSlot) : rawSlot);

            activeCount = static_cast<std::size_t>((std::max)(0, m_snapshot.wantedLevel));
            isActive    = (logicalSlot < activeCount);

            if (logicalSlot < kMaxStarSlots && m_perStarOverrides[logicalSlot]) {
                perStarStyle = m_perStarOverrides[logicalSlot]->style;
            }
            if (m_manualOverride) {
                manualStyle = m_manualOverride->style;
            }
            if (m_settings.enableBurstEffects && m_activeBurstType != BurstEventType::None) {
                const std::size_t bIdx = static_cast<std::size_t>(m_activeBurstType);
                if (bIdx < kBurstTypeCount) {
                    hasBurst     = true;
                    burstStartMs = m_activeBurstStartMs;
                    burstStyle   = m_settings.burstProfiles[bIdx].style;
                }
            }

            const std::size_t tIdx = static_cast<std::size_t>(m_snapshot.tier);
            tierStyle = (tIdx < static_cast<std::size_t>(EscalationTier::Count))
                ? m_settings.tierStyles[tIdx]
                : m_settings.tierStyles[0];

            inactivePolicy    = m_settings.inactivePolicy;
            inactiveColor     = m_settings.inactiveColor;
            inactiveDropColor = m_settings.inactiveDropColor;
            inactiveEdgeSize  = m_settings.inactiveEdgeSize;
        }
    }

    if (!enabled) {
        printFn(x, y, text);
        return;
    }

    // Fetch legacy state outside m_mutex
    LegacyStarRenderState legacy{};
    const bool hasLegacy = (legacyFn != nullptr);
    if (hasLegacy) {
        legacy = legacyFn(logicalSlot);
    }

    // 1. Per-star override
    if (perStarStyle && (isActive || perStarStyle->allowInactive)) {
        if (RenderStyledStar(*perStarStyle, logicalSlot, activeCount, nowMs, x, y, text, printFn)) {
            return;
        }
    }

    // 2. Manual global override
    if (manualStyle && (isActive || manualStyle->allowInactive)) {
        if (RenderStyledStar(*manualStyle, logicalSlot, activeCount, nowMs, x, y, text, printFn)) {
            return;
        }
    }

    // 3. Transient burst effect
    if (hasBurst && (isActive || burstStyle.allowInactive)) {
        const std::uint64_t elapsed = (nowMs >= burstStartMs) ? (nowMs - burstStartMs) : 0;
        if (RenderStyledStar(burstStyle, logicalSlot, activeCount, elapsed, x, y, text, printFn)) {
            return;
        }
    }

    // 4. Legacy provider fallback
    if (hasLegacy && (legacy.offPhase || legacy.hasFlash || legacy.starColor != 0 || legacy.inactiveColor != 0)) {
        if (legacy.offPhase) {
            return;
        }
        if (isActive) {
            const std::uint32_t hex = legacy.hasFlash ? legacy.flashColor : legacy.starColor;
            if (hex != 0) {
                ApplyStarColorOnly(RGBA::FromHex(hex));
            }
            printFn(x, y, text);
            return;
        }
        if (legacy.includeInactive) {
            const std::uint32_t hex = legacy.hasFlash ? legacy.flashColor : legacy.inactiveColor;
            if (hex != 0) {
                ApplyStarColorOnly(RGBA::FromHex(hex));
            }
            printFn(x, y, text);
            return;
        }
    }

    // 5. Active star tier style
    if (isActive) {
        if (!RenderStyledStar(tierStyle, logicalSlot, activeCount, nowMs, x, y, text, printFn)) {
            printFn(x, y, text);
        }
        return;
    }

    // 6. Inactive star policy
    switch (inactivePolicy) {
    case InactiveStarPolicy::KeepVanilla:
        printFn(x, y, text);
        return;
    case InactiveStarPolicy::Hide:
        return;
    case InactiveStarPolicy::CustomColor:
        ApplyFontStyle(inactiveColor, true, inactiveDropColor, inactiveEdgeSize);
        printFn(x, y, text);
        return;
    }
}

void WantedLvlManager::OnWantedEvent(BurstEventType type, CWanted* wanted, int newLevelHint) {
    // Filter out NPC/stale pointers outside m_mutex
    CWanted* localWanted = GetLocalWanted();
    if (!wanted || !localWanted || wanted != localWanted) {
        return;
    }

    const int observedLevel = (wanted != nullptr)
        ? static_cast<int>(wanted->m_nWantedLevel)
        : newLevelHint;

    std::lock_guard<std::mutex> lock(m_mutex);
    const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);

    BurstEventType resolved = type;
    if (resolved == BurstEventType::None && m_snapshotInitialized) {
        if (observedLevel == 0 && m_prevWantedLevel > 0) {
            resolved = BurstEventType::LevelCleared;
        } else if (observedLevel > m_prevWantedLevel) {
            resolved = BurstEventType::LevelIncreased;
        } else if (observedLevel < m_prevWantedLevel) {
            resolved = BurstEventType::LevelDecreased;
        }
    } else if (resolved == BurstEventType::LevelCleared && m_snapshotInitialized && m_prevWantedLevel == 0) {
        resolved = BurstEventType::None;
    }

    m_prevWantedLevel      = observedLevel;
    m_snapshot.wantedLevel = observedLevel;
    m_snapshotInitialized  = true;

    if (!m_settings.enableBurstEffects || resolved == BurstEventType::None) {
        return;
    }

    const std::size_t idx = static_cast<std::size_t>(resolved);
    if (idx >= kBurstTypeCount) return;

    const BurstProfile& profile = m_settings.burstProfiles[idx];
    if (!profile.enabled || profile.durationMs == 0) return;

    m_activeBurstType      = resolved;
    m_activeBurstStartMs   = nowMs;
    m_activeBurstExpireMs  = nowMs + (std::max)(kMinPeriodMs, profile.durationMs);
    m_snapshot.activeBurst = resolved;
}

void WantedLvlManager::OnUpdateWantedLevel(CWanted* wanted) {
    // Filter out NPC/stale pointers outside m_mutex
    CWanted* localWanted = GetLocalWanted();
    if (!wanted || !localWanted || wanted != localWanted) {
        return;
    }

    const int observedLevel = static_cast<int>(wanted->m_nWantedLevel);

    std::lock_guard<std::mutex> lock(m_mutex);
    const std::uint64_t nowMs = ReadClockMsLocked(m_settings.clockSource);

    BurstEventType resolved = BurstEventType::None;
    if (m_snapshotInitialized && observedLevel != m_prevWantedLevel) {
        if (observedLevel == 0 && m_prevWantedLevel > 0) {
            resolved = BurstEventType::LevelCleared;
        } else if (observedLevel > m_prevWantedLevel) {
            resolved = BurstEventType::LevelIncreased;
        } else if (observedLevel < m_prevWantedLevel) {
            resolved = BurstEventType::LevelDecreased;
        }
    }

    m_prevWantedLevel      = observedLevel;
    m_snapshot.wantedLevel = observedLevel;
    m_snapshotInitialized  = true;

    if (m_settings.useCWantedPredicates) {
        m_snapshot.miamiVice = wanted->AreMiamiViceRequired();
        m_snapshot.swat      = wanted->AreSwatRequired();
        m_snapshot.fbi       = wanted->AreFbiRequired();
        m_snapshot.army      = wanted->AreArmyRequired();
        m_snapshot.numHelis  = wanted->NumOfHelisRequired();
    }
    m_snapshot.tier = ClassifyTier(m_snapshot, m_settings.useCWantedPredicates);

    if (!m_settings.enableBurstEffects || resolved == BurstEventType::None) {
        return;
    }

    const std::size_t idx = static_cast<std::size_t>(resolved);
    if (idx >= kBurstTypeCount) return;

    const BurstProfile& profile = m_settings.burstProfiles[idx];
    if (!profile.enabled || profile.durationMs == 0) return;

    m_activeBurstType      = resolved;
    m_activeBurstStartMs   = nowMs;
    m_activeBurstExpireMs  = nowMs + (std::max)(kMinPeriodMs, profile.durationMs);
    m_snapshot.activeBurst = resolved;
}

void WantedLvlManager::OnMaximumWantedLevelChanged(int newMaxLevel) {
    const std::uint8_t clamped = static_cast<std::uint8_t>(
        std::clamp(newMaxLevel, 0, static_cast<int>(kMaxStarSlots))
    );

    std::lock_guard<std::mutex> lock(m_mutex);
    m_snapshot.logicMaxStars = clamped;
    m_snapshot.maxStars      = ReadMaxStarsRaw();
}

}
