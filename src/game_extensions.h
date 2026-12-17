#pragma once

#include <windows.h>
#include <cstdint>
#include <string>

namespace GameExtensions {

// Lifecycle
bool Initialize(HMODULE pluginModule = nullptr);
void Process();
void Shutdown();

// Jetpack asset management
void EnsureJetpackLoaded();

// Gameplay controls
void SetAircraftHeightLimit(float limit);
float GetAircraftHeightLimit();

void SetJetpackHeightLimit(float limit);
float GetJetpackHeightLimit();

// Jetpack clump placement & orientation
void SetJetpackOffset(float x, float y, float z);
void GetJetpackOffset(float& x, float& y, float& z);

void SetJetpackRotation(float angle, float axisX, float axisY, float axisZ);
void GetJetpackRotation(float& angle, float& axisX, float& axisY, float& axisZ);

void ResetJetpackOffset();

void SetPlayerKnockedOffBikeState(uint16_t playerId, uint8_t knockState);
uint8_t GetPlayerKnockedOffBikeState(uint16_t playerId);

void SetPlayerFireProof(uint16_t playerId, bool enable);
bool IsPlayerFireProof(uint16_t playerId);

void TogglePlayerInfiniteSprint(bool enable);
bool IsInfiniteSprintEnabled();

// Environmental visual controls
void TogglePlayerSun(bool enable);
bool IsSunEnabled();

// Sky elements controls (UG:MP Parity)
void TogglePlayerMoon(bool enable);
bool IsMoonEnabled();

void TogglePlayerStars(bool enable);
bool IsStarsEnabled();

void TogglePlayerLowClouds(bool enable);
bool IsLowCloudsEnabled();

void TogglePlayerFluffyClouds(bool enable);
bool IsFluffyCloudsEnabled();

void TogglePlayerRainbow(bool enable);
bool IsRainbowEnabled();

// Water controls
bool SetWaterLevel(float level, bool includeWorldNonSeaLevel, bool includeWorldSeaLevel, bool includeOutsideWorldLevel);
bool ResetWaterLevel();
float GetWaterLevel();

bool SetWaterWaveHeight(float height);
float GetWaterWaveHeight();

// HUD Components controls (UG:MP Parity)
void TogglePlayerHUDComponents(uint32_t hudComponents);
uint32_t GetPlayerHUDComponents();

void SetPlayerHUDComponentsColour(uint32_t hudComponents, uint32_t intColour, uint32_t extra = 0);
uint32_t GetPlayerHUDComponentColour(uint32_t hudComponent, uint32_t extra = 0);

// Vision controls
void ToggleNightVision(bool enable);
bool IsNightVisionEnabled();

void ToggleThermalVision(bool enable);
bool IsThermalVisionEnabled();

// Weapon reload mechanics
void SetNoReload(bool enable);
bool IsNoReloadEnabled();

void ToggleSwitchReload(bool enable);
bool IsSwitchReloadEnabled();

void ToggleQuickReload(bool enable);
bool IsQuickReloadEnabled();

// Physics & movement controls
void ToggleInfiniteOxygen(bool enable);
bool IsInfiniteOxygenEnabled();

void SetPlayerPedAnims(uint16_t playerId, uint8_t mode);
uint8_t GetPlayerPedAnims(uint16_t playerId);

void TogglePlayerCursor(bool enable);
bool IsPlayerCursorEnabled();

// Plane radar altimeter color
void SetPlaneRadarColor(uint32_t color);
void SetPlaneRadarColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
uint32_t GetPlaneRadarColor();
void GetPlaneRadarColor(uint8_t& r, uint8_t& g, uint8_t& b, uint8_t& a);

// Sun color settings (hexadecimal RGBA)
void SetSunColor(uint32_t coreColor, uint32_t coronaColor);
void ResetSunColor();
bool IsSunColorSet();
uint32_t GetSunCoreColor();
uint32_t GetSunCoronaColor();

// Moon color settings (hexadecimal RGBA)
void SetMoonColor(uint32_t color);
void ResetMoonColor();
bool IsMoonColorSet();
uint32_t GetMoonColor();

// Vehicle speed blur motion toggle
void ToggleVehicleBlur(bool enable, uint8_t intensity = 36);
bool IsVehicleBlurEnabled();
uint8_t GetVehicleBlurIntensity();

// Traffic lights (Green/Yellow/Red + movement allowance)
// direction: TRAFFIC_LIGHT_DIR_ALL / NORTH_SOUTH / WEST_EAST / PEDS
// state: TRAFFIC_LIGHT_GREEN / YELLOW / RED / OFF / AUTO (255 clears override)
bool SetTrafficLightState(uint8_t direction, uint8_t state);
uint8_t GetTrafficLightState(uint8_t direction);
bool SetTrafficMovementAllowed(uint8_t direction, bool allowed);
bool IsTrafficMovementAllowed(uint8_t direction);
void ResetTrafficLights();
bool AreTrafficLightsOverridden();
bool IsTrafficLightOverridden(uint8_t direction);
bool AreTrafficLightHooksInstalled();
uint8_t ResolveTrafficLightDirection(float headingDeg);

// Pause menu tracking
bool IsLocalPlayerInPauseMenu();

// Reset when client disconnects
void ClearAllStates();

// Wanted Level Star Colours & Per-Star Flashing
// star: 0 (WANTED_STAR_ALL) = all 6 stars, 1..6 = specific star (1 = rightmost, 6 = leftmost), 7 (WANTED_STAR_INACTIVE) = inactive slots
// colour: 0xRRGGBBAA (0 = reset override; AA == 0 preserves GTA:SA native alpha/blinking)
void SetWantedLevelStarColour(uint32_t colour);
void SetWantedLevelStarColour(uint8_t star, uint32_t colour);
uint32_t GetWantedLevelStarColour();
uint32_t GetWantedLevelStarColour(uint8_t star);
void ResetWantedLevelStarColours();
void FlashWantedLevel(uint8_t count = 1, uint32_t intervalMs = 500, uint32_t flashColor = 0x808080FF, uint8_t starMask = 0x3F, uint8_t flags = 0);
void FlashWantedStar(uint8_t star, uint8_t count = 1, uint32_t intervalMs = 500, uint32_t flashColor = 0x808080FF, uint8_t flags = 0);
void StopWantedLevelFlash(uint8_t starMask = 0x3F);
void StopWantedStarFlash(uint8_t star);
bool IsWantedStarFlashing(uint8_t star = 0);
uint8_t GetWantedLevelFlashingMask();
}
