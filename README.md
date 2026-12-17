# BrownTurbo-ExtendedGame

---

## Overview

ExtendedGame is an extensible game expansion framework for SA-MP, bringing single-player gameplay mechanics, advanced character customization, and additional features to multiplayer. allows SA-MP and open.mp servers to control client-side visuals, audio, HUD elements, and world state that are normally unavailable in standard scripting.

## Features

- CJ Customization and Model 0 Fix: Change CJ clothes, body stats, and appearance safely in multiplayer.
- Wanted Star FX: Customize wanted star colors, flashing waveforms, per-star overrides, burst effects, inactive star display, and 6-tier escalation styles (also controllable via an optional local INI file).
- Client Audio Streams: Play, pause, stop, and manage client-side audio streams from the server.
- Client Progress Bars: Create and update custom progress bars on the client.
- GPS Manager: Manage client-side GPS routes and navigation.
- Roads Manager: Control road-related extensions on the client.
- Water Zones: Manage custom water zones.
- TextDraw Rotation: Apply rotation to TextDraws on the client.
- Game Extensions: Additional client-side hooks and utilities (moon size, wanted level flashing, HUD extensions, and state cleanup on disconnect).

---

1. Copy [`pawn/extendedgame.inc`](pawn/extendedgame.inc) into your server's `pawno/include/` directory.
2. In your gamemode or filterscript:
```pawn
#include <a_samp>
#include <Pawn.RakNet>
#include <extendedgame>

// Callback triggered when plugin presence is resolved for a player
public OnPlayerExtendedGameCheck(playerid, bool:installed, version) {
    if (installed) {
        printf("[Plugin] Player %d has BrownTurbo-ExtendedGame ASI installed (v%d.%d)!", playerid, (version >> 8) & 0xFF, version & 0xFF);
    } else {
        printf("[Plugin] Player %d does NOT have BrownTurbo-ExtendedGame ASI installed.", playerid);
    }
    return 1;
}

// Example: Safely assign skin 0 only if player has the plugin installed
SetPlayerSkinSafe(playerid, 0, 299); // sets 299 if player doesn't have ASI installed!

// Example: Change player's shirt to green hoodie (auto-syncs to all streaming players)
SetPlayerCJClothes(-1, playerid, CJ_SLOT_TORSO, "hoodyam", "hoody", true);

// Example: Change player's haircut to Afro
SetPlayerCJClothes(-1, playerid, CJ_SLOT_HEAD, "afro", "head", true);

// Example: Put on aviator sunglasses
SetPlayerCJClothes(-1, playerid, CJ_SLOT_GLASSES, "shades", "glasses", true);

// Example: Make CJ muscular (fat: 0, muscle: 1000)
SetPlayerCJBodyStats(-1, playerid, 0.0, 1000.0, true);

// Example: Set full coordinated outfit in one network packet
new slots[4] = { CJ_SLOT_TORSO, CJ_SLOT_LEGS, CJ_SLOT_SHOES, CJ_SLOT_HEAD };
new textures[4][32] = { "hoodyam", "jeansdenim", "sneakerbklc", "dreads" };
new models[4][32] = { "hoody", "jeans", "sneaker", "head" };
SetPlayerCJFullOutfit(-1, playerid, 100.0, 600.0, slots, textures, models, 4);

// Example: Query player's server-side outfit
if (IsPlayerUsingCJSkin(playerid)) {
    new Float:fat, Float:muscle, tex[32], mdl[32];
    GetPlayerCJBodyStats(playerid, fat, muscle);
    GetPlayerCJClothes(playerid, CJ_SLOT_TORSO, tex, mdl);
}

// Example: Reset to default singleplayer clothes
ResetPlayerCJClothes(-1, playerid, true, true);

// Example: Clear client cache
ClearPlayerCJCache(-1, playerid);

// Example: Create a client-rendered HUD bar (one of 64 local slots)
CreateClientProgressBar(playerid, 0, 548.0, 66.0, 60.0, 8.0,
    0xEF4444FF, 100.0, CLIENT_PROGRESS_BAR_DIR_RIGHT);
SetClientProgressBarValue(playerid, 0, 75.0);
HideClientProgressBar(playerid, 0);
ShowClientProgressBar(playerid, 0);
DestroyClientProgressBar(playerid, 0);

// --- UG:MP Parity Gameplay & Environment Functions ---

// 1. Set aircraft height ceiling (in meters)
SetAircraftHeightLimitForPlayer(playerid, 1500.0);
new Float:curAir = GetPlayerAircraftHeightLimit(playerid);

// 2. Set jetpack height ceiling (in meters)
SetJetpackHeightLimitForPlayer(playerid, 350.0);
new Float:curJet = GetPlayerJetpackHeightLimit(playerid);

// 3. Control bike knock-off behavior
SetPlayerKnockedOffBikeState(playerid, BIKE_KNOCK_OFF_NEVER); // 0=Default, 1=Never, 2=Always

// 4. Set fire immunity
SetPlayerFireProof(playerid, true);

// 5. Toggle infinite sprint (never tired)
TogglePlayerInfiniteSprint(playerid, true);

// 6. Toggle sun and flare visibility
TogglePlayerSun(playerid, false); // Hides sun

// --- UG:MP Parity Sky & Environment Controls ---

// Toggle moon globally or per-player
ToggleMoon(false); // Global
TogglePlayerMoon(playerid, true); // Per-player
new bool:moonOn = IsPlayerMoonEnabled(playerid);

// Toggle stars globally or per-player
ToggleStars(false);
TogglePlayerStars(playerid, true);
new bool:starsOn = IsPlayerStarsEnabled(playerid);

// Toggle low clouds billboards globally or per-player
ToggleLowClouds(false);
TogglePlayerLowClouds(playerid, true);
new bool:lowCloudsOn = IsPlayerLowCloudsEnabled(playerid);

// Toggle fluffy volumetric clouds globally or per-player
ToggleFluffyClouds(false);
TogglePlayerFluffyClouds(playerid, true);
new bool:fluffyOn = IsPlayerFluffyCloudsEnabled(playerid);

// Toggle rainbow globally or per-player
ToggleRainbow(true);
TogglePlayerRainbow(playerid, false);
new bool:rainbowOn = IsPlayerRainbowEnabled(playerid);

// --- MTA-style Water Controls ---

// Set this player's sea and non-sea world water; optionally include outside-world water.
SetPlayerWaterLevel(playerid, 5.0, true, true, false);
new Float:waterLevel = GetPlayerWaterLevel(playerid);
ResetPlayerWaterLevel(playerid);

// Set wave intensity percent (0..100); -1 restores native weather-driven waves.
SetPlayerWaterWaveHeight(playerid, 5.0);
SetPlayerWaterWaveHeight(-1, 12.0); // Set for all current and future players
new Float:waveHeight = GetPlayerWaterWaveHeight(playerid);

// --- UG:MP Parity HUD Components Controls ---

// Toggle individual or multiple HUD components using bitmask
// Component masks:
//   HUD_COMPONENT_AMMO         (1)
//   HUD_COMPONENT_WEAPONICON   (2)
//   HUD_COMPONENT_HEALTH       (4)
//   HUD_COMPONENT_OXYGEN       (8)
//   HUD_COMPONENT_ARMOUR       (16)
//   HUD_COMPONENT_RADAR        (32)
//   HUD_COMPONENT_CROSSHAIR    (64)
//   HUD_COMPONENT_MONEY        (128)
//   HUD_COMPONENT_LASERDOT     (256)
//   HUD_COMPONENT_ALL          (511)
TogglePlayerHUDComponents(playerid, HUD_COMPONENT_ALL & ~HUD_COMPONENT_MONEY); // Hide money only
new hudMask = GetPlayerHUDComponents(playerid);

// Change colors of specific HUD components (RGBA integer)
SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_HEALTH, 0xFF0000FF); // Red health bar
SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_LASERDOT, 0x00FF00FF); // Green sniper laser dot
new col = GetPlayerHUDComponentColour(playerid, HUD_COMPONENT_HEALTH);

// --- TextDraw Rotation & Spin Animation ---

// Rotate a global TextDraw 45 degrees with auto-pivot at its visual center
SetTextDrawRotation(myTextDraw, 45.0);

// Rotate and continuously spin a global TextDraw at 90 deg/s
SetTextDrawRotation(myTextDraw, 0.0, -1.0, -1.0, 90.0);

// Spin a player textdraw around an explicit screen pivot (640x480 coordinate space)
SetPlayerTextDrawRotation(playerid, myPlayerTD, 0.0, 320.0, 240.0, 180.0);

// Reset rotation
ResetTextDrawRotation(myTextDraw);
ResetPlayerTextDrawRotation(playerid, myPlayerTD);

// --- Custom Water Zones ---

// Create a global swimmable water pool (minX, minY, maxX, maxY, surfaceZ, bottomZ)
new zoneId = CreateWaterZone(1000.0, -2000.0, 1100.0, -1900.0, 15.0, -5.0);

// Dynamically change water height
SetWaterZoneLevel(zoneId, 18.0);

// Query water zone properties
new Float:level;
GetWaterZoneLevel(zoneId, level);

// Destroy custom water zone
DestroyWaterZone(zoneId);

// --- Vision Controls ---
ToggleNightVision(playerid, true);
ToggleThermalVision(playerid, false);

// --- Weapon Reload Mechanics ---
SetPlayerNoReload(playerid, true);           // Infinite magazine clip
TogglePlayerSwitchReload(playerid, false);   // Disable weapon switch auto-reload
ToggleQuickReloadForPlayer(playerid, true);  // Instant reload animation

// --- Physics & Movement ---
TogglePlayerInfiniteOxygen(playerid, true);  // Infinite underwater breath
SetPlayerPedAnims(playerid, false);          // Disable CJ walk/run anims (standard ped anims)
TogglePlayerCursor(playerid, true);          // Show cursor

// --- Plane Radar Altimeter Color (Hexadecimal 0xRRGGBBAA) ---
SetPlaneRadarColor(playerid, 0x00FFFFFF);      // Cyan altimeter horizon line
SetPlaneRadarColorForAll(0xFF0000FF);          // Red altimeter for all players

// --- Sun Color Overrides (Hexadecimal 0xRRGGBBAA) ---
SetPlayerSunColor(playerid, 0xFF2020FF, 0xFF8800AA); // Red core, orange corona
ResetPlayerSunColor(playerid);                       // Restore default timecycle sun
SetSunColorForAll(0xFFFF00FF, 0xFFA500FF);           // Set gold sun for all players
ResetSunColorForAll();

// --- Moon Color Overrides (Hexadecimal 0xRRGGBBAA) ---
SetPlayerMoonColor(playerid, 0xFF2020FF);      // Blood moon
ResetPlayerMoonColor(playerid);                // Restore default moon
SetMoonColorForAll(0x4080FFFF);                // Blue moon for all players
ResetMoonColorForAll();

// --- Vehicle Motion Blur (Restored in SA-MP) ---
TogglePlayerVehicleBlur(playerid, true, 36);   // Enable speed motion blur (intensity 0..255)
ToggleVehicleBlurForAll(true, 50);             // Enable motion blur for all players

// --- Pause Menu Tracking Callbacks ---
public OnPlayerOpenPauseMenu(playerid) {
    printf("Player %d opened the pause menu.", playerid);
    return 1;
}

public OnPlayerClosePauseMenu(playerid) {
    printf("Player %d closed the pause menu.", playerid);
    return 1;
}

public OnPlayerEnterPauseSubmenu(playerid, from, to) {
    printf("Player %d moved in pause menu from page %d to %d.", playerid, from, to);
    return 1;
}
```

