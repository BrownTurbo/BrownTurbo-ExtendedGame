#include "game_extensions.h"
#include "defs.h"
#include "packet_handler.h"
#include "utils.h"
#include "wanted_star_fx.h"

#include <game_sa/CAERadioTrackManager.h>
#include <game_sa/CCamera.h>
#include <game_sa/CClouds.h>
#include <game_sa/CCoronas.h>
#include <game_sa/CFileLoader.h>
#include <game_sa/CFont.h>
#include <game_sa/CHud.h>
#include <game_sa/CHudColours.h>
#include <game_sa/CModelInfo.h>
#include <game_sa/CPad.h>
#include <game_sa/CPed.h>
#include <game_sa/CPlantMgr.h>
#include <game_sa/CPlayerPed.h>
#include <game_sa/CStreaming.h>
#include <game_sa/CTaskSimpleJetpack.h>
#include <game_sa/CTimer.h>
#include <game_sa/CTxdStore.h>
#include <game_sa/CVehicle.h>
#include <game_sa/CWanted.h>
#include <game_sa/CWaterLevel.h>
#include <game_sa/CWeapon.h>
#include <game_sa/CWorld.h>
#include <plugin.h>
#include <MinHook.h>
#include <RenderWare.h>

#include <windows.h>
#include <array>
#include <atomic>
#include <cmath>
#include <cstring>
#include <format>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace GameExtensions {

// State variables
static float g_fAircraftHeightLimit = 800.0f; // Default GTA:SA limit is 800.0f
static float g_fAircraftHeightLimitForGame = 800.0f;
static float g_fJetpackHeightLimit = 100.0f; // Default GTA:SA limit is 100.0f

// Jetpack clump placement & orientation state
// Vanilla default offset: { 0.1f, 0.08f, 0.0f }, axis { 0.0f, 1.0f, 0.0f }, angle 90.0f
// For the custom umbrella jetpack (Y center in DFF is shifted by +0.462m):
// Compensating Y by -0.462m (0.08 - 0.462 = -0.38m) aligns the umbrella shaft snugly onto CJ's spine.
static CVector g_vecJetpackOffset = { 0.10f, -0.38f, 0.00f };
static CVector g_vecJetpackRotAxis = { 0.00f, 1.00f, 0.00f };
static float g_fJetpackRotAngle = 90.0f;

// Original opcode at 0x67F26A in CTaskSimpleJetPack::ProcessThrust:
// 8B 47 14 (mov eax, [edi + 0x14])
// When height limit is active, jump straight to 0x67F2A9 (fld dword ptr [0x858B50] -> loads 0.0f):
// Target offset: 0x67F2A9 - (0x67F26A + 2) = 0x3D
// Patch: { 0xEB, 0x3D, 0x90 } (jmp short +0x3D, nop)
static const uint8_t s_origThrustDampingOpcode[3] = { 0x8B, 0x47, 0x14 };
static const uint8_t s_patchThrustZeroOpcode[3] = { 0xEB, 0x3D, 0x90 };
static bool s_bJetpackThrustPatched = false;
static bool bInfiniteSprint = false;
static bool bSunEnabled = true;

static bool bMoonEnabled = true;
static bool bStarsEnabled = true;
static bool bLowCloudsEnabled = true;
static bool bFluffyCloudsEnabled = true;
static bool bRainbowEnabled = true;
static float g_fWaterLevel = 0.0f;
static float g_fWaterWaveHeight = 0.0f;
static float g_fRequestedWaterWaveHeight = 0.0f;
static constexpr float WATER_WAVE_PERCENT_SCALE = 0.01f;
static bool bRestoreNativeWaterWaves = false;
static bool bWaterLevelOverrideEnabled = false;
static bool bIncludeWorldNonSeaWater = false;
static bool bIncludeWorldSeaWater = false;
static bool bIncludeOutsideWorldWater = false;
static bool bWaterRenderOrderEnabled = false;
static constexpr size_t WATER_WORLD_VERTEX_COUNT = 0x3FD;
static std::array<float, WATER_WORLD_VERTEX_COUNT> g_WorldWaterDefaultLevels {};
static bool bWorldWaterDefaultsCaptured = false;
static constexpr std::array<uintptr_t, 2> AIRCRAFT_HEIGHT_LIMIT_OPERANDS { { 0x6D2614, 0x6D2625 } };
static std::array<uint32_t, AIRCRAFT_HEIGHT_LIMIT_OPERANDS.size()> g_AircraftHeightLimitOriginalOperands {};
static bool bAircraftHeightLimitOperandsCaptured = false;
static constexpr uintptr_t SUN_RENDER_FUNCTION = 0x6FC5A0;
static constexpr uintptr_t SUN_REFLECTION_FUNCTION = 0x6FBAA0;
static std::array<uint8_t, 2> g_SunRenderOriginalOpcodes {};
static bool bSunRenderOriginalOpcodesCaptured = false;

struct WaterRenderOrderPatch {
	uintptr_t address;
	size_t size;
	std::array<uint8_t, 6> originalBytes {};
};

static std::array<WaterRenderOrderPatch, 8> g_WaterRenderOrderPatches { { { 0x53DFF5, 1 },
	{ 0x53E133, 2 },
	{ 0x53E132, 1 },
	{ 0x53E156, 3 },
	{ 0x53DF4B, 4 },
	{ 0x53E159, 5 },
	{ 0x5DBC4C, 6 },
	{ 0x53E103, 5 } } };
static bool bWaterRenderOrderBytesCaptured = false;

static uint32_t nHUDComponents = HUD_COMPONENT_ALL; // 511

struct HUDColoursOverride {
	uint32_t ammoColor = 0;
	uint32_t weaponIconColor = 0;
	uint32_t healthColor = 0;
	uint32_t oxygenColor = 0;
	uint32_t armourColor = 0;
	uint32_t radarColor = 0;
	uint32_t crosshairColor = 0;
	uint32_t moneyColor = 0;
	uint32_t moneySymbolColor = 0;
	uint32_t laserDotColor = 0;
	uint32_t wantedColor = 0;
	uint32_t wantedStarColors[MAX_WANTED_STARS] = { 0, 0, 0, 0, 0, 0 };
	uint32_t wantedInactiveColor = 0; // 0 = vanilla (hide inactive stars), non-zero = draw all 6 slots
	uint32_t radioColor = 0;
	uint32_t radioTuningColor = 0;
	uint32_t clockColor = 0;
};
static HUDColoursOverride g_HUDColours;

static uint32_t s_nWantedStarDrawIndex = 0;
static uint32_t s_nActiveWantedLevelForDraw = 0;
struct WantedStarFlashState {
	bool active = false;
	bool offPhase = false;
	bool infinite = false;
	bool startOffPhase = true;
	bool includeInactive = false;
	bool wasActiveForWanted = false;
	uint64_t startTick = 0;
	uint32_t cycles = 0;
	uint32_t intervalMs = 500;
	uint32_t flashColor = 0x808080FF;
};
static WantedStarFlashState s_wantedStarFlash[MAX_WANTED_STARS];
static bool s_bDrawingForcedInactiveSlots = false;
static std::mutex s_wantedStateMutex;
static uint32_t s_nWantedColorDrawIndex = 0;

static WantedStarFX::LegacyStarRenderState QueryLegacyWantedStarState(std::size_t starIndex)
{
	WantedStarFX::LegacyStarRenderState out {};
	std::lock_guard<std::mutex> lock(s_wantedStateMutex);
	out.inactiveColor = g_HUDColours.wantedInactiveColor;
	out.forcedInactiveSlots = s_bDrawingForcedInactiveSlots;
	if (starIndex < MAX_WANTED_STARS) {
		const WantedStarFlashState& f = s_wantedStarFlash[starIndex];
		out.hasFlash = f.active;
		out.offPhase = f.offPhase;
		out.includeInactive = f.includeInactive;
		out.flashColor = f.flashColor;
		out.starColor = g_HUDColours.wantedStarColors[starIndex];
	}
	return out;
}

// Vision states
static bool bNightVision = false;
static bool s_bNightVisionActive = false;
static bool bThermalVision = false;
static bool s_bThermalVisionActive = false;

// Weapon reload states
static bool bNoReload = false;
static bool bSwitchReload = true;
static bool bQuickReload = false;

// Physics & movement states
static bool bInfiniteOxygen = false;
static bool s_bInfiniteOxygenActive = false;
static std::unordered_map<uint16_t, uint8_t> g_PlayerPedAnims; // 0=default, 1=ped, 2=player
static bool bAnyPedAnims = false;
static bool bPlayerCursor = false;

// Plane radar color state
static bool bPlaneRadarColorSet = false;
static uint32_t nPlaneRadarColor = 0xFFFFFFFF;

// Sun color state
static bool bSunColorSet = false;
static uint32_t nSunCoreColor = 0xFFFFFFFF;
static uint32_t nSunCoronaColor = 0xFFFFFFFF;

// Moon color state
static bool bMoonColorSet = false;
static uint32_t nMoonColor = 0xFFFFFFFF;

// Vehicle speed blur motion state
static bool bVehicleBlurEnabled = false;
static uint8_t nVehicleBlurIntensity = 36;

// Traffic-light overrides & main-thread-sampled native states (GTA:SA 1.0 US CTrafficLights::* at 0x49D2D0+)
// Single-atomic override per channel: TRAFFIC_LIGHT_AUTO (255) = unoverridden; 0..3 = forced state.
static std::atomic<uint8_t> nTrafficLightOverrideNS { TRAFFIC_LIGHT_AUTO };
static std::atomic<uint8_t> nTrafficLightOverrideWE { TRAFFIC_LIGHT_AUTO };
static std::atomic<uint8_t> nTrafficLightOverridePeds { TRAFFIC_LIGHT_AUTO };

// Sampled each frame on the main game thread in Process() so network threads never invoke GTA functions.
static std::atomic<uint8_t> nCachedNativeLightNS { TRAFFIC_LIGHT_UNKNOWN };
static std::atomic<uint8_t> nCachedNativeLightWE { TRAFFIC_LIGHT_UNKNOWN };
static std::atomic<uint8_t> nCachedNativeLightPeds { TRAFFIC_LIGHT_UNKNOWN };

static std::atomic_bool bTrafficLightHooksInstalled { false };
static std::atomic<DWORD> nGameThreadId { 0 };
static std::mutex g_trafficLightLifecycleMutex;

using TrafficLightFn = uint8_t(__cdecl*)();

static constexpr uintptr_t TL_CARS1_ADDRESS = 0x49D2D0;
static constexpr uintptr_t TL_CARS2_ADDRESS = 0x49D310;
static constexpr uintptr_t TL_CARS1_VISUAL_ADDRESS = 0x49D350;
static constexpr uintptr_t TL_CARS2_VISUAL_ADDRESS = 0x49D3A0;
static constexpr uintptr_t TL_PEDS_ADDRESS = 0x49D400;

static TrafficLightFn g_origLightForCars1 = nullptr;
static TrafficLightFn g_origLightForCars2 = nullptr;
static TrafficLightFn g_origLightForCars1Visual = nullptr;
static TrafficLightFn g_origLightForCars2Visual = nullptr;
static TrafficLightFn g_origLightForPeds = nullptr;

// Hook detours always return a valid eTrafficLightsState (0..3) expected by GTA game/visual logic.
static uint8_t __cdecl Hooked_LightForCars1()
{
	const uint8_t overrideState = nTrafficLightOverrideNS.load(std::memory_order_acquire);
	if (overrideState != TRAFFIC_LIGHT_AUTO) {
		return overrideState;
	}
	return g_origLightForCars1 ? g_origLightForCars1() : TRAFFIC_LIGHT_OFF;
}

static uint8_t __cdecl Hooked_LightForCars2()
{
	const uint8_t overrideState = nTrafficLightOverrideWE.load(std::memory_order_acquire);
	if (overrideState != TRAFFIC_LIGHT_AUTO) {
		return overrideState;
	}
	return g_origLightForCars2 ? g_origLightForCars2() : TRAFFIC_LIGHT_OFF;
}

static uint8_t __cdecl Hooked_LightForCars1Visual()
{
	const uint8_t overrideState = nTrafficLightOverrideNS.load(std::memory_order_acquire);
	if (overrideState != TRAFFIC_LIGHT_AUTO) {
		return overrideState;
	}
	return g_origLightForCars1Visual ? g_origLightForCars1Visual() : TRAFFIC_LIGHT_OFF;
}

static uint8_t __cdecl Hooked_LightForCars2Visual()
{
	const uint8_t overrideState = nTrafficLightOverrideWE.load(std::memory_order_acquire);
	if (overrideState != TRAFFIC_LIGHT_AUTO) {
		return overrideState;
	}
	return g_origLightForCars2Visual ? g_origLightForCars2Visual() : TRAFFIC_LIGHT_OFF;
}

static uint8_t __cdecl Hooked_LightForPeds()
{
	const uint8_t overrideState = nTrafficLightOverridePeds.load(std::memory_order_acquire);
	if (overrideState != TRAFFIC_LIGHT_AUTO) {
		return overrideState;
	}
	return g_origLightForPeds ? g_origLightForPeds() : TRAFFIC_LIGHT_OFF;
}

struct TrafficLightHookEntry {
	uintptr_t address;
	void* detour;
	TrafficLightFn* original;
	const char* name;
};

static const TrafficLightHookEntry TRAFFIC_LIGHT_HOOKS[] = {
	{ TL_CARS1_ADDRESS, reinterpret_cast<void*>(&Hooked_LightForCars1), &g_origLightForCars1, "LightForCars1" },
	{ TL_CARS2_ADDRESS, reinterpret_cast<void*>(&Hooked_LightForCars2), &g_origLightForCars2, "LightForCars2" },
	{ TL_CARS1_VISUAL_ADDRESS, reinterpret_cast<void*>(&Hooked_LightForCars1Visual), &g_origLightForCars1Visual, "LightForCars1_Visual" },
	{ TL_CARS2_VISUAL_ADDRESS, reinterpret_cast<void*>(&Hooked_LightForCars2Visual), &g_origLightForCars2Visual, "LightForCars2_Visual" },
	{ TL_PEDS_ADDRESS, reinterpret_cast<void*>(&Hooked_LightForPeds), &g_origLightForPeds, "LightForPeds" },
};

static void ClearTrafficLightOriginals()
{
	g_origLightForCars1 = nullptr;
	g_origLightForCars2 = nullptr;
	g_origLightForCars1Visual = nullptr;
	g_origLightForCars2Visual = nullptr;
	g_origLightForPeds = nullptr;
	nCachedNativeLightNS.store(TRAFFIC_LIGHT_UNKNOWN, std::memory_order_release);
	nCachedNativeLightWE.store(TRAFFIC_LIGHT_UNKNOWN, std::memory_order_release);
	nCachedNativeLightPeds.store(TRAFFIC_LIGHT_UNKNOWN, std::memory_order_release);
}

// Enforced to execute only on the main GTA game thread (established in Process()) and synchronized against hook teardown
static void SampleNativeTrafficLightStates()
{
	const DWORD gameTid = nGameThreadId.load(std::memory_order_acquire);
	if (gameTid == 0 || GetCurrentThreadId() != gameTid) {
		return;
	}

	std::unique_lock<std::mutex> lock(g_trafficLightLifecycleMutex, std::try_to_lock);
	if (!lock.owns_lock() || !bTrafficLightHooksInstalled.load(std::memory_order_acquire)) {
		return;
	}

	if (g_origLightForCars1) {
		nCachedNativeLightNS.store(g_origLightForCars1(), std::memory_order_release);
	}
	if (g_origLightForCars2) {
		nCachedNativeLightWE.store(g_origLightForCars2(), std::memory_order_release);
	}
	if (g_origLightForPeds) {
		nCachedNativeLightPeds.store(g_origLightForPeds(), std::memory_order_release);
	}
}

