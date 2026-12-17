#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <string>

class CWanted;

namespace WantedStarFX {

inline constexpr std::size_t kMaxStarSlots   = 16;
inline constexpr std::size_t kBurstTypeCount = 6;

// GTA:SA 1.0 US Addresses (HUD + Timer + CWanted)
namespace Addresses {
    namespace Hud {
        inline constexpr std::uintptr_t DrawWanted             = 0x0058D9A0; // __cdecl void()
        inline constexpr std::uintptr_t DrawWantedMaxStarsByte = 0x0058DDC9; // uint8_t (default: 6)
        inline constexpr std::uintptr_t DrawWantedPrintCall    = 0x0058DFD3; // E8 rel32 -> CFont::PrintString(float, float, const char*)
    }

    namespace Player {
        inline constexpr std::uintptr_t FindPlayerWanted       = 0x0056E230; // __cdecl CWanted*(int)
    }

    namespace Timer {
        inline constexpr std::uintptr_t FrameCounter           = 0x00B7CB4C; // uint32_t
        inline constexpr std::uintptr_t TimeInMilliseconds     = 0x00B7CB84; // uint32_t
    }

    namespace Wanted {
        inline constexpr std::uintptr_t AreMiamiViceRequired          = 0x00561F30;
        inline constexpr std::uintptr_t AreSwatRequired               = 0x00561F40;
        inline constexpr std::uintptr_t AreFbiRequired                = 0x00561F60;
        inline constexpr std::uintptr_t AreArmyRequired               = 0x00561F80;
        inline constexpr std::uintptr_t NumOfHelisRequired            = 0x00561FA0;
        inline constexpr std::uintptr_t Reset                         = 0x00562400;
        inline constexpr std::uintptr_t RegisterCrime                 = 0x00562410;
        inline constexpr std::uintptr_t RegisterCrime_Immediately     = 0x00562430;
        inline constexpr std::uintptr_t ReportCrimeNow                = 0x00562120;
        inline constexpr std::uintptr_t SetWantedLevel                = 0x00562470;
        inline constexpr std::uintptr_t CheatWantedLevel              = 0x00562540;
        inline constexpr std::uintptr_t SetWantedLevelNoDrop          = 0x00562570;
        inline constexpr std::uintptr_t ClearWantedLevelAndGoOnParole = 0x005625A0;
		inline constexpr std::uintptr_t UpdateWantedLevel             = 0x00561C90;
		inline constexpr std::uintptr_t SetMaximumWantedLevel         = 0x00561E70;
	}
}

struct RGBA {
    std::uint8_t r = 255;
    std::uint8_t g = 255;
    std::uint8_t b = 255;
    std::uint8_t a = 255;

    static constexpr RGBA FromHex(std::uint32_t rrggbbaa) noexcept {
        return {
            static_cast<std::uint8_t>((rrggbbaa >> 24) & 0xFFu),
            static_cast<std::uint8_t>((rrggbbaa >> 16) & 0xFFu),
            static_cast<std::uint8_t>((rrggbbaa >> 8)  & 0xFFu),
            static_cast<std::uint8_t>(rrggbbaa & 0xFFu)
        };
    }

    constexpr std::uint32_t ToHex() const noexcept {
        return (static_cast<std::uint32_t>(r) << 24)
             | (static_cast<std::uint32_t>(g) << 16)
             | (static_cast<std::uint32_t>(b) << 8)
             | static_cast<std::uint32_t>(a);
    }
};

enum class FlashWaveform : std::uint8_t {
    Solid = 0,
    Square,
    Sine,
    Triangle,
    Sawtooth,
    DoubleStrobe,
    PoliceSiren,
    RainbowHue
};

enum class StarScope : std::uint8_t {
    AllActive = 0,
    TopStarOnly,
    PerStarWave,
    AlternatingEvenOdd
};

enum class InactiveStarPolicy : std::uint8_t {
    KeepVanilla = 0,
    CustomColor,
    Hide
};

enum class ClockSource : std::uint8_t {
    GameTimeMs = 0, // CTimer::m_snTimeInMilliseconds (pauses with game/slow-mo)
    RealTimeMs      // GetTickCount64() (continues ticking in pause/menus)
};

enum class EscalationTier : std::uint8_t {
    None = 0,
    Level1,
    Level2,
    Level3_AirOrVice,
    Level4_Swat,
    Level5_Fbi,
    Level6_Army,
    Count
};

enum class BurstEventType : std::uint8_t {
    None = 0,
    LevelIncreased,
    LevelDecreased,
    LevelCleared,
    CrimeReported,
    CheatTriggered
};

static_assert(
    static_cast<std::size_t>(BurstEventType::CheatTriggered) + 1 == kBurstTypeCount,
    "kBurstTypeCount must match BurstEventType enumerators"
);

struct StarStyle {
    RGBA          primary           = RGBA::FromHex(0xFFD166FF);
    RGBA          secondary         = RGBA::FromHex(0xFF3333FF);
    RGBA          dropColor         = RGBA::FromHex(0x000000DC);
    bool          overrideDropColor = true;
    int           edgeSize          = 2;       // -1 = leave vanilla outline size intact

