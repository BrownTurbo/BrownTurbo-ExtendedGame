#include "packet_handler.h"
#include "cj_manager.h"
#include "client_audio_streams.h"
#include "client_progress_bars.h"
#include "defs.h"
#include "game_extensions.h"
#include "gps_manager.h"
#include "roads_manager.h"
#include "textdraw_rotation.h"
#include "utils.h"
#include "water_zones.h"
#include "wanted_star_fx.h"

#include <game_sa/CKeyGen.h>
#include <game_sa/CPed.h>
#include <CVehicle.h>
#include <common.h>

#include <format>
#include <string>
#include <vector>

namespace PacketHandler {

static bool bHooked = false;
static bool bHandshakeConfirmed = false;
static uint32_t s_lastAuthRetryTick = 0;
static uint32_t s_handshakeRetryCount = 0;

static float lastJetpackPosX = 0.0f; // SET_JETPACK_OFFSET
static float lastJetpackPosY = 0.0f; // SET_JETPACK_OFFSET
static float lastJetpackPosZ = 0.0f; // SET_JETPACK_OFFSET
static float lastJetpackRotAngle = 90.0f; // SET_JETPACK_OFFSET
static float lastJetpackRotAxisX = 0.0f; // SET_JETPACK_OFFSET
static float lastJetpackRotAxisY = 1.0f; // SET_JETPACK_OFFSET
static float lastJetpackRotAxisZ = 0.0f; // SET_JETPACK_OFFSET
static float s_lastLimit = -1.0f; // SET_AIRCRAFT_HEIGHT_LIMIT
static float s_lastJetpackLimit = -1.0f; // SET_JETPACK_HEIGHT_LIMIT
static uint8_t s_lastKnockState = 255; // SET_BIKE_KNOCK_OFF
static uint8_t s_lastFireProof = 255;  // SET_FIRE_PROOF
static uint8_t s_lastInfiniteSprint = 255;  // SET_INFINITE_SPRINT
static uint8_t s_lastSun = 255; // SET_SUN
static uint8_t s_lastMoon = 255;  // TOGGLE_MOON
static uint8_t s_lastStars = 255; // TOGGLE_STARS
static uint8_t s_lastLowClouds = 255;  // TOGGLE_LOW_CLOUDS
static uint8_t s_lastFluffyClouds = 255; // TOGGLE_FLUFFY_CLOUDS
static uint8_t s_lastRainbow = 255;  // TOGGLE_RAINBOW
static uint8_t s_lastNightVision = 255;  // TOGGLE_NIGHT_VISION
static uint8_t s_lastThermalVision = 255; // TOGGLE_THERMAL_VISION
static uint8_t s_lastNoReload = 255; // SET_NO_RELOAD
static uint8_t s_lastSwitchReload = 255; // TOGGLE_SWITCH_RELOAD
static uint8_t s_lastQuickReload = 255;  // TOGGLE_QUICK_RELOAD
static uint8_t s_lastInfiniteOxygen = 255;  // TOGGLE_INFINITE_OXYGEN
static uint8_t s_lastCursor = 255; // TOGGLE_CURSOR
static uint32_t s_lastPlaneRadarColor = 0xFFFFFFFF; // SET_PLANE_RADAR_COLOR
static uint32_t s_lastSunCore = 0xFFFFFFFF; // SET_SUN_COLOR core
static uint32_t s_lastSunCorona = 0xFFFFFFFF; // SET_SUN_COLOR corona
static bool s_lastResetSun = false;  // RESET_SUN_COLOR
static uint32_t s_lastMoonColor = 0xFFFFFFFF; // SET_MOON_COLOR
static bool s_lastResetMoon = false; // RESET_MOON_COLOR
static uint8_t s_lastVehicleBlurEnable = 255; // TOGGLE_VEHICLE_BLUR enable
static uint8_t s_lastVehicleBlurIntensity = 255;  // TOGGLE_VEHICLE_BLUR intensity
static uint16_t s_lastTargetId = 0;  // SET_PLAYER_PED_ANIMS
static uint8_t s_lastMode = 0;  // SET_PLAYER_PED_ANIMS
static float lastGPSX = 0.0f; // GPS_SET_DESTINATION
static float lastGPSY = 0.0f; // GPS_SET_DESTINATION
static float lastGPSZ = 0.0f; // GPS_SET_DESTINATION
static uint32_t lasthudComponents = HUD_COMPONENT_ALL; // TOGGLE_HUD_COMPONENTS

// Reads an 8-bit length-prefixed ASCII string
static bool ReadPacketString(RakNet::BitStream& bs, std::string& outStr, size_t maxLen = 64)
{
	outStr.clear();
	if (bs.GetNumberOfUnreadBits() < 8)
		return false;

	uint8_t len = 0;
	bs.Read(len);
	if (len == 0)
		return true;
	if (len > maxLen)
		return false;

	if (BITS_TO_BYTES(bs.GetNumberOfUnreadBits()) < len) {
		return false;
	}

	char buf[256];
	if (len >= sizeof(buf))
		return false;
	bs.Read(buf, len);
	buf[len] = '\0';
	outStr.assign(buf, len);
	return true;
}

static bool ReadWantedStarStyle(RakNet::BitStream& bs, WantedStarFX::StarStyle& out)
{
	uint32_t primary = 0, secondary = 0, dropColor = 0, periodMs = 600;
	int8_t edgeSize = -1;
	uint8_t waveform = 0, scope = 0, styleFlags = 0;
	float dutyCycle = 0.5f, phaseStep = 0.1667f, minAlpha = 1.0f, maxAlpha = 1.0f, rainbowSpeedHz = 0.35f;

	if (!bs.Read(primary) || !bs.Read(secondary) || !bs.Read(dropColor) || !bs.Read(edgeSize) || !bs.Read(waveform) || !bs.Read(scope) || !bs.Read(periodMs) || !bs.Read(dutyCycle) || !bs.Read(phaseStep) || !bs.Read(minAlpha) || !bs.Read(maxAlpha) || !bs.Read(rainbowSpeedHz) || !bs.Read(styleFlags)) {
		return false;
	}

	auto finiteOr = [](float v, float fallback) {
		return std::isfinite(v) ? v : fallback;
	};

	out.primary = WantedStarFX::RGBA::FromHex(primary);
	out.secondary = WantedStarFX::RGBA::FromHex(secondary);
	out.dropColor = WantedStarFX::RGBA::FromHex(dropColor);
	out.edgeSize = edgeSize;
	out.waveform = static_cast<WantedStarFX::FlashWaveform>(std::clamp<int>(waveform, 0, static_cast<int>(WantedStarFX::FlashWaveform::RainbowHue)));
	out.scope = static_cast<WantedStarFX::StarScope>(std::clamp<int>(scope, 0, static_cast<int>(WantedStarFX::StarScope::AlternatingEvenOdd)));
	out.periodMs = (std::max)(50u, periodMs);
	out.dutyCycle = std::clamp(finiteOr(dutyCycle, 0.5f), 0.0f, 1.0f);
	out.phaseStep = finiteOr(phaseStep, 0.1667f);
	out.minAlphaFactor = std::clamp(finiteOr(minAlpha, 1.0f), 0.0f, 1.0f);
	out.maxAlphaFactor = std::clamp(finiteOr(maxAlpha, 1.0f), 0.0f, 1.0f);
	out.rainbowSpeedHz = (std::max)(0.01f, finiteOr(rainbowSpeedHz, 0.35f));
	out.overrideDropColor = (styleFlags & WANTED_FX_STYLE_FLAG_OVERRIDE_DROP) != 0;
	out.hideOnOffPhase = (styleFlags & WANTED_FX_STYLE_FLAG_HIDE_OFF_PHASE) != 0;
	out.useHsvBlend = (styleFlags & WANTED_FX_STYLE_FLAG_USE_HSV_BLEND) != 0;
	out.allowInactive = (styleFlags & WANTED_FX_STYLE_FLAG_ALLOW_INACTIVE) != 0;
	return true;
}

bool OnReceivePacket(Packet* p)
{
	if (!p || !p->data || p->length < 1) {
		return true;
	}

	unsigned char packetId = p->data[0];
	size_t headerOffset = 1;

	// Handle RakNet timestamped packets
	if (packetId == ID_TIMESTAMP) {
		if (p->length < sizeof(unsigned char) + sizeof(RakNetTime) + 1) {
			return true;
		}
		packetId = p->data[sizeof(unsigned char) + sizeof(RakNetTime)];
		headerOffset = sizeof(unsigned char) + sizeof(RakNetTime) + 1;
	}

	if (packetId == ID_CONNECTION_REQUEST_ACCEPTED) {
		ClientLog(LogLevel::Info, "Received ID_CONNECTION_REQUEST_ACCEPTED, announcing plugin...");
		s_handshakeRetryCount = 0;
		s_lastAuthRetryTick = GetTickCount();
		SendHandshakePong(0);
		return true;
	}

	// Client disconnection from server: clear all cached clothing and gameplay states
	if (packetId == ID_DISCONNECTION_NOTIFICATION || packetId == ID_CONNECTION_LOST) {
		ClientLog(LogLevel::Info, "Disconnected from server, clearing states...");
		bHandshakeConfirmed = false;
		s_handshakeRetryCount = 0;
		CJManager::ClearAllCachedStates();
		GameExtensions::ClearAllStates();
		ClientAudioStreams::StopAll();
		ClientProgressBars::ClearAll();
		TextDrawRotation::ClearAllStates();
		WaterZones::ClearAllStates();
		return true;
	}

	// Only process our custom Packet ID 252
	if (packetId != EXTENDEDGAME_PACKET_ID) {
		return true;
	}

	// Construct BitStream over packet data
	RakNet::BitStream bs(p->data, p->length, false);
	bs.IgnoreBits(static_cast<int>(headerOffset * 8));

	// Minimum payload needed: playerId (2 bytes) + actionId (1 byte) = 3 bytes
	if (bs.GetNumberOfUnreadBits() < 24) {
		return false; // Consume malformed packet
	}

	uint16_t playerId = 0;
	uint8_t actionId = 0;
	if (!bs.Read(playerId) || !bs.Read(actionId)) {
		return false;
	}

	if (!bHandshakeConfirmed && actionId != CJ_ACTION_HANDSHAKE_PING) {
		bHandshakeConfirmed = true;
		s_handshakeRetryCount = 0;
		ClientLog(LogLevel::Info, "Packet received from server, handshake confirmed!");
	}

	ClientLog(LogLevel::Debug, std::format("Received Packet 252: playerId={}, actionId={}", playerId, static_cast<int>(actionId)));

	// Resolve target ped (may be nullptr if player is not streamed in yet)
	CPed* pPed = GetGamePed(playerId);

	switch (actionId) {
	case CJ_ACTION_SET_CLOTHES: {
		uint8_t slot = 0;
		std::string texture;
		std::string model;
		uint8_t bRebuild = 1;

		if (!bs.Read(slot) || slot >= CJ_SLOT_COUNT)
			return false;
		if (!ReadPacketString(bs, texture))
			return false;
		if (!ReadPacketString(bs, model))
			return false;
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		bool isRemove = (texture.empty() || texture == "none" || texture == "0");
		uint32_t texHash = isRemove ? 0 : CKeyGen::GetUppercaseKey(texture.c_str());
		uint32_t mdlHash = (isRemove || model.empty() || model == "none" || model == "0") ? 0 : CKeyGen::GetUppercaseKey(model.c_str());

		ClientLog(LogLevel::Debug, std::format("CJ_ACTION_SET_CLOTHES: playerId={}, slot={}, tex='{}', mdl='{}', rebuild={}, pPed={:p}", playerId, slot, texture, model, bRebuild, static_cast<void*>(pPed)));

		CJManager::CacheClothes(playerId, slot, texHash, mdlHash);

		if (pPed) {
			CJManager::SetClothes(pPed, slot, texture, model, bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_REMOVE_CLOTHES: {
		uint8_t slot = 0;
		uint8_t bRebuild = 1;

		if (!bs.Read(slot) || slot >= CJ_SLOT_COUNT)
			return false;
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		CJManager::CacheClothes(playerId, slot, 0, 0);

		if (pPed) {
			CJManager::RemoveClothes(pPed, slot, bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_SET_BODY_STATS: {
		float fat = 0.0f;
		float muscle = 0.0f;
		uint8_t bRebuild = 1;

		if (!bs.Read(fat) || !bs.Read(muscle))
			return false;
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		CJManager::CacheBodyStats(playerId, fat, muscle);

		if (pPed) {
			CJManager::SetBodyStats(pPed, fat, muscle, bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_RESET_CLOTHES: {
		uint8_t toDefault = 1;
		uint8_t bRebuild = 1;

		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(toDefault);
		}
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		ClientLog(LogLevel::Debug, std::format("CJ_ACTION_RESET_CLOTHES: playerId={}, toDefault={}, rebuild={}, pPed={:p}", playerId, toDefault, bRebuild, static_cast<void*>(pPed)));

		CJManager::CacheReset(playerId, toDefault != 0);

		if (pPed) {
			CJManager::ResetClothes(pPed, toDefault != 0, bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_REBUILD: {
		if (pPed) {
			CJManager::RebuildCJ(pPed);
		}
		break;
	}

	case CJ_ACTION_SET_FULL_OUTFIT: {
		float fat = 0.0f;
		float muscle = 0.0f;
		uint8_t itemCount = 0;

		if (!bs.Read(fat) || !bs.Read(muscle) || !bs.Read(itemCount))
			return false;
		if (itemCount > CJ_SLOT_COUNT)
			return false;

		// Reset cached state to empty first so no lingering items from prior outfit remain
		CJManager::CacheReset(playerId, false);
		CJManager::CacheBodyStats(playerId, fat, muscle);

		std::vector<CJSkinItem> items;
		items.reserve(itemCount);

		for (uint8_t i = 0; i < itemCount; ++i) {
			CJSkinItem item;
			if (!bs.Read(item.slot) || item.slot >= CJ_SLOT_COUNT)
				return false;
			if (!ReadPacketString(bs, item.textureName))
				return false;
			if (!ReadPacketString(bs, item.modelName))
				return false;

			bool isRemove = (item.textureName.empty() || item.textureName == "none" || item.textureName == "0");
			item.textureHash = isRemove ? 0 : CKeyGen::GetUppercaseKey(item.textureName.c_str());
			item.modelHash = (isRemove || item.modelName.empty() || item.modelName == "none" || item.modelName == "0") ? 0 : CKeyGen::GetUppercaseKey(item.modelName.c_str());

			CJManager::CacheClothes(playerId, item.slot, item.textureHash, item.modelHash);
			items.push_back(std::move(item));
		}

		if (pPed) {
			CJManager::ResetClothes(pPed, false, false);
			for (const auto& item : items) {
				CJManager::SetClothes(pPed, item.slot, item.textureName, item.modelName, false);
			}
			CJManager::SetBodyStats(pPed, fat, muscle, false);
			CJManager::RebuildCJ(pPed);
		}
		break;
	}

	case CJ_ACTION_SET_CLOTHES_HASH: {
		uint8_t slot = 0;
		uint32_t textureHash = 0;
		uint32_t modelHash = 0;
		uint8_t bRebuild = 1;

		if (!bs.Read(slot) || slot >= CJ_SLOT_COUNT)
			return false;
		if (!bs.Read(textureHash) || !bs.Read(modelHash))
			return false;
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		CJManager::CacheClothes(playerId, slot, textureHash, modelHash);

		if (pPed) {
			CJManager::SetClothesHash(pPed, slot, textureHash, modelHash, bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_SET_TATTOO: {
		uint8_t tattooSlot = 0;
		std::string texture;
		uint8_t bRebuild = 1;

		if (!bs.Read(tattooSlot))
			return false;
		if (!ReadPacketString(bs, texture))
			return false;
		if (bs.GetNumberOfUnreadBits() >= 8) {
			bs.Read(bRebuild);
		}

		// Slot mapping: 0..8 maps to 4..12, or absolute 4..12 accepted
		if (tattooSlot <= 8) {
			tattooSlot += CJ_SLOT_TATTOO_LOWER_LEFT;
		} else if (tattooSlot < CJ_SLOT_TATTOO_LOWER_LEFT || tattooSlot > CJ_SLOT_TATTOO_LOWER_BACK) {
			return false;
		}

		bool isRemove = (texture.empty() || texture == "none" || texture == "0");
		uint32_t texHash = isRemove ? 0 : CKeyGen::GetUppercaseKey(texture.c_str());
		CJManager::CacheClothes(playerId, tattooSlot, texHash, 0);

		if (pPed) {
			CJManager::SetClothes(pPed, tattooSlot, texture, "", bRebuild != 0);
		}
		break;
	}

	case CJ_ACTION_CLEAR_CACHE: {
		CJManager::RemoveCachedState(playerId);
		break;
	}

	case CJ_ACTION_HANDSHAKE_PING: {
		uint32_t challenge = 0;
		if (bs.GetNumberOfUnreadBits() >= 32) {
			bs.Read(challenge);
		}
		SendHandshakePong(challenge);
		break;
	}

	case CJ_ACTION_HANDSHAKE_ACK: {
		bHandshakeConfirmed = true;
		s_handshakeRetryCount = 0;
		ClientLog(LogLevel::Info, "Handshake ACK received from server, communication channel established!");
		break;
	}

    case EXTENDEDGAME_ACTION_SET_AIRCRAFT_HEIGHT_LIMIT: {
		float limit = 800.0f;
		if (bs.Read(limit)) {
			if (limit != s_lastLimit) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_AIRCRAFT_HEIGHT_LIMIT: limit={:.1f}", limit));
				s_lastLimit = limit;
                GameExtensions::SetAircraftHeightLimit(limit);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_JETPACK_HEIGHT_LIMIT: {
		float limit = 100.0f;
		if (bs.Read(limit)) {
			if (limit != s_lastJetpackLimit) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_JETPACK_HEIGHT_LIMIT: limit={:.1f}", limit));
				s_lastJetpackLimit = limit;
                GameExtensions::SetJetpackHeightLimit(limit);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF: {
		uint8_t knockState = BIKE_KNOCK_OFF_DEFAULT;
		if (bs.Read(knockState)) {
			if (knockState != s_lastKnockState) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF: playerId={}, knockState={}", playerId, knockState));
				s_lastKnockState = knockState;
                GameExtensions::SetPlayerKnockedOffBikeState(playerId, knockState);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_FIRE_PROOF: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastFireProof) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_FIRE_PROOF: playerId={}, enable={}", playerId, enable));
				s_lastFireProof = enable;
                GameExtensions::SetPlayerFireProof(playerId, enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_INFINITE_SPRINT: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastInfiniteSprint) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_INFINITE_SPRINT: enable={}", enable));
				s_lastInfiniteSprint = enable;
                GameExtensions::TogglePlayerInfiniteSprint(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_SUN: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastSun) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_SUN: enable={}", enable));
				s_lastSun = enable;
                GameExtensions::TogglePlayerSun(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_MOON: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastMoon) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_MOON: enable={}", enable));
				s_lastMoon = enable;
                GameExtensions::TogglePlayerMoon(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_STARS: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastStars) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_STARS: enable={}", enable));
				s_lastStars = enable;
                GameExtensions::TogglePlayerStars(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_LOW_CLOUDS: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastLowClouds) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_LOW_CLOUDS: enable={}", enable));
				s_lastLowClouds = enable;
                GameExtensions::TogglePlayerLowClouds(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_FLUFFY_CLOUDS: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastFluffyClouds) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_FLUFFY_CLOUDS: enable={}", enable));
				s_lastFluffyClouds = enable;
                GameExtensions::TogglePlayerFluffyClouds(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_RAINBOW: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastRainbow) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_RAINBOW: enable={}", enable));
				s_lastRainbow = enable;
                GameExtensions::TogglePlayerRainbow(enable != 0);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_HUD_COMPONENTS: {
		uint32_t hudComponents = HUD_COMPONENT_ALL;
		if (bs.Read(hudComponents)) {
			if (hudComponents != lasthudComponents) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_HUD_COMPONENTS: components=0x{:08X}", hudComponents));
				lasthudComponents = hudComponents;
			}
            GameExtensions::TogglePlayerHUDComponents(hudComponents);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_HUD_COMPONENTS_COLOUR: {
		uint32_t hudComponents = 0;
		uint32_t intColour = 0;
		uint32_t extra = 0;
		if (bs.Read(hudComponents) && bs.Read(intColour)) {
			bs.Read(extra);
			GameExtensions::SetPlayerHUDComponentsColour(hudComponents, intColour, extra);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_FLASH_WANTED_LEVEL: {
		uint8_t count = 1;
		uint32_t intervalMs = 500;
		uint32_t flashColor = 0x808080FF;
		uint8_t starMask = WANTED_STAR_MASK_ALL;
		uint8_t flags = WANTED_FLASH_FLAG_NONE;
		if (bs.Read(count)) {
			if (bs.GetNumberOfUnreadBits() >= 32) {
				bs.Read(intervalMs);
			}
			if (bs.GetNumberOfUnreadBits() >= 32) {
				bs.Read(flashColor);
			}
			if (bs.GetNumberOfUnreadBits() >= 8) {
				bs.Read(starMask);
			}
			if (bs.GetNumberOfUnreadBits() >= 8) {
				bs.Read(flags);
			}
			GameExtensions::FlashWantedLevel(count, intervalMs, flashColor, starMask, flags);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_CONFIG: {
		uint8_t enabled = 1, clockSource = 1, inactivePolicy = 0, rtl = 1, bursts = 1, preds = 1, showZero = 0;
		int8_t inactiveEdge = 1;
		uint32_t inactiveColor = 0, inactiveDrop = 0;
		if (bs.Read(enabled) && bs.Read(clockSource) && bs.Read(inactivePolicy) && bs.Read(inactiveColor) && bs.Read(inactiveDrop) && bs.Read(inactiveEdge) && bs.Read(rtl) && bs.Read(bursts) && bs.Read(preds) && bs.Read(showZero)) {
			WantedStarFX::WantedLvlManager::Instance().ConfigureRuntime(
				enabled != 0,
				static_cast<WantedStarFX::ClockSource>(std::clamp<int>(clockSource, 0, 1)),
				static_cast<WantedStarFX::InactiveStarPolicy>(std::clamp<int>(inactivePolicy, 0, 2)),
				WantedStarFX::RGBA::FromHex(inactiveColor),
				WantedStarFX::RGBA::FromHex(inactiveDrop),
				inactiveEdge,
				rtl != 0, bursts != 0, preds != 0, showZero != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_SET_OVERRIDE: {
		uint8_t target = WANTED_FX_TARGET_GLOBAL;
		uint32_t ttlMs = 0;
		WantedStarFX::StarStyle style {};
		if (bs.Read(target) && bs.Read(ttlMs) && ReadWantedStarStyle(bs, style)) {
			auto& fx = WantedStarFX::WantedLvlManager::Instance();
			if (target == WANTED_FX_TARGET_GLOBAL) {
				fx.SetManualOverride(style, ttlMs);
			} else if (target == WANTED_FX_TARGET_ALL_PER_STAR) {
				for (std::size_t i = 0; i < MAX_WANTED_STAR_SLOTS; ++i) {
					fx.SetPerStarOverride(i, style, ttlMs);
				}
			} else if (target < MAX_WANTED_STAR_SLOTS) {
				fx.SetPerStarOverride(target, style, ttlMs);
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_CLEAR_OVERRIDE: {
		uint8_t target = WANTED_FX_TARGET_ALL_AND_BURST;
		if (bs.Read(target)) {
			auto& fx = WantedStarFX::WantedLvlManager::Instance();
			if (target == WANTED_FX_TARGET_GLOBAL)
				fx.ClearManualOverride();
			else if (target == WANTED_FX_TARGET_ALL_PER_STAR)
				fx.ClearAllPerStarOverrides();
			else if (target == WANTED_FX_TARGET_ALL_AND_BURST)
				fx.ClearAllTransientState();
			else if (target < MAX_WANTED_STAR_SLOTS)
				fx.ClearPerStarOverride(target);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_TRIGGER_BURST: {
		uint8_t burstType = 0;
		uint32_t durationMs = 0;
		if (bs.Read(burstType)) {
			bs.Read(durationMs);
			WantedStarFX::WantedLvlManager::Instance().TriggerBurst(
				static_cast<WantedStarFX::BurstEventType>(burstType),
				durationMs > 0 ? std::optional<std::uint32_t>(durationMs) : std::nullopt);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_SET_TIER_STYLE: {
		uint8_t tier = 0;
		WantedStarFX::StarStyle style {};
		if (bs.Read(tier) && ReadWantedStarStyle(bs, style) && tier < static_cast<uint8_t>(WantedStarFX::EscalationTier::Count)) {
			WantedStarFX::WantedLvlManager::Instance().SetTierStyle(
				static_cast<WantedStarFX::EscalationTier>(tier), style);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_WANTED_FX_GET_SNAPSHOT: {
		uint16_t requestId = 0;
		if (!bs.Read(requestId))
			break;

		const auto snap = WantedStarFX::WantedLvlManager::Instance().GetLastSnapshot();
		const uint8_t flags = (snap.miamiVice ? 1u : 0u) | (snap.swat ? 2u : 0u) | (snap.fbi ? 4u : 0u) | (snap.army ? 8u : 0u) | (snap.detoursActive ? 16u : 0u);

		RakNet::BitStream reply;
		reply.Write(static_cast<uint8_t>(EXTENDEDGAME_PACKET_ID));
		reply.Write(static_cast<uint16_t>(CJ_LOCAL_PLAYER_ID));
		reply.Write(static_cast<uint8_t>(EXTENDEDGAME_ACTION_WANTED_FX_SNAPSHOT_RESP));
		reply.Write(requestId);
		reply.Write(static_cast<uint8_t>(snap.installed ? 1 : 0));
		reply.Write(static_cast<uint8_t>(snap.enabled ? 1 : 0));
		reply.Write(snap.maxStars);
		reply.Write(static_cast<int32_t>(snap.wantedLevel));
		reply.Write(static_cast<int32_t>(snap.numHelis));
		reply.Write(flags);
		reply.Write(static_cast<uint8_t>(snap.tier));
		reply.Write(static_cast<uint8_t>(snap.activeBurst));
		reply.Write(static_cast<uint16_t>(GameExtensions::GetWantedLevelFlashingMask()));
		// Send using the same call already used at the end of EXTENDEDGAME_ACTION_PBAR_GET:
		rakhook::send(&reply, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
		break;
	}

	case EXTENDEDGAME_ACTION_SET_WATER_LEVEL: {
		float level = 0.0f;
		uint8_t waterParts = 0;
		if (bs.Read(level) && bs.Read(waterParts)) {
			if ((waterParts & ~0x07) != 0 || !GameExtensions::SetWaterLevel(level, (waterParts & 0x01) != 0, (waterParts & 0x02) != 0, (waterParts & 0x04) != 0)) {
				ClientLog(LogLevel::Warning, std::format("Rejected invalid water level: {:.3f}", level));
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_WATER_WAVE_HEIGHT: {
		float height = 0.0f;
		if (bs.Read(height)) {
			if (!GameExtensions::SetWaterWaveHeight(height)) {
				ClientLog(LogLevel::Warning, std::format("Rejected invalid water wave height: {:.3f}", height));
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_WATER_LEVEL: {
		if (!GameExtensions::ResetWaterLevel()) {
			ClientLog(LogLevel::Warning, "Could not reset water level before water data initialization");
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION: {
		uint16_t textDrawId = 0;
		uint8_t isPlayerTextDraw = 0;
		float angle = 0.0f;
		float pivotX = -1.0f;
		float pivotY = -1.0f;
		float spinSpeed = 0.0f;
		if (bs.Read(textDrawId) && bs.Read(isPlayerTextDraw) && bs.Read(angle) && bs.Read(pivotX) && bs.Read(pivotY) && bs.Read(spinSpeed)) {
			uint16_t slot = isPlayerTextDraw ? static_cast<uint16_t>(2048 + textDrawId) : textDrawId;
			TextDrawRotation::Set(slot, angle, pivotX, pivotY, spinSpeed);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION: id={}, isPlayer={}, angle={:.1f}, pivot=({:.1f}, {:.1f}), spin={:.1f}", textDrawId, isPlayerTextDraw, angle, pivotX, pivotY, spinSpeed));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION: {
		uint16_t textDrawId = 0;
		uint8_t isPlayerTextDraw = 0;
		if (bs.Read(textDrawId) && bs.Read(isPlayerTextDraw)) {
			uint16_t slot = isPlayerTextDraw ? static_cast<uint16_t>(2048 + textDrawId) : textDrawId;
			TextDrawRotation::Reset(slot);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION: id={}, isPlayer={}", textDrawId, isPlayerTextDraw));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_CREATE: {
		uint8_t barId = 0;
		uint8_t barVisible = 0;
		uint8_t flags = 0;
		ClientProgressBars::BarConfig config;
		if (!(bs.Read(barId)
				&& bs.Read(config.x)
				&& bs.Read(config.y)
				&& bs.Read(config.width)
				&& bs.Read(config.height)
				&& bs.Read(config.value)
				&& bs.Read(config.maxValue)
				&& bs.Read(config.minValue)
				&& bs.Read(config.direction)
				&& bs.Read(config.fillColor)
				&& bs.Read(config.backgroundColor)
				&& bs.Read(config.borderColor)
				&& bs.Read(config.borderSize)
				&& bs.Read(barVisible)
				&& bs.Read(flags))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar create packet");
			break;
		}
		if (bs.GetNumberOfUnreadBits() > 0) {
			if (bs.GetNumberOfUnreadBits() < 8 || !ReadPacketString(bs, config.label, 63)) {
				ClientLog(LogLevel::Warning, "Malformed client progress bar label string in CREATE packet");
				break;
			}
		}
		config.visible = barVisible != 0;
		config.flags = flags;
		if (barVisible > 1 || !ClientProgressBars::Create(barId, config)) {
			ClientLog(LogLevel::Warning, std::format("Rejected invalid client progress bar create: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_VALUE: {
		uint8_t barId = 0;
		float value = 0.0f;
		std::string label;
		if (!(bs.Read(barId) && bs.Read(value) && ReadPacketString(bs, label, 63))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar value packet");
			break;
		}
		if (!ClientProgressBars::SetValue(barId, value)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar value update: id={}, value={:.3f}", barId, value));
			break;
		}
		if (!label.empty()) {
			ClientProgressBars::SetLabelText(barId, label);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_SHOW: {
		uint8_t barId = 0;
		uint8_t visible = 0;
		if (!(bs.Read(barId) && bs.Read(visible))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar visibility packet");
			break;
		}
		if (visible > 1 || !ClientProgressBars::SetVisible(barId, visible != 0)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar visibility update: id={}, visible={}", barId, visible));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_DELETE: {
		uint8_t barId = 0;
		if (bs.Read(barId) && !ClientProgressBars::Destroy(barId)) {
			ClientLog(LogLevel::Warning, std::format("Could not destroy client progress bar: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_LABEL: {
		uint8_t barId = 0;
		uint32_t color = 0xFFFFFFFF;
		float scale = 0.0f;
		uint8_t align = 0;
		std::string label;
		if (!(bs.Read(barId) && bs.Read(color) && bs.Read(scale) && bs.Read(align) && ReadPacketString(bs, label, 63))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar label packet");
			break;
		}
		if (!ClientProgressBars::SetLabel(barId, label, color, scale, align)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar label update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_GET: {
		uint8_t barId = 0;
		if (!bs.Read(barId)) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar style request packet");
			break;
		}
		ClientProgressBars::BarConfig cfg {};
		float displayValue = 0.0f;
		const bool valid = ClientProgressBars::GetConfig(barId, cfg, &displayValue);

		RakNet::BitStream reply;
		reply.Write(static_cast<uint8_t>(EXTENDEDGAME_PACKET_ID));
		reply.Write(static_cast<uint16_t>(CJ_LOCAL_PLAYER_ID));
		reply.Write(static_cast<uint8_t>(EXTENDEDGAME_ACTION_PBAR_RESP));
		reply.Write(barId);
		reply.Write(static_cast<uint8_t>(valid ? 1 : 0));
		reply.Write(static_cast<uint8_t>(cfg.visible ? 1 : 0));
		reply.Write(cfg.direction);
		reply.Write(cfg.fillColor);
		reply.Write(cfg.fillColorEnd);
		reply.Write(cfg.backgroundColor);
		reply.Write(cfg.borderColor);
		reply.Write(cfg.borderSize);
		reply.Write(cfg.flags);
		reply.Write(cfg.labelColor);
		reply.Write(cfg.labelScale);
		reply.Write(cfg.labelAlign);
		reply.Write(cfg.x);
		reply.Write(cfg.y);
		reply.Write(cfg.width);
		reply.Write(cfg.height);
		reply.Write(cfg.value);
		reply.Write(displayValue);
		reply.Write(cfg.maxValue);
		reply.Write(cfg.minValue);
		reply.Write(cfg.radialThickness);
		reply.Write(cfg.radialStartAngle);
		reply.Write(static_cast<uint8_t>(cfg.radialClockwise ? 1 : 0));
		reply.Write(cfg.autoFillRate);
		reply.Write(static_cast<uint8_t>(cfg.autoFillLoop ? 1 : 0));
		reply.Write(cfg.blinkInterval);
		reply.Write(cfg.blinkThreshold);
		const uint8_t labelLen = static_cast<uint8_t>(std::min<size_t>(cfg.label.size(), 63));
		reply.Write(labelLen);
		if (labelLen > 0) {
			reply.Write(cfg.label.data(), labelLen);
		}
		rakhook::send(&reply, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_LSTYLE: {
		uint8_t barId = 0;
		uint32_t color = 0xFFFFFFFF;
		float scale = 0.0f;
		uint8_t align = 0;
		if (!(bs.Read(barId) && bs.Read(color) && bs.Read(scale) && bs.Read(align))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar label style packet");
			break;
		}
		if (!ClientProgressBars::SetLabelStyle(barId, color, scale, align)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar label style update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_GRAD: {
		uint8_t barId = 0;
		uint8_t enable = 0;
		uint32_t startColor = 0;
		uint32_t endColor = 0;
		if (!(bs.Read(barId) && bs.Read(enable) && bs.Read(startColor) && bs.Read(endColor))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar gradient packet");
			break;
		}
		if (enable > 1 || !ClientProgressBars::SetGradient(barId, enable != 0, startColor, endColor)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar gradient update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_RADIAL: {
		uint8_t barId = 0;
		uint8_t enable = 0;
		uint8_t clockwise = 1;
		float thickness = 0.0f;
		float startAngle = -90.0f;
		if (!(bs.Read(barId) && bs.Read(enable) && bs.Read(clockwise) && bs.Read(thickness) && bs.Read(startAngle))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar radial packet");
			break;
		}
		if (enable > 1 || clockwise > 1 || !ClientProgressBars::SetRadial(barId, enable != 0, clockwise != 0, thickness, startAngle)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar radial update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_AUTO: {
		uint8_t barId = 0;
		uint8_t enable = 0;
		uint8_t loop = 0;
		float ratePerSec = 0.0f;
		if (!(bs.Read(barId) && bs.Read(enable) && bs.Read(loop) && bs.Read(ratePerSec))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar autofill packet");
			break;
		}
		if (enable > 1 || loop > 1 || !ClientProgressBars::SetAutoFill(barId, enable != 0, loop != 0, ratePerSec)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar autofill update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_BLINK: {
		uint8_t barId = 0;
		uint8_t enable = 0;
		float intervalSec = 0.5f;
		float threshold = -1.0f;
		if (!(bs.Read(barId) && bs.Read(enable) && bs.Read(intervalSec) && bs.Read(threshold))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar blink packet");
			break;
		}
		if (enable > 1 || !ClientProgressBars::SetBlink(barId, enable != 0, intervalSec, threshold)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar blink update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_POS: {
		uint8_t barId = 0;
		float x = 0.0f;
		float y = 0.0f;
		float width = 0.0f;
		float height = 0.0f;
		if (!(bs.Read(barId) && bs.Read(x) && bs.Read(y) && bs.Read(width) && bs.Read(height))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar position packet");
			break;
		}
		if (!ClientProgressBars::SetPosition(barId, x, y, width, height)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar position update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PBAR_STYLE: {
		uint8_t barId = 0;
		uint8_t direction = 0;
		uint32_t fillColor = 0;
		uint32_t bgColor = 0;
		uint32_t borderColor = 0;
		float borderSize = 1.0f;
		uint8_t flags = 0;
		if (!(bs.Read(barId) && bs.Read(direction) && bs.Read(fillColor) && bs.Read(bgColor)
				&& bs.Read(borderColor) && bs.Read(borderSize) && bs.Read(flags))) {
			ClientLog(LogLevel::Warning, "Malformed client progress bar style packet");
			break;
		}
		if (!ClientProgressBars::SetStyle(barId, direction, fillColor, bgColor, borderColor, borderSize, flags)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client progress bar style update: id={}", barId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM: {
		uint8_t flags = 0;
		float volume = 100.0f;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 50.0f;
		std::string url;
		if (bs.Read(flags) && bs.Read(volume) && bs.Read(x) && bs.Read(y) && bs.Read(z)
			&& bs.Read(distance) && ReadPacketString(bs, url, 255)) {
			if ((flags & ~0x03) != 0
				|| !ClientAudioStreams::Play(url, volume, (flags & 0x01) != 0, (flags & 0x02) != 0, x, y, z, distance)) {
				ClientLog(LogLevel::Warning, "Rejected invalid client audio stream request");
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM: {
		if (!ClientAudioStreams::Stop()) {
			ClientLog(LogLevel::Warning, "Could not queue client audio stream stop");
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM: {
		uint8_t pause = 0;
		if (bs.Read(pause) && (pause > 1 || !ClientAudioStreams::Pause(pause != 0))) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio pause state: {}", pause));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME: {
		float volume = 0.0f;
		if (bs.Read(volume) && !ClientAudioStreams::SetVolume(volume)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio volume: {:.2f}", volume));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION: {
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 0.0f;
		if (bs.Read(x) && bs.Read(y) && bs.Read(z) && bs.Read(distance)
			&& !ClientAudioStreams::SetPosition(x, y, z, distance)) {
			ClientLog(LogLevel::Warning, "Rejected invalid client audio position");
		}
		break;
	}

	case EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION: {
		if (!ClientAudioStreams::RemovePosition()) {
			ClientLog(LogLevel::Warning, "Could not queue client audio position reset");
		}
		break;
	}
	case EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM_EX: {
		uint8_t streamId = 0;
		uint8_t flags = 0;
		float volume = 100.0f;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 50.0f;
		std::string url;
		if (bs.Read(streamId) && bs.Read(flags) && bs.Read(volume) && bs.Read(x) && bs.Read(y) && bs.Read(z)
			&& bs.Read(distance) && ReadPacketString(bs, url, 255)) {
			if ((flags & ~0x03) != 0
				|| !ClientAudioStreams::Play(streamId, url, volume, (flags & 0x01) != 0, (flags & 0x02) != 0, x, y, z, distance)) {
				ClientLog(LogLevel::Warning, std::format("Rejected invalid client audio stream request (slot={})", streamId));
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM_EX: {
		uint8_t streamId = 0;
		if (bs.Read(streamId) && !ClientAudioStreams::Stop(streamId)) {
			ClientLog(LogLevel::Warning, std::format("Could not queue client audio stream stop (slot={})", streamId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM_EX: {
		uint8_t streamId = 0;
		uint8_t pause = 0;
		if (bs.Read(streamId) && bs.Read(pause) && (pause > 1 || !ClientAudioStreams::Pause(streamId, pause != 0))) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio pause state (slot={}, pause={})", streamId, pause));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME_EX: {
		uint8_t streamId = 0;
		float volume = 0.0f;
		if (bs.Read(streamId) && bs.Read(volume) && !ClientAudioStreams::SetVolume(streamId, volume)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio volume (slot={}, volume={:.2f})", streamId, volume));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION_EX: {
		uint8_t streamId = 0;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 0.0f;
		if (bs.Read(streamId) && bs.Read(x) && bs.Read(y) && bs.Read(z) && bs.Read(distance)
			&& !ClientAudioStreams::SetPosition(streamId, x, y, z, distance)) {
			ClientLog(LogLevel::Warning, std::format("Rejected invalid client audio position (slot={})", streamId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION_EX: {
		uint8_t streamId = 0;
		if (bs.Read(streamId) && !ClientAudioStreams::RemovePosition(streamId)) {
			ClientLog(LogLevel::Warning, std::format("Could not queue client audio position reset (slot={})", streamId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SEEK_CLIENT_AUDIO_STREAM: {
		uint8_t streamId = 0;
		float seconds = 0.0f;
		if (bs.Read(streamId) && bs.Read(seconds) && !ClientAudioStreams::Seek(streamId, seconds)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio seek (slot={}, seconds={:.2f})", streamId, seconds));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_QUEUE_CLIENT_AUDIO_STREAM: {
		uint8_t streamId = 0;
		std::string url;
		if (bs.Read(streamId) && ReadPacketString(bs, url, 255) && !ClientAudioStreams::Queue(streamId, url)) {
			ClientLog(LogLevel::Warning, std::format("Rejected client audio queue item (slot={})", streamId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_CLEAR_CLIENT_AUDIO_STREAM_QUEUE: {
		uint8_t streamId = 0;
		if (bs.Read(streamId) && !ClientAudioStreams::ClearQueue(streamId)) {
			ClientLog(LogLevel::Warning, std::format("Could not clear client audio queue (slot={})", streamId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_CREATE_WATER_ZONE: {
		uint16_t zoneId = 0;
		float minX = 0.0f;
		float minY = 0.0f;
		float maxX = 0.0f;
		float maxY = 0.0f;
		float level = 0.0f;
		float bottomZ = -100.0f;
		if (bs.Read(zoneId) && bs.Read(minX) && bs.Read(minY) && bs.Read(maxX) && bs.Read(maxY) && bs.Read(level) && bs.Read(bottomZ)) {
			WaterZones::Create(zoneId, minX, minY, maxX, maxY, level, bottomZ);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_CREATE_WATER_ZONE: id={}, bounds=[{:.1f}, {:.1f} to {:.1f}, {:.1f}], level={:.2f}, bottom={:.2f}", zoneId, minX, minY, maxX, maxY, level, bottomZ));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_WATER_ZONE_LEVEL: {
		uint16_t zoneId = 0;
		float level = 0.0f;
		if (bs.Read(zoneId) && bs.Read(level)) {
			WaterZones::SetLevel(zoneId, level);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_WATER_ZONE_LEVEL: id={}, level={:.2f}", zoneId, level));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_WATER_ZONE_COORDS: {
		uint16_t zoneId = 0;
		float minX = 0.0f;
		float minY = 0.0f;
		float maxX = 0.0f;
		float maxY = 0.0f;
		float level = 0.0f;
		float bottomZ = -100.0f;
		if (bs.Read(zoneId) && bs.Read(minX) && bs.Read(minY) && bs.Read(maxX) && bs.Read(maxY) && bs.Read(level) && bs.Read(bottomZ)) {
			WaterZones::SetCoords(zoneId, minX, minY, maxX, maxY, level, bottomZ);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_WATER_ZONE_COORDS: id={}, bounds=[{:.1f}, {:.1f} to {:.1f}, {:.1f}], level={:.2f}", zoneId, minX, minY, maxX, maxY, level));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_DESTROY_WATER_ZONE: {
		uint16_t zoneId = 0;
		if (bs.Read(zoneId)) {
			WaterZones::Destroy(zoneId);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_DESTROY_WATER_ZONE: id={}", zoneId));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_JETPACK_OFFSET: {
		float posX = 0.0f, posY = 0.0f, posZ = 0.0f;
		float rotAngle = 90.0f, rotAxisX = 0.0f, rotAxisY = 1.0f, rotAxisZ = 0.0f;
		if (bs.Read(posX) && bs.Read(posY) && bs.Read(posZ) && bs.Read(rotAngle) && bs.Read(rotAxisX) && bs.Read(rotAxisY) && bs.Read(rotAxisZ)) {
			if (posX != lastJetpackPosX || posY != lastJetpackPosY || posZ != lastJetpackPosZ || rotAngle != lastJetpackRotAngle || rotAxisX != lastJetpackRotAxisX || rotAxisY != lastJetpackRotAxisY || rotAxisZ != lastJetpackRotAxisZ) {
                GameExtensions::SetJetpackOffset(posX, posY, posZ);
                GameExtensions::SetJetpackRotation(rotAngle, rotAxisX, rotAxisY, rotAxisZ);
                ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_JETPACK_OFFSET: pos=({:.3f}, {:.3f}, {:.3f}), rot=({:.1f} deg, axis: {:.1f}, {:.1f}, {:.1f})", posX, posY, posZ, rotAngle, rotAxisX, rotAxisY, rotAxisZ));
				lastJetpackPosX = posX;
				lastJetpackPosY = posY;
				lastJetpackPosZ = posZ;
				lastJetpackRotAngle = rotAngle;
				lastJetpackRotAxisX = rotAxisX;
				lastJetpackRotAxisY = rotAxisY;
				lastJetpackRotAxisZ = rotAxisZ;
			}
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_JETPACK_OFFSET: {
		GameExtensions::ResetJetpackOffset();
		ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_RESET_JETPACK_OFFSET received");
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_NIGHT_VISION: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastNightVision) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_NIGHT_VISION: enable={}", enable));
				s_lastNightVision = enable;
			}
			GameExtensions::ToggleNightVision(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_THERMAL_VISION: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastThermalVision) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_THERMAL_VISION: enable={}", enable));
				s_lastThermalVision = enable;
			}
			GameExtensions::ToggleThermalVision(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_NO_RELOAD: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastNoReload) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_NO_RELOAD: enable={}", enable));
				s_lastNoReload = enable;
			}
			GameExtensions::SetNoReload(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_SWITCH_RELOAD: {
		uint8_t enable = 1;
		if (bs.Read(enable)) {
			if (enable != s_lastSwitchReload) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_SWITCH_RELOAD: enable={}", enable));
				s_lastSwitchReload = enable;
			}
			GameExtensions::ToggleSwitchReload(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_QUICK_RELOAD: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastQuickReload) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_QUICK_RELOAD: enable={}", enable));
				s_lastQuickReload = enable;
			}
			GameExtensions::ToggleQuickReload(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_INFINITE_OXYGEN: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastInfiniteOxygen) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_INFINITE_OXYGEN: enable={}", enable));
				s_lastInfiniteOxygen = enable;
			}
			GameExtensions::ToggleInfiniteOxygen(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_PLAYER_PED_ANIMS: {
		uint16_t targetId = 0;
		uint8_t mode = 0;
		if (bs.Read(targetId) && bs.Read(mode)) {
			if (targetId != s_lastTargetId || mode != s_lastMode) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_PLAYER_PED_ANIMS: targetId={}, mode={}", targetId, mode));
				s_lastTargetId = targetId;
				s_lastMode = mode;
			}
			GameExtensions::SetPlayerPedAnims(targetId, mode);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_CURSOR: {
		uint8_t enable = 0;
		if (bs.Read(enable)) {
			if (enable != s_lastCursor) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_CURSOR: enable={}", enable));
				s_lastCursor = enable;
			}
			GameExtensions::TogglePlayerCursor(enable != 0);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_PLANE_RADAR_COLOR: {
		uint32_t color = 0xFFFFFFFF;
		if (bs.Read(color)) {
			if (color != s_lastPlaneRadarColor) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_PLANE_RADAR_COLOR: color=0x{:08X}", color));
				s_lastPlaneRadarColor = color;
			}
			GameExtensions::SetPlaneRadarColor(color);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_SUN_COLOR: {
		uint32_t core = 0xFFFFFFFF, corona = 0xFFFFFFFF;
		if (bs.Read(core) && bs.Read(corona)) {
			if (core != s_lastSunCore || corona != s_lastSunCorona) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_SUN_COLOR: core=0x{:08X}, corona=0x{:08X}", core, corona));
				s_lastSunCore = core;
				s_lastSunCorona = corona;
				s_lastResetSun = false;
			}
			GameExtensions::SetSunColor(core, corona);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_SUN_COLOR: {
		if (!s_lastResetSun) {
			ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_RESET_SUN_COLOR");
			s_lastResetSun = true;
			s_lastSunCore = 0xFFFFFFFF;
			s_lastSunCorona = 0xFFFFFFFF;
		}
		GameExtensions::ResetSunColor();
		break;
	}

	case EXTENDEDGAME_ACTION_SET_MOON_COLOR: {
		uint32_t color = 0xFFFFFFFF;
		if (bs.Read(color)) {
			if (color != s_lastMoonColor) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_MOON_COLOR: color=0x{:08X}", color));
				s_lastMoonColor = color;
				s_lastResetMoon = false;
			}
			GameExtensions::SetMoonColor(color);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_MOON_COLOR: {
		if (!s_lastResetMoon) {
			ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_RESET_MOON_COLOR");
			s_lastResetMoon = true;
			s_lastMoonColor = 0xFFFFFFFF;
		}
		GameExtensions::ResetMoonColor();
		break;
	}

	case EXTENDEDGAME_ACTION_TOGGLE_VEHICLE_BLUR: {
		uint8_t enable = 0;
		uint8_t intensity = 36;
		if (bs.Read(enable)) {
			bs.Read(intensity);
			if (enable != s_lastVehicleBlurEnable || intensity != s_lastVehicleBlurIntensity) {
				ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_TOGGLE_VEHICLE_BLUR: enable={}, intensity={}", enable, intensity));
				s_lastVehicleBlurEnable = enable;
				s_lastVehicleBlurIntensity = intensity;
			}
			GameExtensions::ToggleVehicleBlur(enable != 0, intensity);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_GPS_SET_DESTINATION: {
		float x = 0.0f, y = 0.0f, z = 0.0f;
		uint8_t flags = GPS_NAV_FLAG_ALL;
		if (bs.Read(x) && bs.Read(y) && bs.Read(z)) {
            if (x != lastGPSX || y != lastGPSY || z != lastGPSZ) {
                bs.Read(flags);
                ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_GPS_SET_DESTINATION: target=({:.1f}, {:.1f}, {:.1f}), flags=0x{:02X}", x, y, z, flags));
				lastGPSX = x;
				lastGPSY = y;
				lastGPSZ = z;
			}
            GPSManager::Instance().SetDestination(CVector(x, y, z), flags);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_GPS_CANCEL: {
		GPSManager::Instance().CancelDestination();
		ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_GPS_CANCEL received");
		break;
	}

	case EXTENDEDGAME_ACTION_SET_ROAD_CHECK: {
		uint8_t enable = 1;
		uint8_t autoWarn = 1;
		uint32_t warnInterval = 3000;
		if (bs.Read(enable)) {
			bs.Read(autoWarn);
			bs.Read(warnInterval);
			if (!RoadsManager::Instance().QueueConfigure(enable != 0, autoWarn != 0, warnInterval)) {
				ClientLog(LogLevel::Warning, "RoadsManager: pending-operation queue is full; dropped road configuration update.");
			}
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_ROAD_CHECK: enable={}, autoWarn={}, interval={}ms", enable, autoWarn, warnInterval));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_REGISTER_ROAD_OBJECT: {
		uint32_t objectId = 0;
		uint16_t modelId = 0;
		float x = 0.0f, y = 0.0f, z = 0.0f;
		float rx = 0.0f, ry = 0.0f, rz = 0.0f;
		uint8_t leftLanes = 1, rightLanes = 1;
		float width = 8.0f;
		if (bs.Read(objectId) && bs.Read(modelId) && bs.Read(x) && bs.Read(y) && bs.Read(z) && bs.Read(rx) && bs.Read(ry) && bs.Read(rz)) {
			bs.Read(leftLanes);
			bs.Read(rightLanes);
			bs.Read(width);
			if (!RoadsManager::Instance().QueueRegisterCustomRoadObject(
					objectId, modelId, CVector(x, y, z), CVector(rx, ry, rz), leftLanes, rightLanes, width)) {
				ClientLog(LogLevel::Warning, "RoadsManager: rejected or dropped custom road object update.");
			}
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_REGISTER_ROAD_OBJECT: objId={}, modelId={}, pos=({:.1f}, {:.1f}, {:.1f})", objectId, modelId, x, y, z));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_REGISTER_ROAD_SEGMENT: {
		float sx = 0.0f, sy = 0.0f, sz = 0.0f;
		float ex = 0.0f, ey = 0.0f, ez = 0.0f;
		uint8_t leftLanes = 1, rightLanes = 1;
		float laneWidth = 4.0f;
		if (bs.Read(sx) && bs.Read(sy) && bs.Read(sz) && bs.Read(ex) && bs.Read(ey) && bs.Read(ez)) {
			bs.Read(leftLanes);
			bs.Read(rightLanes);
			bs.Read(laneWidth);
			if (!RoadsManager::Instance().QueueRegisterCustomRoadSegment(
					CVector(sx, sy, sz), CVector(ex, ey, ez), leftLanes, rightLanes, laneWidth)) {
				ClientLog(LogLevel::Warning, "RoadsManager: rejected or dropped custom road segment update.");
			}
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_REGISTER_ROAD_SEGMENT: start=({:.1f}, {:.1f}, {:.1f}), end=({:.1f}, {:.1f}, {:.1f})", sx, sy, sz, ex, ey, ez));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_CLEAR_CUSTOM_ROADS: {
		if (!RoadsManager::Instance().QueueClearCustomRoads()) {
			ClientLog(LogLevel::Warning, "RoadsManager: pending-operation queue is full; dropped clear-custom-roads request.");
		}
		ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_CLEAR_CUSTOM_ROADS received");
		break;
	}

	case EXTENDEDGAME_ACTION_SET_TRAFFIC_LIGHT: {
		uint8_t direction = TRAFFIC_LIGHT_DIR_ALL;
		uint8_t state = TRAFFIC_LIGHT_AUTO;

		if (bs.Read(direction) && bs.Read(state)) {
			GameExtensions::SetTrafficLightState(direction, state);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_TRAFFIC_LIGHT: direction={}, state={}", direction, state));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_SET_TRAFFIC_MOVEMENT: {
		uint8_t direction = TRAFFIC_LIGHT_DIR_ALL;
		uint8_t allowed = 0;

		if (bs.Read(direction) && bs.Read(allowed)) {
			GameExtensions::SetTrafficMovementAllowed(direction, allowed != 0);
			ClientLog(LogLevel::Info, std::format("EXTENDEDGAME_ACTION_SET_TRAFFIC_MOVEMENT: direction={}, allowed={}", direction, allowed));
		}
		break;
	}

	case EXTENDEDGAME_ACTION_RESET_TRAFFIC_LIGHTS: {
		GameExtensions::ResetTrafficLights();
		ClientLog(LogLevel::Info, "EXTENDEDGAME_ACTION_RESET_TRAFFIC_LIGHTS received");
		break;
	}

	case EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_REQ: {
		uint16_t requestId = 0;
		uint8_t direction = TRAFFIC_LIGHT_DIR_ALL;
		if (bs.Read(requestId) && bs.Read(direction)) {
			const uint8_t state = GameExtensions::GetTrafficLightState(direction);
			const uint8_t valid = (state != TRAFFIC_LIGHT_UNKNOWN) ? 1 : 0;
			const uint8_t movementAllowed = (state == TRAFFIC_LIGHT_GREEN) ? 1 : 0;
			const uint8_t isOverridden = GameExtensions::IsTrafficLightOverridden(direction) ? 1 : 0;

			SendTrafficLightStateResponse(requestId, direction, state, movementAllowed, isOverridden, valid);
		}
		break;
	}

	case EXTENDEDGAME_ACTION_QUERY_TRAFFIC_REQ: {
		float lookahead = 12.0f;
		bs.Read(lookahead);

		CPed* pPlayer = FindPlayerPed();
		if (pPlayer) {
			CVehicle* pVeh = FindPlayerVehicle(-1, false);
			TrafficQueryResult tRes;
			if (pVeh) {
				tRes = RoadsManager::Instance().QueryVehicleTraffic(pVeh, lookahead);
			} else {
				tRes = RoadsManager::Instance().QueryTraffic(pPlayer->GetPosition(), pPlayer->GetHeading() * (180.0f / 3.14159265f), lookahead);
			}

			SendTrafficQueryResponse(tRes.status, tRes.lane.side, tRes.lane.laneIndex, tRes.lane.totalLanesOnSide,
				tRes.lane.currentLateralDeviation, tRes.steering.targetPos.x, tRes.steering.targetPos.y, tRes.steering.targetPos.z,
				tRes.raycast.inclineDeg, tRes.isCustomRoad, tRes.customRoadObjectId,
				tRes.trafficLightDir,
				tRes.trafficLightState,
				tRes.movementAllowed ? 1 : 0,
				tRes.hasTrafficLight ? 1 : 0);
		}
		break;
	}

	default:
		break;
	}

	return false;
}

bool OnReceiveRpc(unsigned char& id, RakNet::BitStream* bs)
{
	if (!bHooked)
		return true;

	if (id == RPC_InitGame) {
		ClientLog(LogLevel::Info, "Received RPC_InitGame (139), session initializing; sending handshake pong...");
		bHandshakeConfirmed = false;
		s_handshakeRetryCount = 0;
		s_lastAuthRetryTick = GetTickCount();
		CJManager::ClearAllCachedStates();
		GameExtensions::ClearAllStates();
		ClientAudioStreams::StopAll();
		ClientProgressBars::ClearAll();
		TextDrawRotation::ClearAllStates();
		WaterZones::ClearAllStates();
		GameExtensions::EnsureJetpackLoaded();
		SendHandshakePong(0);
		return true;
	}

	if (id == RPC_GameModeRestart) {
		ClientLog(LogLevel::Info, "Received RPC_GameModeRestart (142), session resetting; sending handshake pong...");
		bHandshakeConfirmed = false;
		s_handshakeRetryCount = 0;
		s_lastAuthRetryTick = GetTickCount();
		CJManager::ClearAllCachedStates();
		GameExtensions::ClearAllStates();
		ClientAudioStreams::StopAll();
		ClientProgressBars::ClearAll();
		TextDrawRotation::ClearAllStates();
		WaterZones::ClearAllStates();
		GameExtensions::EnsureJetpackLoaded();
		SendHandshakePong(0);
		return true;
	}

	// When a remote player quits, clean up allocated player data and remove cached skin state
	if ((id == RPC_WorldPlayerRemove || id == 163) && bs) {
		int readOffset = bs->GetReadOffset();
		uint16_t playerId = 0;
		if (bs->Read(playerId)) {
			CPed* pPed = GetGamePed(playerId);
			if (pPed) {
				CJManager::FreeCustomPedPlayerData(pPed);
			}
			CJManager::RemoveCachedState(playerId);
		}
		bs->SetReadOffset(readOffset);
	}
	return true;
}

bool OnSendRpc(int& id, RakNet::BitStream* bs, PacketPriority& priority, PacketReliability& reliability, char& ord_channel, bool& sh_timestamp)
{
	if (!bHooked)
		return true;

	if (id == RPC_RequestClass || id == RPC_RequestSpawn) {
		if (!bHandshakeConfirmed && rakhook::orig && rakhook::orig->IsConnected()) {
			ClientLog(LogLevel::Info, std::format("RPC {} sent, announcing presence with Handshake Pong...", id));
			SendHandshakePong(0);
		}
	}
	return true;
}

void RequestPlayerSync(uint16_t targetPlayerId)
{
	if (!bHooked || !rakhook::initialized)
		return;

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint8_t actionId = CJ_ACTION_REQUEST_SYNC;

	bs.Write(packetId);
	bs.Write(targetPlayerId);
	bs.Write(actionId);

	rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
}

void SendHandshakePong(uint32_t challenge)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig)
		return;

	if (!rakhook::orig->IsConnected()) {
		ClientLog(LogLevel::Info, "SendHandshakePong skipped: rakclient is not connected to server yet");
		return;
	}

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	uint8_t actionId = CJ_ACTION_HANDSHAKE_PONG;
	uint32_t magic = EXTENDEDGAME_HANDSHAKE_MAGIC;
	uint16_t version = EXTENDEDGAME_PLUGIN_VERSION;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(actionId);
	bs.Write(magic);
	bs.Write(version);
	bs.Write(challenge);

	bool bSuccess = rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
	ClientLog(LogLevel::Info, std::format("SendHandshakePong: packet sent (challenge=0x{:X}, version=0x{:X}, success={})", challenge, version, bSuccess ? "true" : "false"));
}

bool SendPauseMenuEvent(uint8_t eventType, uint8_t fromPage, uint8_t toPage)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig)
		return false;
	if (!rakhook::orig->IsConnected())
		return false;

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	uint8_t actionId = EXTENDEDGAME_ACTION_PAUSE_MENU_EVENT;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(actionId);
	bs.Write(eventType);
	bs.Write(fromPage);
	bs.Write(toPage);

	bool bSuccess = rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
	ClientLog(LogLevel::Debug, std::format("SendPauseMenuEvent: type={}, from={}, to={}, success={}", eventType, fromPage, toPage, bSuccess));
	return bSuccess;
}

bool SendRoadStatusEvent(uint8_t status, int32_t closestNodeId, float distanceToRoad, float roadAngle, float vehicleAngle)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig || !rakhook::orig->IsConnected())
		return false;

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	uint8_t actionId = EXTENDEDGAME_ACTION_ROAD_STATUS_EVENT;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(actionId);
	bs.Write(status);
	bs.Write(closestNodeId);
	bs.Write(distanceToRoad);
	bs.Write(roadAngle);
	bs.Write(vehicleAngle);

	bool bSuccess = rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
	ClientLog(LogLevel::Debug, std::format("SendRoadStatusEvent: status={}, closestNode={}, dist={:.1f}, roadAng={:.1f}, vehAng={:.1f}, success={}", status, closestNodeId, distanceToRoad, roadAngle, vehicleAngle, bSuccess));
	return bSuccess;
}

bool SendGPSEvent(uint8_t eventType, float remainingDistance)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig || !rakhook::orig->IsConnected())
		return false;

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	uint8_t actionId = EXTENDEDGAME_ACTION_GPS_EVENT;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(actionId);
	bs.Write(eventType);
	bs.Write(remainingDistance);

	bool bSuccess = rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
	ClientLog(LogLevel::Debug, std::format("SendGPSEvent: type={}, remainingDist={:.1f}, success={}", eventType, remainingDistance, bSuccess));
	return bSuccess;
}

bool SendTrafficQueryResponse(uint8_t status, int8_t side, uint8_t laneIndex, uint8_t totalLanes,
	float lateralDeviation, float targetX, float targetY, float targetZ, float inclineDeg,
	bool isCustomRoad, uint32_t customObjectId,
	uint8_t trafficLightDir,
	uint8_t trafficLightState,
	uint8_t movementAllowed,
	uint8_t hasTrafficLight)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig || !rakhook::orig->IsConnected())
		return false;

	RakNet::BitStream bs;
	uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	uint8_t actionId = EXTENDEDGAME_ACTION_QUERY_TRAFFIC_RESP;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(actionId);
	bs.Write(status);
	bs.Write(side);
	bs.Write(laneIndex);
	bs.Write(totalLanes);
	bs.Write(lateralDeviation);
	bs.Write(targetX);
	bs.Write(targetY);
	bs.Write(targetZ);
	bs.Write(inclineDeg);
	bs.Write(static_cast<uint8_t>(isCustomRoad ? 1 : 0));
	bs.Write(customObjectId);
	bs.Write(trafficLightDir);
	bs.Write(trafficLightState);
	bs.Write(movementAllowed);
	bs.Write(hasTrafficLight);

	bool bSuccess = rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
	return bSuccess;
}

bool SendTrafficLightStateResponse(uint16_t requestId, uint8_t direction, uint8_t state,
	uint8_t movementAllowed, uint8_t isOverridden, uint8_t valid)
{
	if (!bHooked || !rakhook::initialized || !rakhook::orig || !rakhook::orig->IsConnected())
		return false;

	RakNet::BitStream bs;
	const uint8_t packetId = EXTENDEDGAME_PACKET_ID;
	const uint16_t targetId = CJ_LOCAL_PLAYER_ID;
	const uint8_t action = EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_RESP;

	bs.Write(packetId);
	bs.Write(targetId);
	bs.Write(action);
	bs.Write(requestId);
	bs.Write(direction);
	bs.Write(state);
	bs.Write(movementAllowed);
	bs.Write(isOverridden);
	bs.Write(valid);

	return rakhook::send(&bs, HIGH_PRIORITY, RELIABLE_ORDERED, 0);
}

void Process()
{
	if (!bHooked || !rakhook::initialized)
		return;

	if (!bHandshakeConfirmed && rakhook::orig && rakhook::orig->IsConnected()) {
		uint32_t now = GetTickCount();
		if (now - s_lastAuthRetryTick >= 2500) {
			s_lastAuthRetryTick = now;
			if (s_handshakeRetryCount < 6) {
				s_handshakeRetryCount++;
				ClientLog(LogLevel::Debug, std::format("Process(): Retrying Handshake Pong to server (attempt {}/6, awaiting confirmation)...", s_handshakeRetryCount));
				SendHandshakePong(0);
			}
		}
	}
}

bool Initialize()
{
	if (bHooked)
		return true;

	rakhook::on_receive_packet += OnReceivePacket;
	rakhook::on_receive_rpc += OnReceiveRpc;
	rakhook::on_send_rpc += OnSendRpc;
	bHooked = true;

	ClientLog(LogLevel::Info, "PacketHandler::Initialize: hooks registered");

	// If connected to a server already, announce ASI presence immediately
	if (rakhook::orig && rakhook::orig->IsConnected()) {
		SendHandshakePong(0);
	}
	return true;
}

void Shutdown()
{
	bHooked = false;
	bHandshakeConfirmed = false;
	ClientLog(LogLevel::Info, "PacketHandler::Shutdown: unhooked");
}

}