static bool InstallTrafficLightHooks()
{
	std::lock_guard<std::mutex> lock(g_trafficLightLifecycleMutex);
	if (bTrafficLightHooksInstalled.load(std::memory_order_acquire)) {
		return true;
	}

	constexpr size_t HOOK_COUNT = sizeof(TRAFFIC_LIGHT_HOOKS) / sizeof(TRAFFIC_LIGHT_HOOKS[0]);
	size_t createdCount = 0;

	for (size_t i = 0; i < HOOK_COUNT; ++i) {
		*TRAFFIC_LIGHT_HOOKS[i].original = nullptr;
		const MH_STATUS status = MH_CreateHook(
			reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[i].address),
			TRAFFIC_LIGHT_HOOKS[i].detour,
			reinterpret_cast<void**>(TRAFFIC_LIGHT_HOOKS[i].original));

		if (status != MH_OK || *TRAFFIC_LIGHT_HOOKS[i].original == nullptr) {
			ClientLog(LogLevel::Warning, std::format("Failed to create traffic-light hook {} at 0x{:08X} (status={}, trampoline={}); traffic-light API unavailable", TRAFFIC_LIGHT_HOOKS[i].name, TRAFFIC_LIGHT_HOOKS[i].address, static_cast<int>(status), *TRAFFIC_LIGHT_HOOKS[i].original != nullptr));
			if (status == MH_OK) {
				MH_RemoveHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[i].address));
			}
			for (size_t j = 0; j < createdCount; ++j) {
				MH_RemoveHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[j].address));
			}
			ClearTrafficLightOriginals();
			return false;
		}
		++createdCount;
	}

	for (size_t i = 0; i < HOOK_COUNT; ++i) {
		const MH_STATUS status = MH_EnableHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[i].address));
		if (status != MH_OK) {
			ClientLog(LogLevel::Warning, std::format("Failed to enable traffic-light hook {} at 0x{:08X} (status={}); rolling back", TRAFFIC_LIGHT_HOOKS[i].name, TRAFFIC_LIGHT_HOOKS[i].address, static_cast<int>(status)));
			for (size_t j = 0; j < createdCount; ++j) {
				MH_DisableHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[j].address));
				MH_RemoveHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[j].address));
			}
			ClearTrafficLightOriginals();
			return false;
		}
	}

	bTrafficLightHooksInstalled.store(true, std::memory_order_release);
	ClientLog(LogLevel::Info, "Installed GTA:SA traffic-light state hooks");
	return true;
}

static void RemoveTrafficLightHooks()
{
	std::lock_guard<std::mutex> lock(g_trafficLightLifecycleMutex);
	if (!bTrafficLightHooksInstalled.exchange(false, std::memory_order_acq_rel)) {
		return;
	}

	constexpr size_t HOOK_COUNT = sizeof(TRAFFIC_LIGHT_HOOKS) / sizeof(TRAFFIC_LIGHT_HOOKS[0]);
	for (size_t i = 0; i < HOOK_COUNT; ++i) {
		MH_DisableHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[i].address));
		MH_RemoveHook(reinterpret_cast<void*>(TRAFFIC_LIGHT_HOOKS[i].address));
	}

	ClearTrafficLightOriginals();
	ClientLog(LogLevel::Info, "Removed GTA:SA traffic-light state hooks");
}

// Pause menu tracking state
static bool s_bMenuWasActive = false;
static uint8_t s_nMenuLastPage = 0;

static std::unordered_map<uint16_t, uint8_t> g_PlayerKnockOffBike;
static std::unordered_map<uint16_t, bool> g_PlayerFireProof;

// Function pointers for original hooked routines
using VolumetricCloudsRender_t = void(__cdecl*)();
static VolumetricCloudsRender_t g_origVolumetricCloudsRender = nullptr;

using WaterLevelInitialise_t = void(__cdecl*)();
static WaterLevelInitialise_t g_origWaterLevelInitialise = nullptr;

using PreRenderWater_t = void(__cdecl*)();
static PreRenderWater_t g_origPreRenderWater = nullptr;

using DrawAmmo_t = void(__cdecl*)(CPed*, int, int, float);
static DrawAmmo_t g_origDrawAmmo = nullptr;

using DrawWeaponIcon_t = void(__cdecl*)(CPed*, int, int, float);
static DrawWeaponIcon_t g_origDrawWeaponIcon = nullptr;

using RenderHealthBar_t = void(__cdecl*)(int, int, int);
static RenderHealthBar_t g_origRenderHealthBar = nullptr;

using RenderBreathBar_t = void(__cdecl*)(int, int, int);
static RenderBreathBar_t g_origRenderBreathBar = nullptr;

using RenderArmorBar_t = void(__cdecl*)(int, int, int);
static RenderArmorBar_t g_origRenderArmorBar = nullptr;

using DrawRadar_t = void(__cdecl*)();
static DrawRadar_t g_origDrawRadar = nullptr;

using DrawCrossHairs_t = void(__cdecl*)();
static DrawCrossHairs_t g_origDrawCrossHairs = nullptr;

using DrawWanted_t = void(__cdecl*)();
static DrawWanted_t g_origDrawWanted = nullptr;

using DisplayRadioName_t = void(__thiscall*)(CAERadioTrackManager*);
static DisplayRadioName_t g_origDisplayRadioName = nullptr;

static bool bInitialized = false;

// Memory Patch Helpers
static void ApplyMoonPatch(bool enable)
{
	if (enable) {
		// Original bytes at 0x713A05 in CClouds::Render: jge 0x713D2A
		uint8_t origBytes[6] = { 0x0F, 0x8D, 0x1F, 0x03, 0x00, 0x00 };
		plugin::patch::SetRaw(0x713A05, origBytes, 6);
	} else {
		// Unconditionally jump past moon rendering to 0x713D2A
		uint8_t patchBytes[6] = { 0xE9, 0x20, 0x03, 0x00, 0x00, 0x90 };
		plugin::patch::SetRaw(0x713A05, patchBytes, 6);
	}
}

static void ApplyStarsPatch(bool enable)
{
	if (enable) {
		// Original bytes at 0x713D2A in CClouds::Render: cmp bl, 0x16; jae 0x713D3B
		uint8_t origBytes[5] = { 0x80, 0xFB, 0x16, 0x73, 0x0C };
		plugin::patch::SetRaw(0x713D2A, origBytes, 5);
	} else {
		// Unconditionally jump past stars rendering to 0x71401E
		uint8_t patchBytes[5] = { 0xE9, 0xEF, 0x02, 0x00, 0x00 };
		plugin::patch::SetRaw(0x713D2A, patchBytes, 5);
	}
}

static void ApplyLowCloudsPatch(bool enable)
{
	if (enable) {
		uint8_t origBytes[5] = { 0x33, 0xF6, 0xEB, 0x06, 0x8B };
		plugin::patch::SetRaw(0x71413B, origBytes, 5);
	} else {
		uint8_t patchBytes[5] = { 0xE9, 0xEA, 0x00, 0x00, 0x00 };
		plugin::patch::SetRaw(0x71413B, patchBytes, 5);
	}
}

static void ApplyRainbowPatch(bool enable)
{
	if (enable) {
		uint8_t origBytes[6] = { 0x0F, 0x8B, 0x46, 0x01, 0x00, 0x00 };
		plugin::patch::SetRaw(0x714240, origBytes, 6);
	} else {
		uint8_t patchBytes[6] = { 0xE9, 0x47, 0x01, 0x00, 0x00, 0x90 };
		plugin::patch::SetRaw(0x714240, patchBytes, 6);
	}
}

static void ApplyMoneyPatch(bool enable)
{
	if (enable) {
		uint8_t origBytes[6] = { 0x0F, 0x84, 0x95, 0x01, 0x00, 0x00 }; // je 0x58F618
		plugin::patch::SetRaw(0x58F47D, origBytes, 6);
	} else {
		uint8_t patchBytes[6] = { 0xE9, 0x96, 0x01, 0x00, 0x00, 0x90 }; // jmp 0x58F618; nop
		plugin::patch::SetRaw(0x58F47D, patchBytes, 6);
	}
}

static void ApplyLaserDotColorPatch(uint32_t col)
{
	if (col != 0) {
		plugin::patch::SetUChar(0x73AA83, static_cast<uint8_t>(col & 0xFF)); // Alpha
		plugin::patch::SetUChar(0x73AA88, static_cast<uint8_t>((col >> 8) & 0xFF)); // Blue
		plugin::patch::SetUChar(0x73AA8A, static_cast<uint8_t>((col >> 16) & 0xFF)); // Green
		plugin::patch::SetUChar(0x73AA8C, static_cast<uint8_t>((col >> 24) & 0xFF)); // Red
	} else {
		plugin::patch::SetUChar(0x73AA83, 0xFF);
		plugin::patch::SetUChar(0x73AA88, 0x00);
		plugin::patch::SetUChar(0x73AA8A, 0x00);
		plugin::patch::SetUChar(0x73AA8C, 0x80);
	}
}

static void keep_byte(uintptr_t address, bool targetState, bool& currentState)
{
	if (targetState) {
		*reinterpret_cast<uint8_t*>(address) = 1;
		currentState = true;
	} else if (currentState) {
		*reinterpret_cast<uint8_t*>(address) = 0;
		currentState = false;
	}
}

// Real callees of the hooked CALL sites (captured at install time, never assumed)
static uintptr_t s_dwOrigWanted = 0, s_dwOrigRadio = 0, s_dwOrigRadioTuning = 0, s_dwOrigClock = 0, s_dwOrigMoneyPrint = 0;
static uintptr_t s_dwOrigMoonA = 0, s_dwOrigMoonB = 0;
static uint8_t* s_pRgbaWanted = nullptr; // Captured pRgba pointer for wanted star color hook

// Resolves the callee of an `E8 rel32` call site (0 if the site is not a CALL).
static uintptr_t ResolveCallTarget(uintptr_t site)
{
	if (*reinterpret_cast<uint8_t*>(site) != 0xE8)
		return 0;
	return site + 5 + *reinterpret_cast<int32_t*>(site + 1);
}

static bool HookCallSite(uintptr_t site, void* thunk, uintptr_t& origTarget, const char* name)
{
	if (origTarget)
		return true;
	const uintptr_t target = ResolveCallTarget(site);
	if (!target) {
		const uint8_t* b = reinterpret_cast<const uint8_t*>(site);
		ClientLog(LogLevel::Warning, std::format("HookCallSite({}): 0x{:08X} is not a CALL ({:02X} {:02X} {:02X} {:02X} {:02X}), skipping", name, site, unsigned(b[0]), unsigned(b[1]), unsigned(b[2]), unsigned(b[3]), unsigned(b[4])));
		return false;
	}
	origTarget = target;
	plugin::patch::RedirectCall(site, thunk);
	ClientLog(LogLevel::Info, std::format("HookCallSite({}): 0x{:08X} original callee = 0x{:08X}", name, site, target));
	return true;
}

static void UnhookCallSite(uintptr_t site, uintptr_t& origTarget)
{
	if (!origTarget)
		return;
	plugin::patch::RedirectCall(site, reinterpret_cast<void*>(origTarget));
	origTarget = 0;
}

// Swaps `len` bytes at `addr` from -> to, only if the live bytes are exactly `from`
// (same guard idiom as InstallPedAnimsHook). Already being in the target state is a silent no-op.
static bool SwapBytes(uintptr_t addr, const uint8_t* from, const uint8_t* to, size_t len, const char* name)
{
	const void* live = reinterpret_cast<const void*>(addr);
	if (memcmp(live, to, len) == 0)
		return true;
	if (memcmp(live, from, len) != 0) {
		ClientLog(LogLevel::Warning, std::format("{}: unexpected bytes at 0x{:08X}, skipping", name, addr));
		return false;
	}
	plugin::patch::SetRaw(addr, const_cast<uint8_t*>(to), len);
	return true;
}

static void ApplyClockPatch(bool enable)
{
	static const uint8_t origBytes[6] = { 0x0F, 0x85, 0x16, 0x01, 0x00, 0x00 }; // jne 0x58EC30
	static const uint8_t patchBytes[6] = { 0xE9, 0x17, 0x01, 0x00, 0x00, 0x90 }; // jmp 0x58EC30; nop
	if (enable) {
		SwapBytes(0x58EB14, patchBytes, origBytes, 6, "ApplyClockPatch(show)");
	} else {
		SwapBytes(0x58EB14, origBytes, patchBytes, 6, "ApplyClockPatch(hide)");
	}
}

static bool IsReadableMemory(const void* p, size_t len)
{
	MEMORY_BASIC_INFORMATION mbi {};
	if (!VirtualQuery(p, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT)
		return false;
	if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS))
		return false;
	return reinterpret_cast<uintptr_t>(p) + len <= reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
}

static bool IsOnCurrentStack(const void* p)
{
	const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
	return p >= tib->StackLimit && p < tib->StackBase;
}

static const uint8_t g_origSunMoves[6][4] = {
	{ 0x66, 0x89, 0x46, 0x30 }, // 0x55F9B2: mov [esi+30h], ax
	{ 0x66, 0x89, 0x46, 0x32 }, // 0x55F9DD: mov [esi+32h], ax
	{ 0x66, 0x89, 0x46, 0x34 }, // 0x55FA08: mov [esi+34h], ax
	{ 0x66, 0x89, 0x46, 0x36 }, // 0x55FA33: mov [esi+36h], ax
	{ 0x66, 0x89, 0x46, 0x38 }, // 0x55FA5E: mov [esi+38h], ax
	{ 0x66, 0x89, 0x46, 0x3A } // 0x55FA8D: mov [esi+3Ah], ax
};
static const uintptr_t g_sunMoveAddrs[6] = {
	0x55F9B2, 0x55F9DD, 0x55FA08, 0x55FA33, 0x55FA5E, 0x55FA8D
};

static void ApplyNoReloadPatch(bool enable)
{
	static const uint8_t orig[1] = { 0x48 };
	static const uint8_t nop[1] = { 0x90 };
	SwapBytes(0x7428AF, enable ? orig : nop, enable ? nop : orig, sizeof(orig), "NoReload");
}