    FlashWaveform waveform          = FlashWaveform::Solid;
    StarScope     scope             = StarScope::AllActive;

    std::uint32_t periodMs          = 600;
    float         dutyCycle         = 0.50f;   // [0..1] for Square waveform
    float         phaseStep         = 0.1667f; // Per-star phase offset for PerStarWave
    float         minAlphaFactor    = 1.0f;    // [0..1] trough alpha multiplier
    float         maxAlphaFactor    = 1.0f;    // [0..1] peak alpha multiplier
    bool          hideOnOffPhase    = false;   // Skip CFont::PrintString when waveform <= 0.001
    bool          useHsvBlend       = false;   // Shortest-arc HSV interpolation
    float         rainbowSpeedHz    = 0.35f;   // Cycles/sec for RainbowHue
    bool          allowInactive     = true;    // Allow explicit per-star overrides on inactive slots
};

struct BurstProfile {
    bool          enabled    = true;
    std::uint32_t durationMs = 2500;
    StarStyle     style{};
};

struct WantedSnapshot {
    std::uint8_t   maxStars      = 6;
    bool           enabled       = true;
    bool           installed     = false;
    bool           detoursActive = false;
    int            wantedLevel   = 0;
    int            numHelis      = 0;
    bool           miamiVice     = false;
    bool           swat          = false;
    bool           fbi           = false;
    bool           army          = false;
    EscalationTier tier          = EscalationTier::None;
    BurstEventType activeBurst   = BurstEventType::None;
    std::uint8_t   logicMaxStars = 6;
};

struct Settings {
    bool               enabled              = true;
    bool               rightToLeftLayout    = true;
    ClockSource        clockSource          = ClockSource::RealTimeMs;
    InactiveStarPolicy inactivePolicy       = InactiveStarPolicy::KeepVanilla;
    RGBA               inactiveColor        = RGBA::FromHex(0x3A404A90);
    RGBA               inactiveDropColor    = RGBA::FromHex(0x00000080);
    int                inactiveEdgeSize     = 1;     // -1 = leave vanilla
    bool               showInactiveWhenZero = false; // Force drawing inactive slots even at 0 stars
    bool               enableBurstEffects   = true;
    bool               useCWantedPredicates = true;
    bool               useCWantedDetours    = true;

    std::array<StarStyle, static_cast<std::size_t>(EscalationTier::Count)> tierStyles{};
    std::array<BurstProfile, kBurstTypeCount>                              burstProfiles{};
};

// Legacy state fetched outside WantedLvlManager::m_mutex (zero lock nesting)
struct LegacyStarRenderState {
    bool          hasFlash            = false;
    bool          offPhase            = false;
    bool          includeInactive     = false;
    std::uint32_t flashColor          = 0;
    std::uint32_t starColor           = 0; // 0xRRGGBBAA (0 = none)
    std::uint32_t inactiveColor       = 0; // 0xRRGGBBAA (0 = none)
    bool          forcedInactiveSlots = false;
};

using LegacyStarProviderFn = LegacyStarRenderState(*)(std::size_t starIndex);

class WantedLvlManager {
public:
    static WantedLvlManager& Instance() noexcept;

    // Must be called on the main game thread AFTER MinHook is initialized.
    bool Install(HMODULE pluginModule = nullptr);
    void Uninstall();
    bool IsInstalled() const noexcept;
    bool IsPrintHookInstalled() const noexcept;
    bool AreDetoursInstalled() const noexcept;

    void SetLegacyStarProvider(LegacyStarProviderFn provider) noexcept;

    // Configuration management
    Settings GetDefaultSettings() const;
    void ApplySettings(const Settings& settings);
    Settings GetSettingsCopy() const;
    bool LoadFromIni(const std::string& iniPath);
    bool ReloadConfiguredIni();
    bool SaveDefaultIniIfMissing(const std::string& iniPath) const;