See [`pawn/extendedgame_example.pwn`](pawn/extendedgame_example.pwn) for a complete working filterscript with commands (`/shirt`, `/pants`, `/shoes`, `/hair`, `/glasses`, `/hat`, `/body`, `/tattoo`, `/outfit`, `/bare`, `/clearcache`, `/myoutfit`, `/checkplugin`, `/setcj`, `/airlimit`, `/jetlimit`, `/bikerule`, `/fireproof`, `/sprint`, `/sun`, `/moon`, `/stars`, `/lowclouds`, `/fluffyclouds`, `/rainbow`, `/hud`, `/hudcol`, `/stream`, `/stopstream`, `/tdhelp`, `/tdcreate`, `/tdrotate`, `/tdspin`, `/tdreset`, `/tddestroy`, `/ptdcreate`, `/ptdrotate`, `/ptdspin`, `/ptdreset`, `/ptddestroy`, `/wzcreate`, `/wzlevel`, `/wzdestroy`, `/nv`, `/tv`, `/noreload`, `/switchreload`, `/quickreload`, `/oxygen`, `/pedanims`, `/cursor`, `/planeradar`, `/suncolor`, `/resetsuncolor`, `/mooncolor`, `/resetmooncolor`, `/vehicleblur`, `/hudwanted`, `/hudradio`, `/hudclock`, `/ispause`).

---

## Client-Side Installation

- Make sure you have an ASI loader installed in your GTA: San Andreas directory.
1. Compile the plugin (or use pre-built binary from [`releases`](releases)): Output is generated at `bin/Release/brownturbo-extendedgame.asi`
2. Copy both `brownturbo-extendedgame.asi` and other DLLs (such as base.dll or base_ssl.dll) into your GTA San Andreas root directory (where `gta_sa.exe` and an ASI loader such as Silent's ASI Loader or VorbisFile ASI Loader are installed).

---

## Building from Source

### Prerequisites
- CMake (>= 3.23)
- Visual Studio 2022 / 2026 Build Tools (with C++ Desktop workload and x86 compiler)

### Build
```powershell
# Generate Visual Studio 32-bit project
cmake -B ./build -A Win32 -DCMAKE_POLICY_VERSION_MINIMUM="3.5" --preset=vcpkg

# Compile Release binary
cmake --build ./build --config Release
```

## Compatibility
- Client: GTA: San Andreas 1.0 US (Win32)
- Multiplayer: SA-MP 0.3.7-R1, 0.3.7-R3-1, 0.3.7-R5-1, 0.3.DL-1, and open.mp clients using those versions
- Server: open.mp server (requires Pawn.RakNet for RakNet support)