static void ApplySwitchReloadPatch(bool enable)
{ // enable == vanilla auto-reload on weapon switch
	static const uint8_t orig[6] = { 0x89, 0x88, 0xA8, 0x05, 0x00, 0x00 };
	static const uint8_t nop[6] = { 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
	SwapBytes(0x60B4FA, enable ? nop : orig, enable ? orig : nop, sizeof(orig), "SwitchReload");
}

static void ApplyPlaneRadarColorPatch(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	static const uintptr_t kOperands[4] = { 0x58A4FF, 0x58A506, 0x58A50D, 0x58A514 }; // a, b, g, r
	static bool s_bPatched = false, s_bUnsupported = false;
	if (s_bUnsupported)
		return;

	const bool isDefault = (r == 255 && g == 255 && b == 255 && a == 255);
	if (isDefault && !s_bPatched)
		return; // never touched: nothing to restore

	if (!s_bPatched) { // first write: every operand must still be the vanilla imm32 0xFF
		for (uintptr_t addr : kOperands) {
			if (*reinterpret_cast<uint32_t*>(addr) != 0xFFu) {
				ClientLog(LogLevel::Warning, std::format("ApplyPlaneRadarColorPatch: unexpected operand at 0x{:08X}, feature disabled", addr));
				s_bUnsupported = true;
				return;
			}
		}
	}
	plugin::patch::SetUInt(0x58A4FF, static_cast<uint32_t>(a));
	plugin::patch::SetUInt(0x58A506, static_cast<uint32_t>(b));
	plugin::patch::SetUInt(0x58A50D, static_cast<uint32_t>(g));
	plugin::patch::SetUInt(0x58A514, static_cast<uint32_t>(r));
	s_bPatched = !isDefault;
}

static void ApplySunColorPatch(bool enable)
{ // enable == NOP the six timecycle sun stores
	static const uint8_t nop4[4] = { 0x90, 0x90, 0x90, 0x90 };
	for (int i = 0; i < 6; ++i) {
		SwapBytes(g_sunMoveAddrs[i], enable ? g_origSunMoves[i] : nop4, enable ? nop4 : g_origSunMoves[i], 4, "SunColor");
	}
}

static void ApplyVehicleBlurPatch(bool enable, uint8_t intensity)
{
	static const uint8_t callBytes[5] = { 0xE8, 0x11, 0xE2, 0xFF, 0xFF };
	static const uint8_t nopBytes[5] = { 0x90, 0x90, 0x90, 0x90, 0x90 };
	static int32_t s_nBlurIntensityOrig = -1; // captured the first time we touch the intensity
	int32_t* pIntensity = reinterpret_cast<int32_t*>(0x8D5104);

	if (!SwapBytes(0x704E8A, enable ? nopBytes : callBytes, enable ? callBytes : nopBytes, sizeof(callBytes), "VehicleBlur"))
		return;

	if (enable) {
		if (s_nBlurIntensityOrig < 0)
			s_nBlurIntensityOrig = *pIntensity;
		*pIntensity = intensity > 0 ? static_cast<int32_t>(intensity) : 36;
	} else if (s_nBlurIntensityOrig >= 0) {
		*pIntensity = s_nBlurIntensityOrig; // was: unconditional write of 0
	}
}

// Detour for CSprite::RenderOneXLUSprite calls in CClouds::Render (0x713C4C and 0x713D02) to tint the Moon
static bool s_bMoonHooked = false;

static void __cdecl TintMoonArgs(uint32_t* pArgs)
{
	if (!bMoonColorSet)
		return;
	const uint32_t mR = (nMoonColor >> 24) & 0xFF;
	const uint32_t mG = (nMoonColor >> 16) & 0xFF;
	const uint32_t mB = (nMoonColor >> 8) & 0xFF;
	const uint32_t mA = nMoonColor & 0xFF;

	pArgs[5] = (pArgs[5] & ~0xFFu) | (((pArgs[5] & 0xFF) * mR) / 255);
	pArgs[6] = (pArgs[6] & ~0xFFu) | (((pArgs[6] & 0xFF) * mG) / 255);
	pArgs[7] = (pArgs[7] & ~0xFFu) | (((pArgs[7] & 0xFF) * mB) / 255);
	if (mA < 255) {
		const int32_t a = static_cast<int16_t>(pArgs[8] & 0xFFFF);
		pArgs[8] = (pArgs[8] & ~0xFFFFu) | static_cast<uint16_t>((a * static_cast<int32_t>(mA)) / 255);
	}
}

__declspec(naked) static void MoonSpriteRenderHook()
{
	__asm {
        pushad
        lea eax, [esp + 36] // 32 bytes of pushad + return address -> first argument
        push eax
        call TintMoonArgs
        add esp, 4
        popad
        jmp dword ptr [s_dwOrigMoonA]
	}
}

static void InstallMoonHook()
{
	if (s_bMoonHooked)
		return;
	const uintptr_t a = ResolveCallTarget(0x713C4C);
	const uintptr_t b = ResolveCallTarget(0x713D02);
	if (!a || a != b) {
		ClientLog(LogLevel::Warning, std::format("InstallMoonHook: unexpected call sites (0x{:08X} / 0x{:08X}), skipping", a, b));
		return;
	}
	HookCallSite(0x713C4C, reinterpret_cast<void*>(&MoonSpriteRenderHook), s_dwOrigMoonA, "Moon A");
	HookCallSite(0x713D02, reinterpret_cast<void*>(&MoonSpriteRenderHook), s_dwOrigMoonB, "Moon B");
	s_bMoonHooked = true;
}

static void RemoveMoonHook()
{
	if (!s_bMoonHooked)
		return;
	UnhookCallSite(0x713C4C, s_dwOrigMoonA);
	UnhookCallSite(0x713D02, s_dwOrigMoonB);
	s_bMoonHooked = false;
}

// Ped Animations check hook (0x609A1F)
static int __cdecl PedAnimsCheckForPed(CPed* ped)
{
	if (!bAnyPedAnims || !ped)
		return 0;
	uint16_t playerId = GetPedPlayerId(ped);
	if (playerId == 0xFFFF) {
		if (IsLocalPlayerPed(ped)) {
			auto it = g_PlayerPedAnims.find(CJ_LOCAL_PLAYER_ID);
			if (it != g_PlayerPedAnims.end())
				return it->second;
		}
		return 0;
	}
	auto it = g_PlayerPedAnims.find(playerId);
	if (it != g_PlayerPedAnims.end())
		return it->second;
	return 0;
}

static int s_nPedAnimsAnswer = 0;
__declspec(naked) static void PedAnimsCave()
{
	__asm {
        pushad
        push esi
        call PedAnimsCheckForPed
        add esp, 4
        mov s_nPedAnimsAnswer, eax
        popad
        cmp s_nPedAnimsAnswer, 1
        je to_model_group
        cmp s_nPedAnimsAnswer, 2
        je to_player_group
        cmp dword ptr [esi + 0x598], 1
        jne to_player_group
    to_model_group:
        push 0x609A28
        ret
    to_player_group:
        push 0x609A3B
        ret
	}
}

static bool s_bPedAnimsHooked = false;
static const uint8_t s_origPedAnims[7] = { 0x83, 0xBE, 0x98, 0x05, 0x00, 0x00, 0x01 };

static void InstallPedAnimsHook()
{
	if (s_bPedAnimsHooked)
		return;
	if (memcmp(reinterpret_cast<const void*>(0x609A1F), s_origPedAnims, sizeof(s_origPedAnims)) != 0) {
		ClientLog(LogLevel::Warning, "InstallPedAnimsHook: unexpected opcode at 0x609A1F, skipping");
		return;
	}
	uint8_t jmpCode[7];
	jmpCode[0] = 0xE9;
	int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&PedAnimsCave) - (0x609A1F + 5));
	memcpy(jmpCode + 1, &rel, 4);
	jmpCode[5] = 0x90;
	jmpCode[6] = 0x90;
	plugin::patch::SetRaw(0x609A1F, jmpCode, sizeof(jmpCode));
	s_bPedAnimsHooked = true;
}

static void RemovePedAnimsHook()
{
	if (!s_bPedAnimsHooked)
		return;
	plugin::patch::SetRaw(0x609A1F, const_cast<uint8_t*>(s_origPedAnims), sizeof(s_origPedAnims));
	s_bPedAnimsHooked = false;
}

// Extended HUD Colour thunks (Wanted: 0x58DDD4, Radio Tuned: 0x4E9F9C, Radio Tuning: 0x4E9FB2, Clock: 0x58EBD5)
static uint8_t s_aHudScratchWanted[MAX_WANTED_STARS][4], s_aHudScratchRadio[4], s_aHudScratchRadioTuning[4], s_aHudScratchClock[4];
static uint8_t* __cdecl ResolveHudColor(uint32_t colorValue, uint8_t* pRgba, uint8_t* pScratch)
{
	if (colorValue == 0 || !pRgba)
		return pRgba;
	if (!IsReadableMemory(pRgba, 4)) {
		static bool s_bWarned = false;
		if (!s_bWarned) {
			s_bWarned = true;
			ClientLog(LogLevel::Warning, std::format("ResolveHudColor: callee returned 0x{:08X}, not a CRGBA* (returns by value?) - override skipped", reinterpret_cast<uintptr_t>(pRgba)));
		}
		return pRgba;
	}

	uint8_t* pOut = pRgba;
	if (!IsOnCurrentStack(pRgba)) { // static table / heap: shared with other users, never write through it
		memcpy(pScratch, pRgba, 4);
		pOut = pScratch;
		static bool s_bLoggedShared = false;
		if (!s_bLoggedShared) {
			s_bLoggedShared = true;
			ClientLog(LogLevel::Info, std::format("ResolveHudColor: callee returned shared pointer 0x{:08X}, using scratch copy", reinterpret_cast<uintptr_t>(pRgba)));
		}
	}

	pOut[0] = static_cast<uint8_t>((colorValue >> 24) & 0xFF);
	pOut[1] = static_cast<uint8_t>((colorValue >> 16) & 0xFF);
	pOut[2] = static_cast<uint8_t>((colorValue >> 8) & 0xFF);
	uint8_t a = static_cast<uint8_t>(colorValue & 0xFF);
	if (a != 0)
		pOut[3] = a;
	return pOut;
}
static uint8_t* ApplyTransparentAlpha(uint8_t* pRgba, uint8_t* pScratch)
{
	if (!pRgba || !IsReadableMemory(pRgba, 4))
		return pRgba;
	uint8_t* pOut = pRgba;
	if (!IsOnCurrentStack(pRgba)) {
		memcpy(pScratch, pRgba, 4);
		pOut = pScratch;
	}
	pOut[3] = 0;
	return pOut;
}

static uint8_t* __cdecl ResolveWantedStarColor(uint8_t* pRgba)
{
	if (WantedStarFX::WantedLvlManager::Instance().IsPrintHookInstalled()) {
		return pRgba;
	}

	std::lock_guard<std::mutex> lock(s_wantedStateMutex);
	const uint32_t starIdx = s_nWantedColorDrawIndex++;
	if (starIdx >= MAX_WANTED_STARS) {
		return pRgba;
	}

	uint8_t* pScratch = s_aHudScratchWanted[starIdx];
	const bool isActiveStar = (starIdx < s_nActiveWantedLevelForDraw);
	const WantedStarFlashState& flash = s_wantedStarFlash[starIdx];

	if (!isActiveStar) {
		if (flash.active && flash.includeInactive && flash.offPhase) {
			if (flash.flashColor == 0)
				return ApplyTransparentAlpha(pRgba, pScratch);
			return ResolveHudColor(flash.flashColor, pRgba, pScratch);
		}
		if (g_HUDColours.wantedInactiveColor == 0 && s_bDrawingForcedInactiveSlots) {
			return ApplyTransparentAlpha(pRgba, pScratch);
		}
		return ResolveHudColor(g_HUDColours.wantedInactiveColor, pRgba, pScratch);
	}

	if (flash.active && flash.offPhase) {
		if (flash.flashColor == 0)
			return ApplyTransparentAlpha(pRgba, pScratch);
		return ResolveHudColor(flash.flashColor, pRgba, pScratch);
	}

	return ResolveHudColor(g_HUDColours.wantedStarColors[starIdx], pRgba, pScratch);
}

static uint8_t* __cdecl ApplyRadioHudColor(uint8_t* pRgba)
{
	return ResolveHudColor(g_HUDColours.radioColor, pRgba, s_aHudScratchRadio);
}

static uint8_t* __cdecl ApplyRadioTuningHudColor(uint8_t* pRgba)
{
	return ResolveHudColor(g_HUDColours.radioTuningColor, pRgba, s_aHudScratchRadioTuning);
}

static uint8_t* __cdecl ApplyClockHudColor(uint8_t* pRgba)
{
	return ResolveHudColor(g_HUDColours.clockColor, pRgba, s_aHudScratchClock);
}

static uint32_t s_dwRetWanted = 0;
__declspec(naked) static void ThunkWantedColour()
{
	__asm {
        pop s_dwRetWanted
        mov s_pRgbaWanted, edx
        call dword ptr [s_dwOrigWanted]
        push ecx
        push edx
        push s_pRgbaWanted
        call ResolveWantedStarColor
        add esp, 4
        pop edx
        pop ecx
        push s_dwRetWanted
        ret
	}
}

static uint32_t s_dwRetRadio = 0;
__declspec(naked) static void ThunkRadioColour()
{
    __asm {
        pop dword ptr [s_dwRetRadio]
        call dword ptr [s_dwOrigRadio]
        push ecx
        push edx
        push eax
        call ApplyRadioHudColor
        add esp, 4
        pop edx
        pop ecx
        push dword ptr [s_dwRetRadio]
        ret
    }
}

static uint32_t s_dwRetRadioTuning = 0;
__declspec(naked) static void ThunkRadioTuningColour()
{
	__asm {
        pop dword ptr [s_dwRetRadioTuning]
        call dword ptr [s_dwOrigRadioTuning]
        push ecx
        push edx
        push eax
        call ApplyRadioTuningHudColor
        add esp, 4
        pop edx
        pop ecx
        push dword ptr [s_dwRetRadioTuning]
        ret
	}
}

static uint32_t s_dwRetClock = 0;
__declspec(naked) static void ThunkClockColour()
{
	__asm {
        pop dword ptr [s_dwRetClock]
        call dword ptr [s_dwOrigClock]
        push ecx
        push edx
        push eax
        call ApplyClockHudColor
        add esp, 4
        pop edx
        pop ecx
        push dword ptr [s_dwRetClock]
        ret
	}
}

// Intercepts CFont::PrintString at 0x58F607 (CHud::DrawPlayerInfo money draw) to tint only the '$' symbol
static void __cdecl Hooked_PrintMoneyString(float x, float y, const char* text)
{
	using PrintString_t = void(__cdecl*)(float, float, const char*);
	auto origPrint = s_dwOrigMoneyPrint
		? reinterpret_cast<PrintString_t>(s_dwOrigMoneyPrint)
		: &CFont::PrintString;

	if (!text || g_HUDColours.moneySymbolColor == 0) {
		origPrint(x, y, text);
		return;
	}

	const char* dollarPos = std::strchr(text, '$');
	if (!dollarPos) {
		origPrint(x, y, text);
		return;
	}

	const CRGBA digitsColor = *CFont::m_Color;
	const uint32_t col = g_HUDColours.moneySymbolColor;
	const uint8_t symAlpha = static_cast<uint8_t>(col & 0xFF);
	const uint8_t effectiveAlpha = static_cast<uint8_t>(
		(static_cast<uint16_t>(symAlpha) * static_cast<uint16_t>(digitsColor.a)) / 255U);

	const char* digitsPart = dollarPos + 1;
	float xCursor = x;

	// Money text uses ALIGN_RIGHT; draw digits at x first, then '$' to their left.
	if (digitsPart[0] != '\0') {
		*CFont::m_Color = digitsColor;
		origPrint(xCursor, y, digitsPart);
		xCursor -= CFont::GetStringWidth(digitsPart, false, false);
	}

	if (effectiveAlpha > 0) {
		*CFont::m_Color = CRGBA(
			static_cast<uint8_t>((col >> 24) & 0xFF),
			static_cast<uint8_t>((col >> 16) & 0xFF),
			static_cast<uint8_t>((col >> 8) & 0xFF),
			effectiveAlpha);
		char symStr[2] = { '$', '\0' };
		origPrint(xCursor, y, symStr);
	}

	// Preserve '-' sign on negative balances (e.g. "-$0000100") in digits color.
	if (dollarPos > text) {
		const size_t prefixLen = static_cast<size_t>(dollarPos - text);
		if (prefixLen < 32) {
			char prefixBuf[32];
			std::memcpy(prefixBuf, text, prefixLen);
			prefixBuf[prefixLen] = '\0';

			*CFont::m_Color = digitsColor;
			origPrint(x - CFont::GetStringWidth(dollarPos, false, false), y, prefixBuf);
		}
	}

	*CFont::m_Color = digitsColor;
}

static void ApplyAircraftHeightLimitOperandPointers()
{
	if (!bAircraftHeightLimitOperandsCaptured) {
		return;
	}

	auto limitAddress = static_cast<uint32_t>(
		reinterpret_cast<uintptr_t>(&g_fAircraftHeightLimitForGame));
	for (const uintptr_t operandAddress : AIRCRAFT_HEIGHT_LIMIT_OPERANDS) {
		plugin::patch::SetRaw(operandAddress, &limitAddress, sizeof(limitAddress));
	}
}

static void ApplySunEnabled(bool enable)
{
	if (!bSunRenderOriginalOpcodesCaptured) {
		return;
	}

	const std::array<uintptr_t, 2> functionAddresses { { SUN_RENDER_FUNCTION,
		SUN_REFLECTION_FUNCTION } };
	for (size_t i = 0; i < functionAddresses.size(); ++i) {
		plugin::patch::SetUChar(
			functionAddresses[i],
			enable ? g_SunRenderOriginalOpcodes[i] : 0xC3);
	}
}

// 4. Hook for Volumetric / Fluffy Clouds (CClouds::VolumetricCloudsRender at 0x716380)
static void Hooked_VolumetricCloudsRender()
{
	if (!bFluffyCloudsEnabled) {
		return; // Suppress fluffy volumetric clouds
	}
	if (g_origVolumetricCloudsRender) {
		g_origVolumetricCloudsRender();
	}
}

static bool CaptureWorldWaterDefaults()
{
	if (bWorldWaterDefaultsCaptured) {
		return true;
	}

	if (CWaterLevel::m_nNumOfWaterVertices < static_cast<int>(WATER_WORLD_VERTEX_COUNT) || CWaterLevel::m_nNumOfWaterVertices > static_cast<int>(CWaterLevel::m_aVertices.size())) {
		return false;
	}

	for (size_t i = 0; i < WATER_WORLD_VERTEX_COUNT; ++i) {
		g_WorldWaterDefaultLevels[i] = CWaterLevel::m_aVertices[i].rp.z;
	}
	bWorldWaterDefaultsCaptured = true;
	return true;
}

static void SetOutsideWorldWaterLevel(float level)
{
	plugin::patch::SetFloat(0x6EFECC, level);
	plugin::patch::SetFloat(0x6EFF0C, level);
	plugin::patch::SetFloat(0x6EFF4A, level);
	plugin::patch::SetFloat(0x6EFFA6, level);
	plugin::patch::SetFloat(0x6E873F, level);
	plugin::patch::SetFloat(0x6EA238, level);
}