    // Partial runtime config update (used by Packet 252 action 106)
    void ConfigureRuntime(bool enabled,
                          ClockSource clockSource,
                          InactiveStarPolicy inactivePolicy,
                          RGBA inactiveColor,
                          RGBA inactiveDropColor,
                          int inactiveEdgeSize,
                          bool rightToLeftLayout,
                          bool enableBurstEffects,
                          bool useCWantedPredicates,
                          bool showInactiveWhenZero);

    // Live overrides
    void SetEnabled(bool enabled);
    void SetManualOverride(const StarStyle& style, std::uint32_t ttlMs = 0);
    void ClearManualOverride();

    void SetTierStyle(EscalationTier tier, const StarStyle& style);

    // Transient bursts
    void TriggerBurst(BurstEventType type, std::optional<std::uint32_t> overrideDurationMs = std::nullopt);
    void ClearActiveBurst();

    // Per-star overrides (0 = 1st/rightmost star, up to 15)
    void SetPerStarOverride(std::size_t starIndex, const StarStyle& style, std::uint32_t ttlMs = 0);
    void ClearPerStarOverride(std::size_t starIndex);
    void ClearAllPerStarOverrides();
    void ClearAllTransientState(); // Disconnect reset: keeps INI/tier settings

    // Hooked_DrawWanted integration
    std::uint8_t BeginDrawWanted(std::uint32_t realWantedLevel,
                                 bool& outForceAllSlots,
                                 bool& outSuppressVanillaBlink);
    void EndDrawWanted();

    // Telemetry
    WantedSnapshot GetLastSnapshot() const;
    std::uint8_t GetMaxStars() const noexcept;

    // Internal trampoline entry points
    void OnPrintStar(float x, float y, const char* text);
    void OnWantedEvent(BurstEventType type, CWanted* wanted, int newLevelHint = -1);

	void OnUpdateWantedLevel(CWanted* wanted);
	void OnMaximumWantedLevelChanged(int newMaxLevel);

private:
	WantedLvlManager();

	struct TimedStyle {
        StarStyle     style{};
        std::uint64_t expireAtMs = 0; // 0 = persistent
    };

    static std::uintptr_t ResolveRelCallTargetSafe(std::uintptr_t callSite) noexcept;
    static std::uint8_t   ReadMaxStarsRaw() noexcept;
    static CWanted*       GetLocalWanted() noexcept;
    static EscalationTier ClassifyTier(const WantedSnapshot& snap, bool usePredicates) noexcept;
    static std::string    ResolveSiblingIniPath(HMODULE pluginModule);

    std::uint64_t ReadClockMsLocked(ClockSource src) noexcept;
    void          RebaseTimersLocked(ClockSource oldSrc, ClockSource newSrc) noexcept;
    void          PruneExpiredLocked(std::uint64_t nowMs) noexcept;
    void          RefreshWantedSnapshotLocked(std::uint64_t nowMs);
    bool          InstallDetoursLocked();
    void          RemoveDetoursLocked();

    mutable std::mutex m_mutex;
    Settings           m_settings{};
    std::string        m_iniPath;
    WantedSnapshot     m_snapshot{};
    int                m_prevWantedLevel     = 0;
    bool               m_snapshotInitialized = false;

    // Wrap-safe monotonic accumulator for CTimer::m_snTimeInMilliseconds
    bool          m_gameClockInitialized = false;
    std::uint32_t m_lastRawGameMs        = 0;
    std::uint64_t m_accumulatedGameMs    = 0;

    std::optional<TimedStyle>                            m_manualOverride{};
    std::array<std::optional<TimedStyle>, kMaxStarSlots> m_perStarOverrides{};

    BurstEventType m_activeBurstType     = BurstEventType::None;
    std::uint64_t  m_activeBurstStartMs  = 0;
    std::uint64_t  m_activeBurstExpireMs = 0;

    // Render-thread slot tracking
    bool          m_inDrawWanted     = false;
    std::uint32_t m_lastFrameCounter = 0xFFFFFFFFu;
    float         m_lastStarX        = 0.0f;
    float         m_lastStarY        = 0.0f;
    std::size_t   m_currentStarSlot  = 0;

    // Hook state
    LegacyStarProviderFn m_legacyProvider      = nullptr;
    bool                 m_installed           = false;
    bool                 m_printHookInstalled  = false;
    bool                 m_detoursInstalled    = false;
    std::uintptr_t       m_originalPrintString = 0;
};

}