static void __declspec(naked) HookPlantsBeforeWater()
{
	__asm {
        push 1
        movzx eax, bl
        push eax
        mov eax, 0x5DBAE0
        call eax
        add esp, 8
        ret
	}
}

static void __declspec(naked) HookPlantsAfterWater()
{
	__asm {
        push 0
        movzx eax, bl
        push eax
        mov eax, 0x5DBAE0
        call eax
        add esp, 8

        pop ebx
        add esp, 8
        mov eax, 0x7113B0
        jmp eax
	}
}

static void __declspec(naked) HookPlantRenderContinuation()
{
	__asm {
        mov ax, word ptr [esi - 10h]
        mov edx, edi
        mov eax, 0x5DBC52
        jmp eax
	}
}

static void WriteRelativeBranch(uintptr_t address, uint8_t opcode, const void* destination)
{
	std::array<uint8_t, 5> branchBytes { opcode, 0, 0, 0, 0 };
	const auto displacement = static_cast<int32_t>(
		reinterpret_cast<intptr_t>(destination) - static_cast<intptr_t>(address + branchBytes.size()));
	std::memcpy(branchBytes.data() + 1, &displacement, sizeof(displacement));
	plugin::patch::SetRaw(address, branchBytes.data(), branchBytes.size());
}

static void SetWaterRenderOrderEnabled(bool enable)
{
	if (enable == bWaterRenderOrderEnabled) {
		return;
	}

	if (enable) {
		if (!bWaterRenderOrderBytesCaptured) {
			for (auto& patch : g_WaterRenderOrderPatches) {
				std::memcpy(patch.originalBytes.data(), reinterpret_cast<const void*>(patch.address), patch.size);
			}
			bWaterRenderOrderBytesCaptured = true;
		}

		plugin::patch::SetUChar(0x53DFF5, 0xEB);
		uint8_t skipWaterBytes[] = { 0x90, 0x90 };
		plugin::patch::SetRaw(0x53E133, skipWaterBytes, sizeof(skipWaterBytes));
		plugin::patch::SetUChar(0x53E132, 0x90);
		uint8_t stackBytes[] = { 0x90, 0x90, 0x90 };
		plugin::patch::SetRaw(0x53E156, stackBytes, sizeof(stackBytes));
		uint8_t underwaterThresholdBytes[] = { 0x8C, 0x8B, 0x85, 0x00 };
		plugin::patch::SetRaw(0x53DF4B, underwaterThresholdBytes, sizeof(underwaterThresholdBytes));

		WriteRelativeBranch(0x53E159, 0xE9, reinterpret_cast<const void*>(&HookPlantsAfterWater));
		WriteRelativeBranch(0x5DBC4C, 0xE9, reinterpret_cast<const void*>(&HookPlantRenderContinuation));
		WriteRelativeBranch(0x53E103, 0xE8, reinterpret_cast<const void*>(&HookPlantsBeforeWater));
		bWaterRenderOrderEnabled = true;
		return;
	}

	for (auto patch = g_WaterRenderOrderPatches.rbegin(); patch != g_WaterRenderOrderPatches.rend(); ++patch) {
		plugin::patch::SetRaw(patch->address, patch->originalBytes.data(), patch->size);
	}
	bWaterRenderOrderEnabled = false;
	bWaterRenderOrderBytesCaptured = false;
}

static void ApplyWorldWaterLevelOverride(bool restoreUnselectedVertices)
{
	if (!bWaterLevelOverrideEnabled || !bWorldWaterDefaultsCaptured) {
		return;
	}

	for (size_t i = 0; i < WATER_WORLD_VERTEX_COUNT; ++i) {
		const float defaultLevel = g_WorldWaterDefaultLevels[i];
		const bool isWorldNonSeaLevel = defaultLevel != 0.0f;
		const bool shouldOverride = (isWorldNonSeaLevel && bIncludeWorldNonSeaWater) || (!isWorldNonSeaLevel && bIncludeWorldSeaWater);
		if (shouldOverride) {
			CWaterLevel::m_aVertices[i].rp.z = g_fWaterLevel;
		} else if (restoreUnselectedVertices) {
			CWaterLevel::m_aVertices[i].rp.z = defaultLevel;
		}
	}
}

static void ApplyWaterLevelOverride()
{
	if (!bWaterLevelOverrideEnabled) {
		if (bWorldWaterDefaultsCaptured) {
			for (size_t i = 0; i < WATER_WORLD_VERTEX_COUNT; ++i) {
				CWaterLevel::m_aVertices[i].rp.z = g_WorldWaterDefaultLevels[i];
			}
		}
		SetOutsideWorldWaterLevel(0.0f);
		SetWaterRenderOrderEnabled(false);
		return;
	}

	ApplyWorldWaterLevelOverride(true);
	if (bIncludeOutsideWorldWater) {
		SetOutsideWorldWaterLevel(g_fWaterLevel);
	} else {
		SetOutsideWorldWaterLevel(0.0f);
	}
	SetWaterRenderOrderEnabled(true);
}

static void RestoreWaterWaveHeight()
{
	plugin::patch::SetUChar(0x72C665, 0xD9);
	plugin::patch::SetUChar(0x72C666, 0x1D);
	plugin::patch::SetUChar(0x72C667, 0xE8);
	plugin::patch::SetUChar(0x72C668, 0x12);
	plugin::patch::SetUChar(0x72C669, 0xC8);
	plugin::patch::SetUChar(0x72C66A, 0x00);

	plugin::patch::SetUChar(0x72C659, 0xC7);
	plugin::patch::SetUChar(0x72C65A, 0x05);
	plugin::patch::SetUChar(0x72C65B, 0xE8);
	plugin::patch::SetUChar(0x72C65C, 0x12);
	plugin::patch::SetUChar(0x72C65D, 0xC8);
	plugin::patch::SetUChar(0x72C65E, 0x00);
	plugin::patch::SetUChar(0x72C65F, 0x00);
	plugin::patch::SetUChar(0x72C660, 0x00);
	plugin::patch::SetUChar(0x72C661, 0x80);
	plugin::patch::SetUChar(0x72C662, 0x3F);
	plugin::patch::SetFloat(0xC812E8, 0.6f);
	g_fWaterWaveHeight = 0.6f;
}

static void ApplyWaterWaveHeight(float height)
{
	plugin::patch::SetUChar(0x72C665, 0xDD);
	plugin::patch::SetUChar(0x72C666, 0xD8);
	plugin::patch::SetUChar(0x72C667, 0x90);
	plugin::patch::SetUChar(0x72C668, 0x90);
	plugin::patch::SetUChar(0x72C669, 0x90);
	plugin::patch::SetUChar(0x72C66A, 0x90);
	for (uintptr_t address = 0x72C659; address <= 0x72C662; ++address) {
		plugin::patch::SetUChar(address, 0x90);
	}
	plugin::patch::SetFloat(0xC812E8, height);
	g_fWaterWaveHeight = height;
}

static void __cdecl Hooked_WaterLevelInitialise()
{
	if (g_origWaterLevelInitialise) {
		g_origWaterLevelInitialise();
	}

	bWorldWaterDefaultsCaptured = false;
	if (!CaptureWorldWaterDefaults()) {
		ClientLog(LogLevel::Warning, "Water initialization completed, but world-water defaults could not be captured");
	}
	ApplyWaterLevelOverride();

	if (bRestoreNativeWaterWaves) {
		RestoreWaterWaveHeight();
	} else {
		ApplyWaterWaveHeight(g_fRequestedWaterWaveHeight * WATER_WAVE_PERCENT_SCALE);
	}
}

static void __cdecl Hooked_PreRenderWater()
{
	if (!bWorldWaterDefaultsCaptured && (bIncludeWorldNonSeaWater || bIncludeWorldSeaWater)) {
		CaptureWorldWaterDefaults();
	}
	ApplyWorldWaterLevelOverride(false);

	if (g_origPreRenderWater) {
		g_origPreRenderWater();
	}
}

// 5. Hook for Ammo Display (CHud::DrawAmmo at 0x5893B0)
static void Hooked_DrawAmmo(CPed* ped, int x, int y, float alpha)
{
	if (!(nHUDComponents & HUD_COMPONENT_AMMO)) {
		return; // Suppress ammo rendering
	}

	CHudColour oldColor = HudColour.m_aColours[HUD_COLOUR_BLUELIGHT];
	if (g_HUDColours.ammoColor != 0) {
		uint32_t col = g_HUDColours.ammoColor;
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].red = static_cast<uint8_t>((col >> 24) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].green = static_cast<uint8_t>((col >> 16) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].blue = static_cast<uint8_t>((col >> 8) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].alpha = static_cast<uint8_t>(col & 0xFF);
	}

	if (g_origDrawAmmo) {
		g_origDrawAmmo(ped, x, y, alpha);
	}

	if (g_HUDColours.ammoColor != 0) {
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT] = oldColor;
	}
}

// 6. Hook for Weapon Icon (CHud::DrawWeaponIcon at 0x58D7D0)
static void Hooked_DrawWeaponIcon(CPed* ped, int x, int y, float alpha)
{
	if (!(nHUDComponents & HUD_COMPONENT_WEAPONICON)) {
		return; // Suppress weapon icon rendering
	}

	if (g_origDrawWeaponIcon) {
		g_origDrawWeaponIcon(ped, x, y, alpha);
	}
}

// 7. Hook for Health Bar (CHud::RenderHealthBar at 0x589270)
static void Hooked_RenderHealthBar(int playerId, int x, int y)
{
	if (!(nHUDComponents & HUD_COMPONENT_HEALTH)) {
		return; // Suppress health bar rendering
	}

	CHudColour oldColor = HudColour.m_aColours[HUD_COLOUR_RED];
	if (g_HUDColours.healthColor != 0) {
		uint32_t col = g_HUDColours.healthColor;
		HudColour.m_aColours[HUD_COLOUR_RED].red = static_cast<uint8_t>((col >> 24) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_RED].green = static_cast<uint8_t>((col >> 16) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_RED].blue = static_cast<uint8_t>((col >> 8) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_RED].alpha = static_cast<uint8_t>(col & 0xFF);
	}

	if (g_origRenderHealthBar) {
		g_origRenderHealthBar(playerId, x, y);
	}

	if (g_HUDColours.healthColor != 0) {
		HudColour.m_aColours[HUD_COLOUR_RED] = oldColor;
	}
}

// 8. Hook for Breath Bar (CHud::RenderBreathBar at 0x589190)
static void Hooked_RenderBreathBar(int playerId, int x, int y)
{
	if (!(nHUDComponents & HUD_COMPONENT_OXYGEN)) {
		return; // Suppress oxygen/breath bar rendering
	}

	CHudColour oldColor = HudColour.m_aColours[HUD_COLOUR_BLUELIGHT];
	if (g_HUDColours.oxygenColor != 0) {
		uint32_t col = g_HUDColours.oxygenColor;
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].red = static_cast<uint8_t>((col >> 24) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].green = static_cast<uint8_t>((col >> 16) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].blue = static_cast<uint8_t>((col >> 8) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT].alpha = static_cast<uint8_t>(col & 0xFF);
	}

	if (g_origRenderBreathBar) {
		g_origRenderBreathBar(playerId, x, y);
	}

	if (g_HUDColours.oxygenColor != 0) {
		HudColour.m_aColours[HUD_COLOUR_BLUELIGHT] = oldColor;
	}
}

// 9. Hook for Armor Bar (CHud::RenderArmorBar at 0x5890A0)
static void Hooked_RenderArmorBar(int playerId, int x, int y)
{
	if (!(nHUDComponents & HUD_COMPONENT_ARMOUR)) {
		return; // Suppress armor bar rendering
	}

	CHudColour oldColor = HudColour.m_aColours[HUD_COLOUR_GREY];
	if (g_HUDColours.armourColor != 0) {
		uint32_t col = g_HUDColours.armourColor;
		HudColour.m_aColours[HUD_COLOUR_GREY].red = static_cast<uint8_t>((col >> 24) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_GREY].green = static_cast<uint8_t>((col >> 16) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_GREY].blue = static_cast<uint8_t>((col >> 8) & 0xFF);
		HudColour.m_aColours[HUD_COLOUR_GREY].alpha = static_cast<uint8_t>(col & 0xFF);
	}

	if (g_origRenderArmorBar) {
		g_origRenderArmorBar(playerId, x, y);
	}

	if (g_HUDColours.armourColor != 0) {
		HudColour.m_aColours[HUD_COLOUR_GREY] = oldColor;
	}
}

// 10. Hook for Radar (CHud::DrawRadar at 0x58A330)
static void Hooked_DrawRadar()
{
	if (!(nHUDComponents & HUD_COMPONENT_RADAR)) {
		return; // Suppress radar rendering
	}

	if (g_origDrawRadar) {
		g_origDrawRadar();
	}
}

// 11. Hook for Crosshair (CHud::DrawCrossHairs at 0x58E020)
static void Hooked_DrawCrossHairs()
{
	if (!(nHUDComponents & HUD_COMPONENT_CROSSHAIR)) {
		return; // Suppress crosshair rendering
	}

	if (g_origDrawCrossHairs) {
		g_origDrawCrossHairs();
	}
}

// 12. Hook for Wanted Stars (CHud::DrawWanted at 0x58D9A0)
static void __cdecl Hooked_DrawWanted()
{
	if (!(nHUDComponents & HUD_COMPONENT_WANTED) || !g_origDrawWanted) {
		return;
	}

	CWanted* wanted = FindPlayerWanted(-1);
	if (!wanted) {
		g_origDrawWanted();
		return;
	}

	const uint32_t realWantedLevel = wanted->m_nWantedLevel;
	const uint32_t realBeforeParole = wanted->m_nWantedLevelBeforeParole;
	const uint32_t realLastChanged = wanted->m_nLastTimeWantedLevelChanged;
	const uint64_t nowTick = GetTickCount64();

	bool anyFlashActive = false;
	bool anyIncludeInactiveFlash = false;
	bool hasLegacyInactiveColor = false;

	{
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		s_nWantedColorDrawIndex = 0;
		s_nActiveWantedLevelForDraw = realWantedLevel;
		hasLegacyInactiveColor = (g_HUDColours.wantedInactiveColor != 0);

		for (uint32_t i = 0; i < MAX_WANTED_STARS; ++i) {
			WantedStarFlashState& state = s_wantedStarFlash[i];
			if (!state.active)
				continue;

			const bool isActiveSlot = (i < realWantedLevel);
			if (isActiveSlot) {
				state.wasActiveForWanted = true;
			} else if (!state.includeInactive && state.wasActiveForWanted) {
				state = WantedStarFlashState {};
				continue;
			}

			if (state.intervalMs == 0) {
				state = WantedStarFlashState {};
				continue;
			}

			const uint64_t elapsed = (nowTick >= state.startTick) ? (nowTick - state.startTick) : 0ULL;
			if (!state.infinite) {
				const uint64_t totalDuration = static_cast<uint64_t>(state.cycles) * 2ULL * static_cast<uint64_t>(state.intervalMs);
				if (elapsed >= totalDuration) {
					state = WantedStarFlashState {};
					continue;
				}
			}

			const uint64_t phase = elapsed / static_cast<uint64_t>(state.intervalMs);
			const bool evenPhase = ((phase % 2ULL) == 0ULL);
			state.offPhase = state.startOffPhase ? evenPhase : !evenPhase;

			anyFlashActive = true;
			if (state.includeInactive) {
				anyIncludeInactiveFlash = true;
			}
		}
	}

	bool fxForceAllSlots = false;
	bool fxSuppressBlink = false;
	const uint8_t maxStars = WantedStarFX::WantedLvlManager::Instance().BeginDrawWanted(
		realWantedLevel, fxForceAllSlots, fxSuppressBlink);

	const bool drawAllSlots = (realWantedLevel > 0 && hasLegacyInactiveColor) || anyIncludeInactiveFlash || fxForceAllSlots;

	{
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		s_bDrawingForcedInactiveSlots = drawAllSlots;
	}

	if (drawAllSlots) {
		wanted->m_nWantedLevel = maxStars;
		wanted->m_nWantedLevelBeforeParole = maxStars;
	}

	if (anyFlashActive || drawAllSlots || fxSuppressBlink) {
		wanted->m_nLastTimeWantedLevelChanged = 0;
	}

	g_origDrawWanted();

	WantedStarFX::WantedLvlManager::Instance().EndDrawWanted();
	{
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		s_bDrawingForcedInactiveSlots = false;
	}

	wanted->m_nWantedLevel = realWantedLevel;
	wanted->m_nWantedLevelBeforeParole = realBeforeParole;
	wanted->m_nLastTimeWantedLevelChanged = realLastChanged;
}

// 13. Hook for Radio Station Name / Tuning Text (CAERadioTrackManager::DisplayRadioStationName at 0x4E9E50)
static void __fastcall Hooked_DisplayRadioName(CAERadioTrackManager* self, void* /*edx*/)
{
	if (!self) {
		return;
	}

	const bool isTuning = (self->m_nRetunesPending != 0 || self->m_nPreviousRetunesPending != 0);
	const uint32_t requiredFlag = isTuning ? HUD_COMPONENT_RADIO_TUNING : HUD_COMPONENT_RADIO;
	if (!(nHUDComponents & requiredFlag)) {
		// Consume pending station display notification so it does not appear later if re-enabled
		if (self->m_bDisplayNewStationName && self->IsVehicleRadioActive()) {
			self->m_nStationNameDisplayEndTimeMs = *reinterpret_cast<uint32_t*>(0xB7CB84) + 2500;
			self->m_bDisplayNewStationName = 0;
		}
		return;
	}

	if (g_origDisplayRadioName) {
		g_origDisplayRadioName(self);
	}
}

bool Initialize(HMODULE pluginModule)
{
	if (bInitialized)
		return true;

	const MH_STATUS minHookStatus = MH_Initialize();
	if (minHookStatus != MH_OK && minHookStatus != MH_ERROR_ALREADY_INITIALIZED) {
		ClientLog(LogLevel::Error, std::format("Failed to initialize MinHook for game extensions (status={})", static_cast<int>(minHookStatus)));
		return false;
	}

	const auto waterInitialiseAddress = reinterpret_cast<void*>(0x6EAE80);
	const MH_STATUS waterHookStatus = MH_CreateHook(
		waterInitialiseAddress,
		reinterpret_cast<void*>(&Hooked_WaterLevelInitialise),
		reinterpret_cast<void**>(&g_origWaterLevelInitialise));
	if (waterHookStatus != MH_OK) {
		ClientLog(LogLevel::Error, std::format("Failed to hook CWaterLevel::WaterLevelInitialise (status={})", static_cast<int>(waterHookStatus)));
		return false;
	}

	const MH_STATUS waterEnableStatus = MH_EnableHook(waterInitialiseAddress);
	if (waterEnableStatus != MH_OK) {
		ClientLog(LogLevel::Error, std::format("Failed to enable CWaterLevel::WaterLevelInitialise hook (status={})", static_cast<int>(waterEnableStatus)));
		MH_RemoveHook(waterInitialiseAddress);
		g_origWaterLevelInitialise = nullptr;
		return false;
	}

	const auto preRenderWaterAddress = reinterpret_cast<void*>(0x6EB710);
	const MH_STATUS preRenderWaterHookStatus = MH_CreateHook(
		preRenderWaterAddress,
		reinterpret_cast<void*>(&Hooked_PreRenderWater),
		reinterpret_cast<void**>(&g_origPreRenderWater));
	if (preRenderWaterHookStatus != MH_OK) {
		ClientLog(LogLevel::Error, std::format("Failed to hook CWaterLevel::PreRenderWater (status={})", static_cast<int>(preRenderWaterHookStatus)));
		MH_DisableHook(waterInitialiseAddress);
		MH_RemoveHook(waterInitialiseAddress);
		g_origWaterLevelInitialise = nullptr;
		return false;
	}

	const MH_STATUS preRenderWaterEnableStatus = MH_EnableHook(preRenderWaterAddress);
	if (preRenderWaterEnableStatus != MH_OK) {
		ClientLog(LogLevel::Error, std::format("Failed to enable CWaterLevel::PreRenderWater hook (status={})", static_cast<int>(preRenderWaterEnableStatus)));
		MH_DisableHook(waterInitialiseAddress);
		MH_RemoveHook(waterInitialiseAddress);
		MH_RemoveHook(preRenderWaterAddress);
		g_origWaterLevelInitialise = nullptr;
		g_origPreRenderWater = nullptr;
		return false;
	}

	CaptureWorldWaterDefaults();

	if (!bAircraftHeightLimitOperandsCaptured) {
		for (size_t i = 0; i < AIRCRAFT_HEIGHT_LIMIT_OPERANDS.size(); ++i) {
			std::memcpy(
				&g_AircraftHeightLimitOriginalOperands[i],
				reinterpret_cast<const void*>(AIRCRAFT_HEIGHT_LIMIT_OPERANDS[i]),
				sizeof(g_AircraftHeightLimitOriginalOperands[i]));
		}
		bAircraftHeightLimitOperandsCaptured = true;
	}
	if (!bSunRenderOriginalOpcodesCaptured) {
		g_SunRenderOriginalOpcodes[0] = *reinterpret_cast<const uint8_t*>(SUN_RENDER_FUNCTION);
		g_SunRenderOriginalOpcodes[1] = *reinterpret_cast<const uint8_t*>(SUN_REFLECTION_FUNCTION);
		bSunRenderOriginalOpcodesCaptured = true;
	}
	ApplyAircraftHeightLimitOperandPointers();
	ApplySunEnabled(bSunEnabled);

	// Hook CClouds::VolumetricCloudsRender (0x716380)
	MH_CreateHook(
		reinterpret_cast<void*>(0x716380),
		reinterpret_cast<void*>(&Hooked_VolumetricCloudsRender),
		reinterpret_cast<void**>(&g_origVolumetricCloudsRender));
	MH_EnableHook(reinterpret_cast<void*>(0x716380));

	// Hook CHud::DrawAmmo (0x5893B0)
	MH_CreateHook(
		reinterpret_cast<void*>(0x5893B0),
		reinterpret_cast<void*>(&Hooked_DrawAmmo),
		reinterpret_cast<void**>(&g_origDrawAmmo));
	MH_EnableHook(reinterpret_cast<void*>(0x5893B0));

	// Hook CHud::DrawWeaponIcon (0x58D7D0)
	MH_CreateHook(
		reinterpret_cast<void*>(0x58D7D0),
		reinterpret_cast<void*>(&Hooked_DrawWeaponIcon),
		reinterpret_cast<void**>(&g_origDrawWeaponIcon));
	MH_EnableHook(reinterpret_cast<void*>(0x58D7D0));

	// Hook CHud::RenderHealthBar (0x589270)
	MH_CreateHook(
		reinterpret_cast<void*>(0x589270),
		reinterpret_cast<void*>(&Hooked_RenderHealthBar),
		reinterpret_cast<void**>(&g_origRenderHealthBar));
	MH_EnableHook(reinterpret_cast<void*>(0x589270));

	// Hook CHud::RenderBreathBar (0x589190)
	MH_CreateHook(
		reinterpret_cast<void*>(0x589190),
		reinterpret_cast<void*>(&Hooked_RenderBreathBar),
		reinterpret_cast<void**>(&g_origRenderBreathBar));
	MH_EnableHook(reinterpret_cast<void*>(0x589190));

	// Hook CHud::RenderArmorBar (0x5890A0)
	MH_CreateHook(
		reinterpret_cast<void*>(0x5890A0),
		reinterpret_cast<void*>(&Hooked_RenderArmorBar),
		reinterpret_cast<void**>(&g_origRenderArmorBar));
	MH_EnableHook(reinterpret_cast<void*>(0x5890A0));

	// Hook CHud::DrawRadar (0x58A330)
	MH_CreateHook(
		reinterpret_cast<void*>(0x58A330),
		reinterpret_cast<void*>(&Hooked_DrawRadar),
		reinterpret_cast<void**>(&g_origDrawRadar));
	MH_EnableHook(reinterpret_cast<void*>(0x58A330));

	// Hook CHud::DrawCrossHairs (0x58E020)
	MH_CreateHook(
		reinterpret_cast<void*>(0x58E020),
		reinterpret_cast<void*>(&Hooked_DrawCrossHairs),
		reinterpret_cast<void**>(&g_origDrawCrossHairs));
	MH_EnableHook(reinterpret_cast<void*>(0x58E020));

	// Hook CHud::DrawWanted (0x58D9A0)
	MH_CreateHook(
		reinterpret_cast<void*>(0x58D9A0),
		reinterpret_cast<void*>(&Hooked_DrawWanted),
		reinterpret_cast<void**>(&g_origDrawWanted));
	MH_EnableHook(reinterpret_cast<void*>(0x58D9A0));

	// Hook CAERadioTrackManager::DisplayRadioStationName (0x4E9E50)
	MH_CreateHook(
		reinterpret_cast<void*>(0x4E9E50),
		reinterpret_cast<void*>(&Hooked_DisplayRadioName),
		reinterpret_cast<void**>(&g_origDisplayRadioName));
	MH_EnableHook(reinterpret_cast<void*>(0x4E9E50));

	// Write initial jetpack height limit to the GTA:SA global float (0x8703D8).
	// MTA-SA reference: VAR_fJetpackMaxHeight = 0x8703D8, MemPut<float>(0x8703D8, fHeight).
	// The game's CTaskSimpleJetPack::ProcessThrust reads this value directly.
	plugin::patch::SetFloat(0x8703D8, g_fJetpackHeightLimit);
	if (g_fJetpackHeightLimit > 0.0f && !s_bJetpackThrustPatched) {
		plugin::patch::SetRaw(0x67F26A, const_cast<uint8_t*>(s_patchThrustZeroOpcode), 3);
		s_bJetpackThrustPatched = true;
	}

	// Apply initial jetpack clump placement and rotation
	JETPACK_POS_OFFSET = g_vecJetpackOffset;
	JETPACK_ROT_AXIS = g_vecJetpackRotAxis;
	plugin::patch::SetFloat(0x67EB01, g_fJetpackRotAngle);

	// Install Ped Animations hook
	InstallPedAnimsHook();

	InstallTrafficLightHooks();

	EnsureJetpackLoaded();

	WantedStarFX::WantedLvlManager::Instance().SetLegacyStarProvider(&QueryLegacyWantedStarState);
	WantedStarFX::WantedLvlManager::Instance().Install(pluginModule);

	bInitialized = true;
	return true;
}

static bool LoadJetpackDirectly()
{
	constexpr int MODEL_JETPACK = 370;
	if (CStreaming::HasModelLoaded(MODEL_JETPACK)) {
		return true;
	}

	char gameDir[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, gameDir, MAX_PATH);
	char* lastSlash = strrchr(gameDir, '\\');
	if (lastSlash)
		*(lastSlash + 1) = '\0';

	std::string imgPath = std::string(gameDir) + "models\\gta3.img";
	FILE* fp = fopen(imgPath.c_str(), "rb");
	if (!fp) {
		ClientLog(LogLevel::Warning, std::format("LoadJetpackDirectly: failed to open {}", imgPath));
		return false;
	}

	char ver[4];
	uint32_t numEntries = 0;
	if (fread(ver, 1, 4, fp) != 4 || fread(&numEntries, 4, 1, fp) != 1) {
		fclose(fp);
		return false;
	}

	uint32_t dffOffset = 0, dffSectors = 0;
	uint32_t txdOffset = 0, txdSectors = 0;

	for (uint32_t i = 0; i < numEntries; ++i) {
		uint32_t offset = 0, size = 0;
		char name[24] = { 0 };
		if (fread(&offset, 4, 1, fp) != 1 || fread(&size, 4, 1, fp) != 1 || fread(name, 1, 24, fp) != 24) {
			break;
		}
		if (_stricmp(name, "jetpack.dff") == 0) {
			dffOffset = offset;
			dffSectors = size;
		} else if (_stricmp(name, "jetpack.txd") == 0) {
			txdOffset = offset;
			txdSectors = size;
		}
	}

	if (dffOffset == 0 || txdOffset == 0) {
		fclose(fp);
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: jetpack.dff or jetpack.txd not found in gta3.img directory");
		return false;
	}

	// 1. Read DFF clump from dffOffset * 2048
	fseek(fp, static_cast<long>(dffOffset * 2048), SEEK_SET);
	uint32_t dffHeader[3] = { 0 };
	if (fread(dffHeader, 4, 3, fp) != 3 || dffHeader[0] != 0x10) { // 0x10 = rwID_CLUMP
		fclose(fp);
		ClientLog(LogLevel::Warning, std::format("LoadJetpackDirectly: invalid DFF chunk type 0x{:X} at offset {}", dffHeader[0], dffOffset));
		return false;
	}
	uint32_t dffTotalSize = 12 + dffHeader[1];
	std::vector<uint8_t> dffBuffer(dffTotalSize);
	fseek(fp, static_cast<long>(dffOffset * 2048), SEEK_SET);
	if (fread(dffBuffer.data(), 1, dffTotalSize, fp) != dffTotalSize) {
		fclose(fp);
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: failed to read full DFF buffer");
		return false;
	}

	// 2. Read TXD
	// In gta3.img, scan for rwID_TEXDICTIONARY (0x16) chunk around txdOffset * 2048 (handling any sector overflow)
	fseek(fp, static_cast<long>(txdOffset * 2048), SEEK_SET);
	std::vector<uint8_t> scanBuf(4096);
	size_t scanRead = fread(scanBuf.data(), 1, scanBuf.size(), fp);
	uint32_t txdStartByteOffset = 0;
	bool bFoundTxd = false;

	for (size_t i = 0; i + 12 <= scanRead; ++i) {
		uint32_t type = *reinterpret_cast<uint32_t*>(&scanBuf[i]);
		uint32_t ver = *reinterpret_cast<uint32_t*>(&scanBuf[i + 8]);
		if (type == 0x16 && (ver == 0x1803FFFF || ver == 0x1C020037 || ver == 0x18035416)) {
			txdStartByteOffset = static_cast<uint32_t>(txdOffset * 2048 + i);
			bFoundTxd = true;
			break;
		}
	}

	if (!bFoundTxd) {
		fclose(fp);
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: could not find rwID_TEXDICTIONARY (0x16) chunk for jetpack.txd");
		return false;
	}

	fseek(fp, static_cast<long>(txdStartByteOffset), SEEK_SET);
	uint32_t txdHeader[3] = { 0 };
	if (fread(txdHeader, 4, 3, fp) != 3 || txdHeader[0] != 0x16) {
		fclose(fp);
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: failed to read TXD chunk header");
		return false;
	}
	uint32_t txdTotalSize = 12 + txdHeader[1];
	std::vector<uint8_t> txdBuffer(txdTotalSize);
	fseek(fp, static_cast<long>(txdStartByteOffset), SEEK_SET);
	if (fread(txdBuffer.data(), 1, txdTotalSize, fp) != txdTotalSize) {
		fclose(fp);
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: failed to read full TXD buffer");
		return false;
	}
	fclose(fp);

	// 3. Register and load TXD into CTxdStore
	int jetpackTxdSlot = CTxdStore::FindTxdSlot("jetpack");
	if (jetpackTxdSlot == -1) {
		jetpackTxdSlot = CTxdStore::AddTxdSlot("jetpack");
		ClientLog(LogLevel::Info, std::format("LoadJetpackDirectly: added jetpack.txd slot {}", jetpackTxdSlot));
	} else {
		ClientLog(LogLevel::Info, std::format("LoadJetpackDirectly: found existing jetpack.txd slot {}", jetpackTxdSlot));
	}

	RwMemory rwMemTxd { txdBuffer.data(), static_cast<RwUInt32>(txdBuffer.size()) };
	RwStream* streamTxd = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &rwMemTxd);
	if (!streamTxd) {
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: RwStreamOpen failed for TXD");
		return false;
	}
	bool bTxdResult = CTxdStore::LoadTxd(jetpackTxdSlot, streamTxd);
	RwStreamClose(streamTxd, nullptr);
	CTxdStore::AddRef(jetpackTxdSlot);
	ClientLog(LogLevel::Info, std::format("LoadJetpackDirectly: CTxdStore::LoadTxd result: {}", bTxdResult ? "true" : "false"));

	// 4. Load DFF clump into CModelInfo
	CTxdStore::SetCurrentTxd(jetpackTxdSlot);
	auto* pModelInfo = CModelInfo::GetModelInfo(MODEL_JETPACK);
	if (pModelInfo) {
		pModelInfo->m_nTxdIndex = static_cast<int16_t>(jetpackTxdSlot);
	}

	RwMemory rwMemDff { dffBuffer.data(), static_cast<RwUInt32>(dffBuffer.size()) };
	RwStream* streamDff = RwStreamOpen(rwSTREAMMEMORY, rwSTREAMREAD, &rwMemDff);
	if (!streamDff) {
		ClientLog(LogLevel::Warning, "LoadJetpackDirectly: RwStreamOpen failed for DFF");
		return false;
	}
	bool bClumpResult = CFileLoader::LoadClumpFile(streamDff, MODEL_JETPACK);
	RwStreamClose(streamDff, nullptr);
	ClientLog(LogLevel::Info, std::format("LoadJetpackDirectly: CFileLoader::LoadClumpFile result: {}", bClumpResult ? "true" : "false"));

	// 5. Mark loaded in CStreaming so CTaskSimpleJetPack recognizes it
	CStreaming::ms_aInfoForModel[MODEL_JETPACK].m_nLoadState = 1; // LOADSTATE_LOADED
	if (jetpackTxdSlot != -1) {
		CStreaming::ms_aInfoForModel[20000 + jetpackTxdSlot].m_nLoadState = 1;
	}

	bool bSuccess = CStreaming::HasModelLoaded(MODEL_JETPACK);
	ClientLog(LogLevel::Info, std::format("LoadJetpackDirectly: finished! HasModelLoaded(370)={}", bSuccess ? "true" : "false"));
	return bSuccess;
}

void EnsureJetpackLoaded()
{
	constexpr int MODEL_JETPACK = 370;
	// Check if streaming subsystem is initialized (CStreaming::ms_bIsInitialised at 0x9654B8)
	const int* pStreamingInit = reinterpret_cast<const int*>(0x9654B8);
	if (!pStreamingInit || *pStreamingInit == 0) {
		return;
	}

	if (CStreaming::HasModelLoaded(MODEL_JETPACK)) {
		return;
	}

	static uint32_t s_lastAttempt = 0;
	uint32_t now = GetTickCount();
	if (now - s_lastAttempt < 3000) {
		return;
	}
	s_lastAttempt = now;

	LoadJetpackDirectly();
}

void Process()
{
	if (!bInitialized)
		return;

	// Establish the main game thread ID from the known game-thread Process() callback
	DWORD expectedTid = 0;
	nGameThreadId.compare_exchange_strong(expectedTid, GetCurrentThreadId(), std::memory_order_acq_rel);

	SampleNativeTrafficLightStates();

	// Maintain jetpack model loaded for CTaskSimpleJetPack
	EnsureJetpackLoaded();

	// Maintain jetpack clump placement and orientation
	JETPACK_POS_OFFSET = g_vecJetpackOffset;
	JETPACK_ROT_AXIS = g_vecJetpackRotAxis;

	// Strict ceiling enforcement for jetpack flight
	if (g_fJetpackHeightLimit > 0.0f && g_fJetpackHeightLimit < 50000.0f) {
		CPlayerPed* pLocal = FindPlayerPed(-1);
		if (pLocal && pLocal->m_pIntelligence) {
			CTask* pTask = pLocal->m_pIntelligence->m_TaskMgr.FindActiveTaskByType(TASK_SIMPLE_JETPACK);
			if (pTask) {
				float groundZ = TheCamera.CalculateGroundHeight(2);
				if (!std::isfinite(groundZ) || groundZ < -100.0f) {
					groundZ = CWorld::FindGroundZForCoord(pLocal->GetPosition().x, pLocal->GetPosition().y);
				}
				float ceilingZ = groundZ + g_fJetpackHeightLimit;
				float currentZ = pLocal->GetPosition().z;

				if (currentZ >= ceilingZ) {
					if (pLocal->m_vecMoveSpeed.z > 0.0f) {
						pLocal->m_vecMoveSpeed.z = 0.0f;
					}
					if (currentZ > ceilingZ + 0.05f) {
						pLocal->m_vecMoveSpeed.z = -0.05f;
					}
				}
			}
		}
	}

	// 1. Maintain local player infinite sprint
	if (bInfiniteSprint) {
		uint8_t* pPlayerInfo = reinterpret_cast<uint8_t*>(0xB7CD98);
		if (pPlayerInfo) {
			*reinterpret_cast<bool*>(pPlayerInfo + 0x14C) = true;
		}

		CPlayerPed* pLocalPed = FindPlayerPed(-1);
		if (pLocalPed) {
			pLocalPed->ResetSprintEnergy();
		}
	}

	// 2. Synchronize bike knock off states for active peds
	for (const auto& kv : g_PlayerKnockOffBike) {
		uint16_t playerId = kv.first;
		uint8_t state = kv.second;

		CPed* pPed = GetGamePed(playerId);
		if (pPed) {
			pPed->CantBeKnockedOffBike = state;
		}
	}

	// 3. Synchronize fireproof states for active peds
	for (const auto& kv : g_PlayerFireProof) {
		uint16_t playerId = kv.first;
		bool bFireProof = kv.second;

		CPed* pPed = GetGamePed(playerId);
		if (pPed) {
			pPed->bFireProof = bFireProof;
			if (IsLocalPlayerPed(pPed)) {
				uint8_t* pPlayerInfo = reinterpret_cast<uint8_t*>(0xB7CD98);
				if (pPlayerInfo) {
					*reinterpret_cast<bool*>(pPlayerInfo + 0x14E) = bFireProof;
				}
			}
		}
	}

	// 4. Handle Sniper Laser Dot rendering when aiming
	if (nHUDComponents & HUD_COMPONENT_LASERDOT) {
		CPlayerPed* pLocal = FindPlayerPed(-1);
		if (pLocal) {
			uint8_t activeSlot = pLocal->m_nSelectedWepSlot;
			if (activeSlot < 13) {
				CWeapon* pWeapon = &pLocal->m_aWeapons[activeSlot];
				if (pWeapon && pWeapon->m_eWeaponType == WEAPONTYPE_SNIPERRIFLE) {
					CPad* pPad = pLocal->GetPadFromPlayer();
					if (pPad && pPad->GetTarget()) {
						CVector vecCoord;
						float fSize = 0.0f;
						pWeapon->LaserScopeDot(&vecCoord, &fSize);
					}
				}
			}
		}
	}

	// 5. Maintain active rainbow if enabled
	if (bRainbowEnabled) {
		float* pRainbow = reinterpret_cast<float*>(0xC812E4);
		if (pRainbow && *pRainbow < 0.5f) {
			*pRainbow = 1.0f;
		}
	}

	// 6. Maintain Night Vision
	keep_byte(0xC402B8, bNightVision, s_bNightVisionActive);

	// 7. Maintain Thermal Vision
	keep_byte(0xC402B9, bThermalVision, s_bThermalVisionActive);

	// 8. Maintain Infinite Oxygen
	keep_byte(0x96916E, bInfiniteOxygen, s_bInfiniteOxygenActive);

	// 9. Quick reload handler (zeroes weapon timer when reload animation starts)
	if (bQuickReload) {
		CPlayerPed* pLocal = FindPlayerPed(-1);
		if (pLocal) {
			uint8_t slot = pLocal->m_nSelectedWepSlot;
			if (slot < 13) {
				uintptr_t weapon = reinterpret_cast<uintptr_t>(pLocal) + 0x5A0 + slot * 0x1C;
				if (*reinterpret_cast<int*>(weapon + 4) == 2) { // WEAPONSTATE_RELOADING
					*reinterpret_cast<int*>(weapon + 0x10) = 0; // timer: done immediately
				}
			}
		}
	}

	// 10. Poll Pause Menu events
	bool bMenuActive = *reinterpret_cast<bool*>(0xBA67A4);
	uint8_t nMenuPage = *reinterpret_cast<uint8_t*>(0xBA68A5);
	if (bMenuActive != s_bMenuWasActive) {
		s_bMenuWasActive = bMenuActive;
		s_nMenuLastPage = nMenuPage;
		PacketHandler::SendPauseMenuEvent(bMenuActive ? PAUSE_MENU_EVENT_OPEN : PAUSE_MENU_EVENT_CLOSE, nMenuPage, nMenuPage);
	} else if (bMenuActive && nMenuPage != s_nMenuLastPage) {
		uint8_t oldPage = s_nMenuLastPage;
		s_nMenuLastPage = nMenuPage;
		PacketHandler::SendPauseMenuEvent(PAUSE_MENU_EVENT_SUBMENU, oldPage, nMenuPage);
	}

	// 13. Maintain custom Sun Color
	if (bSunColorSet) {
		uint8_t coreR = static_cast<uint8_t>((nSunCoreColor >> 24) & 0xFF);
		uint8_t coreG = static_cast<uint8_t>((nSunCoreColor >> 16) & 0xFF);
		uint8_t coreB = static_cast<uint8_t>((nSunCoreColor >> 8) & 0xFF);

		uint8_t coronaR = static_cast<uint8_t>((nSunCoronaColor >> 24) & 0xFF);
		uint8_t coronaG = static_cast<uint8_t>((nSunCoronaColor >> 16) & 0xFF);
		uint8_t coronaB = static_cast<uint8_t>((nSunCoronaColor >> 8) & 0xFF);

		*reinterpret_cast<uint16_t*>(0xB7C4D0) = coreR;
		*reinterpret_cast<uint16_t*>(0xB7C4D2) = coreG;
		*reinterpret_cast<uint16_t*>(0xB7C4D4) = coreB;
		*reinterpret_cast<uint16_t*>(0xB7C4D6) = coronaR;
		*reinterpret_cast<uint16_t*>(0xB7C4D8) = coronaG;
		*reinterpret_cast<uint16_t*>(0xB7C4DA) = coronaB;
	}

	// 14. Maintain Vehicle Speed Blur intensity
	if (bVehicleBlurEnabled) {
		*reinterpret_cast<int32_t*>(0x8D5104) = nVehicleBlurIntensity;
	}
}

void Shutdown()
{
	if (!bInitialized)
		return;

	ResetTrafficLights();
	RemoveTrafficLightHooks();
	nGameThreadId.store(0, std::memory_order_release);

	MH_DisableHook(reinterpret_cast<void*>(0x6EAE80));
	MH_DisableHook(reinterpret_cast<void*>(0x6EB710));
	MH_DisableHook(reinterpret_cast<void*>(0x716380));
	MH_DisableHook(reinterpret_cast<void*>(0x5893B0));
	MH_DisableHook(reinterpret_cast<void*>(0x58D7D0));
	MH_DisableHook(reinterpret_cast<void*>(0x589270));
	MH_DisableHook(reinterpret_cast<void*>(0x589190));
	MH_DisableHook(reinterpret_cast<void*>(0x5890A0));
	MH_DisableHook(reinterpret_cast<void*>(0x58A330));
	MH_DisableHook(reinterpret_cast<void*>(0x58E020));
	MH_DisableHook(reinterpret_cast<void*>(0x58D9A0));
	MH_DisableHook(reinterpret_cast<void*>(0x4E9E50));

	WantedStarFX::WantedLvlManager::Instance().Uninstall();

	// Restore extended HUD color redirects
	UnhookCallSite(0x58DDD4, s_dwOrigWanted);
	UnhookCallSite(0x4E9F9C, s_dwOrigRadio);
	UnhookCallSite(0x4E9FB2, s_dwOrigRadioTuning);
	UnhookCallSite(0x58EBD5, s_dwOrigClock);
	UnhookCallSite(0x58F607, s_dwOrigMoneyPrint);
	ApplyMoneyPatch(true);
	ApplyClockPatch(true);

	// Restore moon redirects
	RemoveMoonHook();

	// Remove ped animations hook
	RemovePedAnimsHook();

	// Restore reload patches
	ApplyNoReloadPatch(false);
	ApplySwitchReloadPatch(true);

	// Restore blur, sun and plane radar color
	ApplyPlaneRadarColorPatch(255, 255, 255, 255);
	ApplySunColorPatch(false);
	ApplyVehicleBlurPatch(false, 0);

	if (bAircraftHeightLimitOperandsCaptured) {
		for (size_t i = 0; i < AIRCRAFT_HEIGHT_LIMIT_OPERANDS.size(); ++i) {
			plugin::patch::SetRaw(
				AIRCRAFT_HEIGHT_LIMIT_OPERANDS[i],
				&g_AircraftHeightLimitOriginalOperands[i],
				sizeof(g_AircraftHeightLimitOriginalOperands[i]));
		}
		bAircraftHeightLimitOperandsCaptured = false;
	}
	ApplySunEnabled(true);
	bSunRenderOriginalOpcodesCaptured = false;

	// Restore original jetpack max height global (100.0f default)
	plugin::patch::SetFloat(0x8703D8, 100.0f);
	if (s_bJetpackThrustPatched) {
		plugin::patch::SetRaw(0x67F26A, const_cast<uint8_t*>(s_origThrustDampingOpcode), 3);
		s_bJetpackThrustPatched = false;
	}

	// Restore vanilla jetpack clump placement and rotation
	JETPACK_POS_OFFSET = CVector(0.1f, 0.08f, 0.0f);
	JETPACK_ROT_AXIS = CVector(0.0f, 1.0f, 0.0f);
	plugin::patch::SetFloat(0x67EB01, 90.0f);

	ClearAllStates();
	RestoreWaterWaveHeight();
	MH_RemoveHook(reinterpret_cast<void*>(0x6EAE80));
	MH_RemoveHook(reinterpret_cast<void*>(0x6EB710));
	g_origWaterLevelInitialise = nullptr;
	g_origPreRenderWater = nullptr;
	bInitialized = false;
}

void SetAircraftHeightLimit(float limit)
{
	if (!std::isfinite(limit) || limit < 0.0f) {
		ClientLog(LogLevel::Warning, std::format("SetAircraftHeightLimit: rejected invalid limit {:.1f}", limit));
		return;
	}

	g_fAircraftHeightLimit = limit;
	g_fAircraftHeightLimitForGame = limit <= 0.0f ? 100000.0f : limit;
	ApplyAircraftHeightLimitOperandPointers();
}

float GetAircraftHeightLimit()
{
	return g_fAircraftHeightLimit;
}

void SetJetpackHeightLimit(float limit)
{
	if (!std::isfinite(limit) || limit < 0.0f) {
		ClientLog(LogLevel::Warning, std::format("SetJetpackHeightLimit: rejected invalid limit {:.1f}", limit));
		return;
	}

	if (limit <= 0.0f) {
		// Unlimited: write a very large value so the ceiling is effectively disabled.
		// 100000.0f is safely above the world bounds; the game will never clamp thrust.
		plugin::patch::SetFloat(0x8703D8, 100000.0f);
		if (s_bJetpackThrustPatched) {
			plugin::patch::SetRaw(0x67F26A, const_cast<uint8_t*>(s_origThrustDampingOpcode), 3);
			s_bJetpackThrustPatched = false;
		}
		if (g_fJetpackHeightLimit != limit) {
			ClientLog(LogLevel::Info, "SetJetpackHeightLimit: unlimited (writing 100000.0f to 0x8703D8, restored thrust damping)");
			g_fJetpackHeightLimit = limit;
		}
	} else {
		plugin::patch::SetFloat(0x8703D8, limit);
		if (!s_bJetpackThrustPatched) {
			plugin::patch::SetRaw(0x67F26A, const_cast<uint8_t*>(s_patchThrustZeroOpcode), 3);
			s_bJetpackThrustPatched = true;
		}
		if (g_fJetpackHeightLimit != limit) {
			ClientLog(LogLevel::Info, std::format("SetJetpackHeightLimit: limit={:.1f} (written to 0x8703D8, zero thrust patch active)", limit));
			g_fJetpackHeightLimit = limit;
		}
	}
}

float GetJetpackHeightLimit()
{
	return g_fJetpackHeightLimit;
}

void SetJetpackOffset(float x, float y, float z)
{
	g_vecJetpackOffset = { x, y, z };
	JETPACK_POS_OFFSET = g_vecJetpackOffset;
	// ClientLog(LogLevel::Info, std::format("SetJetpackOffset: X={:.3f}, Y={:.3f}, Z={:.3f}", x, y, z));
}

void GetJetpackOffset(float& x, float& y, float& z)
{
	x = g_vecJetpackOffset.x;
	y = g_vecJetpackOffset.y;
	z = g_vecJetpackOffset.z;
}

void SetJetpackRotation(float angle, float axisX, float axisY, float axisZ)
{
	g_fJetpackRotAngle = angle;
	g_vecJetpackRotAxis = { axisX, axisY, axisZ };
	JETPACK_ROT_AXIS = g_vecJetpackRotAxis;
	plugin::patch::SetFloat(0x67EB01, angle);
	// ClientLog(LogLevel::Info, std::format("SetJetpackRotation: Angle={:.1f} deg, Axis=({:.2f}, {:.2f}, {:.2f})", angle, axisX, axisY, axisZ));
}

void GetJetpackRotation(float& angle, float& axisX, float& axisY, float& axisZ)
{
	angle = g_fJetpackRotAngle;
	axisX = g_vecJetpackRotAxis.x;
	axisY = g_vecJetpackRotAxis.y;
	axisZ = g_vecJetpackRotAxis.z;
}

void ResetJetpackOffset()
{
	SetJetpackOffset(0.10f, -0.38f, 0.00f);
	SetJetpackRotation(90.0f, 0.0f, 1.0f, 0.0f);
	ClientLog(LogLevel::Info, "ResetJetpackOffset: reset to default");
}

void SetPlayerKnockedOffBikeState(uint16_t playerId, uint8_t knockState)
{
	g_PlayerKnockOffBike[playerId] = knockState;

	CPed* pPed = GetGamePed(playerId);
	if (pPed) {
		pPed->CantBeKnockedOffBike = knockState;
	}
}

uint8_t GetPlayerKnockedOffBikeState(uint16_t playerId)
{
	auto it = g_PlayerKnockOffBike.find(playerId);
	if (it != g_PlayerKnockOffBike.end()) {
		return it->second;
	}
	return BIKE_KNOCK_OFF_DEFAULT;
}

void SetPlayerFireProof(uint16_t playerId, bool enable)
{
	g_PlayerFireProof[playerId] = enable;

	CPed* pPed = GetGamePed(playerId);
	if (pPed) {
		pPed->bFireProof = enable;
		if (IsLocalPlayerPed(pPed)) {
			uint8_t* pPlayerInfo = reinterpret_cast<uint8_t*>(0xB7CD98);
			if (pPlayerInfo) {
				*reinterpret_cast<bool*>(pPlayerInfo + 0x14E) = enable;
			}
		}
	}
}

bool IsPlayerFireProof(uint16_t playerId)
{
	auto it = g_PlayerFireProof.find(playerId);
	if (it != g_PlayerFireProof.end()) {
		return it->second;
	}
	return false;
}

void TogglePlayerInfiniteSprint(bool enable)
{
	bInfiniteSprint = enable;

	uint8_t* pPlayerInfo = reinterpret_cast<uint8_t*>(0xB7CD98);
	if (pPlayerInfo) {
		*reinterpret_cast<bool*>(pPlayerInfo + 0x14C) = enable;
	}

	if (enable) {
		CPlayerPed* pLocalPed = FindPlayerPed(-1);
		if (pLocalPed) {
			pLocalPed->ResetSprintEnergy();
		}
	}
}

bool IsInfiniteSprintEnabled()
{
	return bInfiniteSprint;
}

void TogglePlayerSun(bool enable)
{
	bSunEnabled = enable;
	ApplySunEnabled(enable);
}

bool IsSunEnabled()
{
	return bSunEnabled;
}

void TogglePlayerMoon(bool enable)
{
	bMoonEnabled = enable;
	ApplyMoonPatch(enable);
}

bool IsMoonEnabled()
{
	return bMoonEnabled;
}

void TogglePlayerStars(bool enable)
{
	bStarsEnabled = enable;
	ApplyStarsPatch(enable);
}

bool IsStarsEnabled()
{
	return bStarsEnabled;
}

void TogglePlayerLowClouds(bool enable)
{
	bLowCloudsEnabled = enable;
	ApplyLowCloudsPatch(enable);
}

bool IsLowCloudsEnabled()
{
	return bLowCloudsEnabled;
}

void TogglePlayerFluffyClouds(bool enable)
{
	bFluffyCloudsEnabled = enable;
}

bool IsFluffyCloudsEnabled()
{
	return bFluffyCloudsEnabled;
}

void TogglePlayerRainbow(bool enable)
{
	bRainbowEnabled = enable;
	ApplyRainbowPatch(enable);
	*reinterpret_cast<float*>(0xC812E4) = enable ? 1.0f : 0.0f;
}

bool IsRainbowEnabled()
{
	return bRainbowEnabled;
}

bool SetWaterLevel(float level, bool includeWorldNonSeaLevel, bool includeWorldSeaLevel, bool includeOutsideWorldLevel)
{
	if (!std::isfinite(level)) {
		return false;
	}

	if ((includeWorldNonSeaLevel || includeWorldSeaLevel) && !CaptureWorldWaterDefaults()) {
		ClientLog(LogLevel::Debug, "Water level update deferred: GTA world water vertices are not initialized");
		return false;
	}

	g_fWaterLevel = level;
	bWaterLevelOverrideEnabled = includeWorldNonSeaLevel || includeWorldSeaLevel || includeOutsideWorldLevel;
	bIncludeWorldNonSeaWater = includeWorldNonSeaLevel;
	bIncludeWorldSeaWater = includeWorldSeaLevel;
	bIncludeOutsideWorldWater = includeOutsideWorldLevel;
	ApplyWaterLevelOverride();

	ClientLog(LogLevel::Info, std::format("World water level set to {:.2f} m (non-sea={}, sea={}, outside={})", level, static_cast<unsigned>(includeWorldNonSeaLevel), static_cast<unsigned>(includeWorldSeaLevel), static_cast<unsigned>(includeOutsideWorldLevel)));
	return true;
}

bool ResetWaterLevel()
{
	const bool worldVerticesAvailable = CaptureWorldWaterDefaults();
	if (worldVerticesAvailable) {
		for (size_t i = 0; i < WATER_WORLD_VERTEX_COUNT; ++i) {
			CWaterLevel::m_aVertices[i].rp.z = g_WorldWaterDefaultLevels[i];
		}
	}

	SetOutsideWorldWaterLevel(0.0f);
	g_fWaterLevel = 0.0f;
	bWaterLevelOverrideEnabled = false;
	bIncludeWorldNonSeaWater = false;
	bIncludeWorldSeaWater = false;
	bIncludeOutsideWorldWater = false;
	SetWaterRenderOrderEnabled(false);
	return worldVerticesAvailable;
}

float GetWaterLevel()
{
	return g_fWaterLevel;
}

bool SetWaterWaveHeight(float height)
{
	if (!std::isfinite(height) || height < -1.0f || height > 100.0f) {
		return false;
	}

	if (height < 0.0f) {
		bRestoreNativeWaterWaves = true;
		RestoreWaterWaveHeight();
	} else {
		bRestoreNativeWaterWaves = false;
		g_fRequestedWaterWaveHeight = height;
		ApplyWaterWaveHeight(height * WATER_WAVE_PERCENT_SCALE);
	}
	ClientLog(LogLevel::Info, std::format("Water wave height set to {:.2f}% of normal waviness (game multiplier={:.2f})", height < 0.0f ? 60.0f : height, g_fWaterWaveHeight));
	return true;
}

float GetWaterWaveHeight()
{
	return bRestoreNativeWaterWaves ? 0.6f : g_fRequestedWaterWaveHeight;
}

void SetWantedLevelStarColour(uint32_t colour)
{
	SetWantedLevelStarColour(WANTED_STAR_ALL, colour);
}

void SetWantedLevelStarColour(uint8_t star, uint32_t colour)
{
	if (star == WANTED_STAR_ALL) {
		g_HUDColours.wantedColor = colour;
		for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
			g_HUDColours.wantedStarColors[i] = colour;
		}
		if (colour != 0) {
			HookCallSite(0x58DDD4, reinterpret_cast<void*>(&ThunkWantedColour), s_dwOrigWanted, "HUD wanted");
		}
		ClientLog(LogLevel::Info, std::format("Set all wanted level star colours to 0x{:08X}", colour));
		return;
	}

	if (star >= 1 && star <= MAX_WANTED_STARS) {
		g_HUDColours.wantedStarColors[star - 1] = colour;
		if (colour != 0) {
			HookCallSite(0x58DDD4, reinterpret_cast<void*>(&ThunkWantedColour), s_dwOrigWanted, "HUD wanted");
		}
		ClientLog(LogLevel::Info, std::format("Set wanted level star {} colour to 0x{:08X}", star, colour));
		return;
	}

	if (star == WANTED_STAR_INACTIVE) {
		g_HUDColours.wantedInactiveColor = colour;
		if (colour != 0) {
			HookCallSite(0x58DDD4, reinterpret_cast<void*>(&ThunkWantedColour), s_dwOrigWanted, "HUD wanted");
		}
		ClientLog(LogLevel::Info, std::format("Set wanted level inactive star colour to 0x{:08X}", colour));
	}
}

uint32_t GetWantedLevelStarColour()
{
	return GetWantedLevelStarColour(WANTED_STAR_1);
}

uint32_t GetWantedLevelStarColour(uint8_t star)
{
	if (star == WANTED_STAR_ALL) {
		return g_HUDColours.wantedColor;
	}
	if (star >= 1 && star <= MAX_WANTED_STARS) {
		return g_HUDColours.wantedStarColors[star - 1];
	}
	if (star == WANTED_STAR_INACTIVE) {
		return g_HUDColours.wantedInactiveColor;
	}
	return 0;
}

void ResetWantedLevelStarColours()
{
	g_HUDColours.wantedColor = 0;
	g_HUDColours.wantedInactiveColor = 0;
	for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
		g_HUDColours.wantedStarColors[i] = 0;
	}
	ClientLog(LogLevel::Info, "Reset all wanted level star colours (including inactive) to default");
}

void FlashWantedLevel(uint8_t count, uint32_t intervalMs, uint32_t flashColor, uint8_t starMask, uint8_t flags)
{
	const uint8_t clampedMask = static_cast<uint8_t>(starMask & WANTED_STAR_MASK_ALL);
	if (clampedMask == 0) {
		return;
	}

	const bool infinite = (flags & WANTED_FLASH_FLAG_INFINITE) != 0;
	const bool startOn = (flags & WANTED_FLASH_FLAG_START_ON) != 0;
	const bool includeInactive = (flags & WANTED_FLASH_FLAG_INCLUDE_INACTIVE) != 0;

	if (intervalMs == 0 || (!infinite && count == 0)) {
		StopWantedLevelFlash(clampedMask);
		return;
	}

	const uint64_t nowTick = GetTickCount64();
	uint32_t currentWantedLevel = 0U;
	if (IsGameInitialized()) {
		if (CWanted* wanted = FindPlayerWanted(-1)) {
			currentWantedLevel = wanted->m_nWantedLevel;
		}
	}

	{
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
			if ((clampedMask & (1U << i)) == 0) {
				continue;
			}
			WantedStarFlashState& state = s_wantedStarFlash[i];
			state.active = true;
			state.infinite = infinite;
			state.startOffPhase = !startOn;
			state.offPhase = state.startOffPhase;
			state.includeInactive = includeInactive;
			state.wasActiveForWanted = (i < currentWantedLevel);
			state.startTick = nowTick;
			state.cycles = infinite ? 0U : count;
			state.intervalMs = intervalMs;
			state.flashColor = flashColor;
		}
	}

	ClientLog(LogLevel::Info, std::format("FlashWantedLevel: mask=0x{:02X}, count={}, interval={}ms, color=0x{:08X}, flags=0x{:02X}", clampedMask, count, intervalMs, flashColor, flags));
	HookCallSite(0x58DDD4, reinterpret_cast<void*>(&ThunkWantedColour), s_dwOrigWanted, "HUD wanted");
}

void FlashWantedStar(uint8_t star, uint8_t count, uint32_t intervalMs, uint32_t flashColor, uint8_t flags)
{
	const uint8_t mask = WantedStarToMask(star);
	if (mask == WANTED_STAR_MASK_NONE) {
		return;
	}
	FlashWantedLevel(count, intervalMs, flashColor, mask, flags);
}

void StopWantedLevelFlash(uint8_t starMask)
{
	const uint8_t clampedMask = static_cast<uint8_t>(starMask & WANTED_STAR_MASK_ALL);
	std::lock_guard<std::mutex> lock(s_wantedStateMutex);
	for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
		if (clampedMask & (1U << i)) {
			s_wantedStarFlash[i] = WantedStarFlashState {};
		}
	}
}

void StopWantedStarFlash(uint8_t star)
{
	const uint8_t mask = WantedStarToMask(star);
	if (mask != WANTED_STAR_MASK_NONE) {
		StopWantedLevelFlash(mask);
	}
}

bool IsWantedStarFlashing(uint8_t star)
{
	if (star == WANTED_STAR_ALL) {
		return GetWantedLevelFlashingMask() != WANTED_STAR_MASK_NONE;
	}
	if (star >= 1 && star <= MAX_WANTED_STARS) {
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		return s_wantedStarFlash[star - 1].active;
	}
	return false;
}

uint8_t GetWantedLevelFlashingMask()
{
	uint8_t mask = 0;
	for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
		if (s_wantedStarFlash[i].active) {
			mask |= static_cast<uint8_t>(1U << i);
		}
	}
	return mask;
}

void TogglePlayerHUDComponents(uint32_t hudComponents)
{
	nHUDComponents = hudComponents;

	// Apply patches for money and clock drawing based on HUD_COMPONENT_MONEY / HUD_COMPONENT_CLOCK bits
	ApplyMoneyPatch((hudComponents & HUD_COMPONENT_MONEY) != 0);
	ApplyClockPatch((hudComponents & HUD_COMPONENT_CLOCK) != 0);
}

uint32_t GetPlayerHUDComponents()
{
	return nHUDComponents;
}

void SetPlayerHUDComponentsColour(uint32_t hudComponents, uint32_t intColour, uint32_t extra)
{
	if (hudComponents & HUD_COMPONENT_AMMO) {
		g_HUDColours.ammoColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_WEAPONICON) {
		g_HUDColours.weaponIconColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_HEALTH) {
		g_HUDColours.healthColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_OXYGEN) {
		g_HUDColours.oxygenColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_ARMOUR) {
		g_HUDColours.armourColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_RADAR) {
		g_HUDColours.radarColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_CROSSHAIR) {
		g_HUDColours.crosshairColor = intColour;
	}
	if (hudComponents & HUD_COMPONENT_MONEY) {
		g_HUDColours.moneyColor = intColour;
		if (intColour != 0) {
			HudColour.m_aColours[HUD_COLOUR_GREEN].red = static_cast<uint8_t>((intColour >> 24) & 0xFF);
			HudColour.m_aColours[HUD_COLOUR_GREEN].green = static_cast<uint8_t>((intColour >> 16) & 0xFF);
			HudColour.m_aColours[HUD_COLOUR_GREEN].blue = static_cast<uint8_t>((intColour >> 8) & 0xFF);
			HudColour.m_aColours[HUD_COLOUR_GREEN].alpha = static_cast<uint8_t>(intColour & 0xFF);
		} else {
			// Restore default Green
			HudColour.m_aColours[HUD_COLOUR_GREEN].red = 54;
			HudColour.m_aColours[HUD_COLOUR_GREEN].green = 104;
			HudColour.m_aColours[HUD_COLOUR_GREEN].blue = 44;
			HudColour.m_aColours[HUD_COLOUR_GREEN].alpha = 255;
		}
	}
	if (hudComponents & HUD_COMPONENT_LASERDOT) {
		g_HUDColours.laserDotColor = intColour;
		ApplyLaserDotColorPatch(intColour);
	}
	if (hudComponents & HUD_COMPONENT_WANTED) {
		if (extra == WANTED_STAR_ALL) {
			g_HUDColours.wantedColor = intColour;
			for (uint8_t i = 0; i < MAX_WANTED_STARS; ++i) {
				g_HUDColours.wantedStarColors[i] = intColour;
			}
		} else if (extra >= 1 && extra <= MAX_WANTED_STARS) {
			g_HUDColours.wantedStarColors[extra - 1] = intColour;
		} else if (extra == WANTED_STAR_INACTIVE) {
			g_HUDColours.wantedInactiveColor = intColour;
		}
		if (intColour != 0)
			HookCallSite(0x58DDD4, reinterpret_cast<void*>(&ThunkWantedColour), s_dwOrigWanted, "HUD wanted");
	}
	if (hudComponents & HUD_COMPONENT_RADIO) {
		g_HUDColours.radioColor = intColour;
		if (intColour != 0)
			HookCallSite(0x4E9F9C, reinterpret_cast<void*>(&ThunkRadioColour), s_dwOrigRadio, "HUD radio");
	}
	if (hudComponents & HUD_COMPONENT_RADIO_TUNING) {
		g_HUDColours.radioTuningColor = intColour;
		if (intColour != 0)
			HookCallSite(0x4E9FB2, reinterpret_cast<void*>(&ThunkRadioTuningColour), s_dwOrigRadioTuning, "HUD radio tuning");
	}
	if (hudComponents & HUD_COMPONENT_CLOCK) {
		g_HUDColours.clockColor = intColour;
		if (intColour != 0)
			HookCallSite(0x58EBD5, reinterpret_cast<void*>(&ThunkClockColour), s_dwOrigClock, "HUD clock");
	}
	if (hudComponents & HUD_COMPONENT_MONEY_SYMBOL) {
		g_HUDColours.moneySymbolColor = intColour;
		if (intColour != 0) {
			HookCallSite(0x58F607, reinterpret_cast<void*>(&Hooked_PrintMoneyString), s_dwOrigMoneyPrint, "HUD money symbol");
		}
	}
}

uint32_t GetPlayerHUDComponentColour(uint32_t hudComponent, uint32_t extra)
{
	switch (hudComponent) {
	case HUD_COMPONENT_AMMO:
		return g_HUDColours.ammoColor;
	case HUD_COMPONENT_WEAPONICON:
		return g_HUDColours.weaponIconColor;
	case HUD_COMPONENT_HEALTH:
		return g_HUDColours.healthColor;
	case HUD_COMPONENT_OXYGEN:
		return g_HUDColours.oxygenColor;
	case HUD_COMPONENT_ARMOUR:
		return g_HUDColours.armourColor;
	case HUD_COMPONENT_RADAR:
		return g_HUDColours.radarColor;
	case HUD_COMPONENT_CROSSHAIR:
		return g_HUDColours.crosshairColor;
	case HUD_COMPONENT_MONEY:
		return g_HUDColours.moneyColor;
	case HUD_COMPONENT_MONEY_SYMBOL:
		return g_HUDColours.moneySymbolColor;
	case HUD_COMPONENT_LASERDOT:
		return g_HUDColours.laserDotColor;
	case HUD_COMPONENT_WANTED: {
		if (extra == WANTED_STAR_ALL)
			return g_HUDColours.wantedColor;
		if (extra >= 1 && extra <= MAX_WANTED_STARS)
			return g_HUDColours.wantedStarColors[extra - 1];
		if (extra == WANTED_STAR_INACTIVE)
			return g_HUDColours.wantedInactiveColor;
		return g_HUDColours.wantedColor;
	}
	case HUD_COMPONENT_RADIO:
		return g_HUDColours.radioColor;
	case HUD_COMPONENT_RADIO_TUNING:
		return g_HUDColours.radioTuningColor;
	case HUD_COMPONENT_CLOCK:
		return g_HUDColours.clockColor;
	default:
		break;
	}
	return 0;
}

// Vision controls
void ToggleNightVision(bool enable) { bNightVision = enable; }
bool IsNightVisionEnabled() { return bNightVision; }

void ToggleThermalVision(bool enable) { bThermalVision = enable; }
bool IsThermalVisionEnabled() { return bThermalVision; }

// Weapon reload mechanics
void SetNoReload(bool enable)
{
	bNoReload = enable;
	ApplyNoReloadPatch(enable);
}
bool IsNoReloadEnabled() { return bNoReload; }

void ToggleSwitchReload(bool enable)
{
	bSwitchReload = enable;
	ApplySwitchReloadPatch(enable);
}
bool IsSwitchReloadEnabled() { return bSwitchReload; }

void ToggleQuickReload(bool enable) { bQuickReload = enable; }
bool IsQuickReloadEnabled() { return bQuickReload; }

// Physics & movement controls
void ToggleInfiniteOxygen(bool enable) { bInfiniteOxygen = enable; }
bool IsInfiniteOxygenEnabled() { return bInfiniteOxygen; }

void SetPlayerPedAnims(uint16_t playerId, uint8_t mode)
{
	g_PlayerPedAnims[playerId] = mode;
	bAnyPedAnims = false;
	for (const auto& kv : g_PlayerPedAnims) {
		if (kv.second != 0) {
			bAnyPedAnims = true;
			break;
		}
	}
}

uint8_t GetPlayerPedAnims(uint16_t playerId)
{
	auto it = g_PlayerPedAnims.find(playerId);
	return (it != g_PlayerPedAnims.end()) ? it->second : 0;
}

void TogglePlayerCursor(bool enable)
{
	bPlayerCursor = enable;
	ToggleSampCursor(enable);
}
bool IsPlayerCursorEnabled() { return bPlayerCursor; }

// Plane radar altimeter color
void SetPlaneRadarColor(uint32_t color)
{
	if (color == 0 || color == 0xFFFFFFFF) {
		bPlaneRadarColorSet = false;
		nPlaneRadarColor = 0xFFFFFFFF;
		ApplyPlaneRadarColorPatch(255, 255, 255, 255);
	} else {
		bPlaneRadarColorSet = true;
		nPlaneRadarColor = color;
		uint8_t r = static_cast<uint8_t>((color >> 24) & 0xFF);
		uint8_t g = static_cast<uint8_t>((color >> 16) & 0xFF);
		uint8_t b = static_cast<uint8_t>((color >> 8) & 0xFF);
		uint8_t a = static_cast<uint8_t>(color & 0xFF);
		ApplyPlaneRadarColorPatch(r, g, b, a);
	}
}

void SetPlaneRadarColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	uint32_t color = (static_cast<uint32_t>(r) << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(b) << 8) | static_cast<uint32_t>(a);
	SetPlaneRadarColor(color);
}

uint32_t GetPlaneRadarColor()
{
	return nPlaneRadarColor;
}

void GetPlaneRadarColor(uint8_t& r, uint8_t& g, uint8_t& b, uint8_t& a)
{
	r = static_cast<uint8_t>((nPlaneRadarColor >> 24) & 0xFF);
	g = static_cast<uint8_t>((nPlaneRadarColor >> 16) & 0xFF);
	b = static_cast<uint8_t>((nPlaneRadarColor >> 8) & 0xFF);
	a = static_cast<uint8_t>(nPlaneRadarColor & 0xFF);
}

// Sun color settings (hexadecimal RGBA)
void SetSunColor(uint32_t coreColor, uint32_t coronaColor)
{
	bSunColorSet = true;
	nSunCoreColor = coreColor;
	nSunCoronaColor = coronaColor;
	ApplySunColorPatch(true);
}

void ResetSunColor()
{
	bSunColorSet = false;
	ApplySunColorPatch(false);
}

bool IsSunColorSet() { return bSunColorSet; }
uint32_t GetSunCoreColor() { return nSunCoreColor; }
uint32_t GetSunCoronaColor() { return nSunCoronaColor; }

// Moon color settings (hexadecimal RGBA)
void SetMoonColor(uint32_t color)
{
	if (color == 0 || color == 0xFFFFFFFF) {
		ResetMoonColor();
		return;
	}
	bMoonColorSet = true;
	nMoonColor = color;
	InstallMoonHook();
}

void ResetMoonColor()
{
	bMoonColorSet = false;
	nMoonColor = 0xFFFFFFFF;
	RemoveMoonHook();
}

bool IsMoonColorSet() { return bMoonColorSet; }
uint32_t GetMoonColor() { return nMoonColor; }

// Vehicle speed blur motion toggle
void ToggleVehicleBlur(bool enable, uint8_t intensity)
{
	bVehicleBlurEnabled = enable;
	nVehicleBlurIntensity = intensity > 0 ? intensity : 36;
	ApplyVehicleBlurPatch(enable, nVehicleBlurIntensity);
}

bool IsVehicleBlurEnabled() { return bVehicleBlurEnabled; }
uint8_t GetVehicleBlurIntensity() { return nVehicleBlurIntensity; }

// Traffic-light controls (atomic, thread-safe reads; safe from main thread or packet thread)
bool SetTrafficLightState(uint8_t direction, uint8_t state)
{
	if (!bTrafficLightHooksInstalled.load(std::memory_order_acquire)) {
		ClientLog(LogLevel::Warning, "SetTrafficLightState ignored: traffic-light hooks unavailable");
		return false;
	}

	if (state != TRAFFIC_LIGHT_AUTO && state > TRAFFIC_LIGHT_OFF) {
		ClientLog(LogLevel::Warning, std::format("SetTrafficLightState: invalid state {}", state));
		return false;
	}

	switch (direction) {
	case TRAFFIC_LIGHT_DIR_ALL:
		nTrafficLightOverrideNS.store(state, std::memory_order_release);
		nTrafficLightOverrideWE.store(state, std::memory_order_release);
		break;
	case TRAFFIC_LIGHT_DIR_NORTH_SOUTH:
		nTrafficLightOverrideNS.store(state, std::memory_order_release);
		break;
	case TRAFFIC_LIGHT_DIR_WEST_EAST:
		nTrafficLightOverrideWE.store(state, std::memory_order_release);
		break;
	case TRAFFIC_LIGHT_DIR_PEDS:
		nTrafficLightOverridePeds.store(state, std::memory_order_release);
		break;
	default:
		ClientLog(LogLevel::Warning, std::format("SetTrafficLightState: invalid direction {}", direction));
		return false;
	}

	return true;
}

uint8_t GetTrafficLightState(uint8_t direction)
{
	switch (direction) {
	case TRAFFIC_LIGHT_DIR_ALL:
	case TRAFFIC_LIGHT_DIR_NORTH_SOUTH: {
		const uint8_t overrideState = nTrafficLightOverrideNS.load(std::memory_order_acquire);
		if (overrideState != TRAFFIC_LIGHT_AUTO) {
			return overrideState;
		}
		return nCachedNativeLightNS.load(std::memory_order_acquire);
	}

	case TRAFFIC_LIGHT_DIR_WEST_EAST: {
		const uint8_t overrideState = nTrafficLightOverrideWE.load(std::memory_order_acquire);
		if (overrideState != TRAFFIC_LIGHT_AUTO) {
			return overrideState;
		}
		return nCachedNativeLightWE.load(std::memory_order_acquire);
	}

	case TRAFFIC_LIGHT_DIR_PEDS: {
		const uint8_t overrideState = nTrafficLightOverridePeds.load(std::memory_order_acquire);
		if (overrideState != TRAFFIC_LIGHT_AUTO) {
			return overrideState;
		}
		return nCachedNativeLightPeds.load(std::memory_order_acquire);
	}

	default:
		return TRAFFIC_LIGHT_UNKNOWN;
	}
}

bool SetTrafficMovementAllowed(uint8_t direction, bool allowed)
{
	return SetTrafficLightState(direction, allowed ? TRAFFIC_LIGHT_GREEN : TRAFFIC_LIGHT_RED);
}

bool IsTrafficMovementAllowed(uint8_t direction)
{
	return GetTrafficLightState(direction) == TRAFFIC_LIGHT_GREEN;
}

void ResetTrafficLights()
{
	nTrafficLightOverrideNS.store(TRAFFIC_LIGHT_AUTO, std::memory_order_release);
	nTrafficLightOverrideWE.store(TRAFFIC_LIGHT_AUTO, std::memory_order_release);
	nTrafficLightOverridePeds.store(TRAFFIC_LIGHT_AUTO, std::memory_order_release);
}

bool AreTrafficLightsOverridden()
{
	return nTrafficLightOverrideNS.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO || nTrafficLightOverrideWE.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO || nTrafficLightOverridePeds.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO;
}

bool IsTrafficLightOverridden(uint8_t direction)
{
	switch (direction) {
	case TRAFFIC_LIGHT_DIR_ALL:
		return nTrafficLightOverrideNS.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO || nTrafficLightOverrideWE.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO;
	case TRAFFIC_LIGHT_DIR_NORTH_SOUTH:
		return nTrafficLightOverrideNS.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO;
	case TRAFFIC_LIGHT_DIR_WEST_EAST:
		return nTrafficLightOverrideWE.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO;
	case TRAFFIC_LIGHT_DIR_PEDS:
		return nTrafficLightOverridePeds.load(std::memory_order_acquire) != TRAFFIC_LIGHT_AUTO;
	default:
		return false;
	}
}

bool AreTrafficLightHooksInstalled()
{
	return bTrafficLightHooksInstalled.load(std::memory_order_acquire);
}

uint8_t ResolveTrafficLightDirection(float headingDeg)
{
	if (!std::isfinite(headingDeg)) {
		return TRAFFIC_LIGHT_DIR_ALL;
	}

	headingDeg = std::fmod(headingDeg, 360.0f);
	if (headingDeg < 0.0f) {
		headingDeg += 360.0f;
	}

	// Matches CTrafficLights::FindTrafficLightTypeFromOrientation (0x49D4D0)
	if ((headingDeg <= 60.0f || headingDeg >= 150.0f) && (headingDeg <= 240.0f || headingDeg >= 330.0f)) {
		return TRAFFIC_LIGHT_DIR_WEST_EAST;
	}
	return TRAFFIC_LIGHT_DIR_NORTH_SOUTH;
}

// Pause menu tracking
bool IsLocalPlayerInPauseMenu()
{
	return s_bMenuWasActive;
}

void ClearAllStates()
{
	g_fAircraftHeightLimit = 800.0f;
	g_fAircraftHeightLimitForGame = 800.0f;
	ApplyAircraftHeightLimitOperandPointers();
	g_fJetpackHeightLimit = 100.0f;
	bInfiniteSprint = false;
	bSunEnabled = true;
	ApplySunEnabled(true);

	bMoonEnabled = true;
	bStarsEnabled = true;
	bLowCloudsEnabled = true;
	bFluffyCloudsEnabled = true;
	bRainbowEnabled = true;
	ResetWaterLevel();
	bRestoreNativeWaterWaves = false;
	g_fRequestedWaterWaveHeight = 0.0f;
	ApplyWaterWaveHeight(0.0f);

	nHUDComponents = HUD_COMPONENT_ALL;
	g_HUDColours = HUDColoursOverride();
	{
		std::lock_guard<std::mutex> lock(s_wantedStateMutex);
		s_nWantedStarDrawIndex = 0;
		s_nActiveWantedLevelForDraw = 0;
		s_bDrawingForcedInactiveSlots = false;
	}
	StopWantedLevelFlash();

	WantedStarFX::WantedLvlManager::Instance().ClearAllTransientState();

	ApplyMoonPatch(true);
	ApplyStarsPatch(true);
	ApplyLowCloudsPatch(true);
	ApplyRainbowPatch(true);
	ApplyMoneyPatch(true);
	ApplyLaserDotColorPatch(0);

	// Restore default Green for money
	HudColour.m_aColours[HUD_COLOUR_GREEN].red = 54;
	HudColour.m_aColours[HUD_COLOUR_GREEN].green = 104;
	HudColour.m_aColours[HUD_COLOUR_GREEN].blue = 44;
	HudColour.m_aColours[HUD_COLOUR_GREEN].alpha = 255;

	// Restore jetpack max height to GTA:SA default (100.0f)
	plugin::patch::SetFloat(0x8703D8, 100.0f);

	uint8_t* pPlayerInfo = reinterpret_cast<uint8_t*>(0xB7CD98);
	if (pPlayerInfo) {
		*reinterpret_cast<bool*>(pPlayerInfo + 0x14C) = false;
		*reinterpret_cast<bool*>(pPlayerInfo + 0x14E) = false;
	}

	bNightVision = false;
	keep_byte(0xC402B8, false, s_bNightVisionActive);
	bThermalVision = false;
	keep_byte(0xC402B9, false, s_bThermalVisionActive);

	bNoReload = false;
	ApplyNoReloadPatch(false);

	bSwitchReload = true;
	ApplySwitchReloadPatch(true);

	bQuickReload = false;

	bInfiniteOxygen = false;
	keep_byte(0x96916E, false, s_bInfiniteOxygenActive);

	g_PlayerPedAnims.clear();
	bAnyPedAnims = false;

	if (bPlayerCursor) {
		bPlayerCursor = false;
		ToggleSampCursor(false);
	}

	bPlaneRadarColorSet = false;
	nPlaneRadarColor = 0xFFFFFFFF;
	ApplyPlaneRadarColorPatch(255, 255, 255, 255);

	bSunColorSet = false;
	nSunCoreColor = 0xFFFFFFFF;
	nSunCoronaColor = 0xFFFFFFFF;
	ApplySunColorPatch(false);

	bMoonColorSet = false;
	nMoonColor = 0xFFFFFFFF;
	RemoveMoonHook();

	bVehicleBlurEnabled = false;
	nVehicleBlurIntensity = 36;
	ApplyVehicleBlurPatch(false, 0);

	ResetTrafficLights();

	s_bMenuWasActive = false;
	s_nMenuLastPage = 0;

	g_PlayerKnockOffBike.clear();
	g_PlayerFireProof.clear();
}

}
