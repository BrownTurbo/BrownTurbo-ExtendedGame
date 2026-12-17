#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Custom RakNet packet identifier
constexpr uint8_t EXTENDEDGAME_PACKET_ID = 252;

// Protocol Magic & Version (v0.0.1 Alpha)
constexpr uint32_t EXTENDEDGAME_HANDSHAKE_MAGIC = 0x42544547; // 'BTEG' (BrownTurbo ExtendedGame)
constexpr uint16_t EXTENDEDGAME_PLUGIN_VERSION = 0x0001; // v0.0.1 (Alpha)

// Common SA-MP RPC Identifiers
constexpr uint16_t RPC_WorldPlayerAdd = 137;
constexpr uint16_t RPC_WorldPlayerRemove = 138;
constexpr uint16_t RPC_InitGame = 139;
constexpr uint16_t RPC_GameModeRestart = 142;
constexpr uint16_t RPC_ServerQuit = 166;
constexpr uint16_t RPC_Spawn = 52;
constexpr uint16_t RPC_ServerCommand = 50;
constexpr uint16_t RPC_RequestClass = 128;
constexpr uint16_t RPC_RequestSpawn = 129;

// Special Player ID for Local Player
constexpr uint16_t CJ_LOCAL_PLAYER_ID = 0xFFFF;

// Actions that can be sent in Packet 252
enum eExtendedGameAction : uint8_t {
	// Actions 1..13: Singleplayer CJ Skin & Clothing
	CJ_ACTION_SET_CLOTHES = 1, // Set clothes/tattoo in a slot by string names
	CJ_ACTION_REMOVE_CLOTHES = 2, // Remove clothes/tattoo from a slot
	CJ_ACTION_SET_BODY_STATS = 3, // Set fat and muscle stats (0.0 to 1000.0)
	CJ_ACTION_RESET_CLOTHES = 4, // Reset to default CJ clothes or empty
	CJ_ACTION_REBUILD = 5, // Force rebuild player model
	CJ_ACTION_SET_FULL_OUTFIT = 6, // Set all clothes items and body stats in one packet
	CJ_ACTION_SET_CLOTHES_HASH = 7, // Set clothes/tattoo by CRC32 hash keys
	CJ_ACTION_SET_TATTOO = 8, // Set a tattoo in one of the tattoo slots
	CJ_ACTION_CLEAR_CACHE = 9, // Clear cached skin state on client
	CJ_ACTION_REQUEST_SYNC = 10, // Client requests full outfit for a target player from server
	CJ_ACTION_HANDSHAKE_PING = 11, // Server pings client to check if ASI plugin is installed
	CJ_ACTION_HANDSHAKE_PONG = 12, // Client responds confirming plugin is installed & version
	CJ_ACTION_HANDSHAKE_ACK = 13, // Server acknowledges handshake; confirms communication channel active

	// Actions 20..25: Parity Gameplay & Environment Controls
	EXTENDEDGAME_ACTION_SET_AIRCRAFT_HEIGHT_LIMIT = 20, // float heightLimit
	EXTENDEDGAME_ACTION_SET_JETPACK_HEIGHT_LIMIT = 21, // float heightLimit
	EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF = 22, // uint8_t knockState (0=default, 1=never, 2=always)
	EXTENDEDGAME_ACTION_SET_FIRE_PROOF = 23, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_SET_INFINITE_SPRINT = 24, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_SET_SUN = 25, // uint8_t enable (0 or 1)
	// Actions 26 and 27 are reserved.

	// Actions 28..32: Sky & Environmental Toggles
	EXTENDEDGAME_ACTION_TOGGLE_MOON = 28, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_STARS = 29, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_LOW_CLOUDS = 30, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_FLUFFY_CLOUDS = 31, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_RAINBOW = 32, // uint8_t enable (0 or 1)

	// Actions 33..37: HUD Components Toggles & Coloring
	EXTENDEDGAME_ACTION_TOGGLE_HUD_COMPONENTS = 33, // uint32_t hudComponents
	EXTENDEDGAME_ACTION_SET_HUD_COMPONENTS_COLOUR = 34, // uint32_t hudComponents, uint32_t intColour[, uint32_t extra]
	EXTENDEDGAME_ACTION_SET_WATER_LEVEL = 35, // float level, uint8 flags (non-sea, sea, outside)
	EXTENDEDGAME_ACTION_SET_WATER_WAVE_HEIGHT = 36, // float intensity percent (-1.0 or 0.0 to 100.0)
	EXTENDEDGAME_ACTION_RESET_WATER_LEVEL = 37, // no payload

	// Actions 38..39: TextDraw Rotation & Spin
	EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION = 38, // uint16_t textDrawId, uint8_t isPlayerTextDraw, float angle, float pivotX, float pivotY, float spinSpeed
	EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION = 39, // uint16_t textDrawId, uint8_t isPlayerTextDraw

	// Actions 40..43: Custom Water Zones
	EXTENDEDGAME_ACTION_CREATE_WATER_ZONE = 40, // uint16_t zoneId, float minX, float minY, float maxX, float maxY, float level, float bottomZ
	EXTENDEDGAME_ACTION_SET_WATER_ZONE_LEVEL = 41, // uint16_t zoneId, float level
	EXTENDEDGAME_ACTION_SET_WATER_ZONE_COORDS = 42, // uint16_t zoneId, float minX, float minY, float maxX, float maxY, float level, float bottomZ
	EXTENDEDGAME_ACTION_DESTROY_WATER_ZONE = 43, // uint16_t zoneId

	// Actions 44..45: Jetpack Placement & Orientation
	EXTENDEDGAME_ACTION_SET_JETPACK_OFFSET = 44, // float posX, float posY, float posZ, float rotAngle, float rotAxisX, float rotAxisY, float rotAxisZ
	EXTENDEDGAME_ACTION_RESET_JETPACK_OFFSET = 45, // reset to default offset and rotation

	// Actions 46..47: Vision Toggles
	EXTENDEDGAME_ACTION_TOGGLE_NIGHT_VISION = 46, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_THERMAL_VISION = 47, // uint8_t enable (0 or 1)

	// Actions 48..50: Weapon Reload Mechanics
	EXTENDEDGAME_ACTION_SET_NO_RELOAD = 48, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_SWITCH_RELOAD = 49, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_TOGGLE_QUICK_RELOAD = 50, // uint8_t enable (0 or 1)

	// Actions 51..53: Physics & Movement
	EXTENDEDGAME_ACTION_TOGGLE_INFINITE_OXYGEN = 51, // uint8_t enable (0 or 1)
	EXTENDEDGAME_ACTION_SET_PLAYER_PED_ANIMS = 52, // uint16_t playerId, uint8_t mode (0=default, 1=ped, 2=player)
	EXTENDEDGAME_ACTION_TOGGLE_CURSOR = 53, // uint8_t enable (0 or 1)

	// Action 54: Plane Radar Altimeter Color (Hexadecimal RGBA)
	EXTENDEDGAME_ACTION_SET_PLANE_RADAR_COLOR = 54, // uint32_t color (0xRRGGBBAA)

	// Action 55: Pause Menu Event (Client -> Server)
	EXTENDEDGAME_ACTION_PAUSE_MENU_EVENT = 55, // uint8_t eventType (1=open, 2=close, 3=submenu), uint8_t fromPage, uint8_t toPage

	// Actions 56..57: Sun Color Settings (Hexadecimal RGBA)
	EXTENDEDGAME_ACTION_SET_SUN_COLOR = 56, // uint32_t coreColor, uint32_t coronaColor
	EXTENDEDGAME_ACTION_RESET_SUN_COLOR = 57, // no payload

	// Actions 58..59: Moon Color Settings (Hexadecimal RGBA)
	EXTENDEDGAME_ACTION_SET_MOON_COLOR = 58, // uint32_t color (0xRRGGBBAA)
	EXTENDEDGAME_ACTION_RESET_MOON_COLOR = 59, // no payload

	// Action 60: Vehicle Speed Blur Motion Toggle
	EXTENDEDGAME_ACTION_TOGGLE_VEHICLE_BLUR = 60, // uint8_t enable (0 or 1), uint8_t intensity (default 36)

	// Actions 61..65: Traffic Roads Tracing & GPS Navigation
	EXTENDEDGAME_ACTION_GPS_SET_DESTINATION = 61, // float x, float y, float z, uint8_t flags
	EXTENDEDGAME_ACTION_GPS_CANCEL = 62, // no payload
	EXTENDEDGAME_ACTION_SET_ROAD_CHECK = 63, // uint8_t enable (0 or 1), uint8_t autoWarn (0 or 1), uint32_t warnIntervalMs
	EXTENDEDGAME_ACTION_ROAD_STATUS_EVENT = 64, // (Client -> Server) uint8_t status, int32_t closestNodeId, float distanceToRoad, float roadAngle, float vehicleAngle
	EXTENDEDGAME_ACTION_GPS_EVENT = 65, // (Client -> Server) uint8_t eventType, float remainingDistance

	// Actions 66..70: Custom Roads & Traffic Tracing System
	EXTENDEDGAME_ACTION_REGISTER_ROAD_OBJECT = 66, // uint32_t objectId, uint16_t modelId, float x, float y, float z, float rx, float ry, float rz, uint8_t leftLanes, uint8_t rightLanes, float width
	EXTENDEDGAME_ACTION_REGISTER_ROAD_SEGMENT = 67, // float sx, float sy, float sz, float ex, float ey, float ez, uint8_t leftLanes, uint8_t rightLanes, float laneWidth
	EXTENDEDGAME_ACTION_CLEAR_CUSTOM_ROADS = 68, // no payload
	EXTENDEDGAME_ACTION_QUERY_TRAFFIC_REQ = 69, // float lookaheadDist
	EXTENDEDGAME_ACTION_QUERY_TRAFFIC_RESP = 70, // (Client -> Server) detailed traffic query telemetry

	// Actions 71..75: Traffic Lights State Control & Query
	EXTENDEDGAME_ACTION_SET_TRAFFIC_LIGHT = 71, // (Server -> Client) uint8_t direction, uint8_t state
	EXTENDEDGAME_ACTION_SET_TRAFFIC_MOVEMENT = 72, // (Server -> Client) uint8_t direction, uint8_t allowed
	EXTENDEDGAME_ACTION_RESET_TRAFFIC_LIGHTS = 73, // (Server -> Client) no payload
	EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_REQ = 74, // (Server -> Client) uint16_t requestId, uint8_t direction
	EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_RESP = 75, // (Client -> Server) uint16_t requestId, uint8_t dir, uint8_t state, uint8_t allowed, uint8_t overridden, uint8_t valid

	// Actions 76..79: Client-rendered progress bars
	EXTENDEDGAME_ACTION_PBAR_CREATE = 76, // uint8_t id, float x/y/width/height/value/max/min, uint8_t direction, uint32_t fill/background/border colors, float borderSize, uint8_t visible, uint8_t flags, string8 label
	EXTENDEDGAME_ACTION_PBAR_VALUE = 77, // uint8_t id, float value, string8 label
	EXTENDEDGAME_ACTION_PBAR_SHOW = 78, // uint8_t id, uint8_t visible
	EXTENDEDGAME_ACTION_PBAR_DELETE = 79, // uint8_t id

	// Actions 80..85: Client-side direct audio streaming
	EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM = 80, // uint8_t flags, float volume/x/y/z/distance, string8 URL
	EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM = 81, // no payload
	EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM = 82, // uint8_t pause
	EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME = 83, // float volume (0..100)
	EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION = 84, // float x/y/z/distance
	EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION = 85, // no payload
	EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM_EX = 86, // uint8_t streamId, then action 80 payload
	EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM_EX = 87, // uint8_t streamId
	EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM_EX = 88, // uint8_t streamId, uint8_t pause
	EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME_EX = 89, // uint8_t streamId, float volume
	EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION_EX = 90, // uint8_t streamId, float x/y/z/distance
	EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION_EX = 91, // uint8_t streamId
	EXTENDEDGAME_ACTION_SEEK_CLIENT_AUDIO_STREAM = 92, // uint8_t streamId, float seconds
	EXTENDEDGAME_ACTION_QUEUE_CLIENT_AUDIO_STREAM = 93, // uint8_t streamId, string8 URL
	EXTENDEDGAME_ACTION_CLEAR_CLIENT_AUDIO_STREAM_QUEUE = 94, // uint8_t streamId

	// Actions 95..104: Extended client progress bar features, live editor updates & state queries
	EXTENDEDGAME_ACTION_PBAR_LABEL = 95, // uint8_t id, uint32_t color, float scale, uint8_t align, string8 label
	EXTENDEDGAME_ACTION_PBAR_GRAD = 96, // uint8_t id, uint8_t enable, uint32_t startColor, uint32_t endColor
	EXTENDEDGAME_ACTION_PBAR_RADIAL = 97, // uint8_t id, uint8_t enable, uint8_t clockwise, float thickness, float startAngleDeg
	EXTENDEDGAME_ACTION_PBAR_AUTO = 98, // uint8_t id, uint8_t enable, uint8_t loop, float ratePerSecond
	EXTENDEDGAME_ACTION_PBAR_BLINK = 99, // uint8_t id, uint8_t enable, float intervalSeconds, float threshold
	EXTENDEDGAME_ACTION_PBAR_POS = 100, // uint8_t id, float x, float y, float width, float height
	EXTENDEDGAME_ACTION_PBAR_STYLE = 101, // uint8_t id, uint8_t direction, uint32_t fillColor, uint32_t bgColor, uint32_t borderColor, float borderSize, uint8_t flags
	EXTENDEDGAME_ACTION_PBAR_LSTYLE = 102, // uint8_t id, uint32_t color, float scale, uint8_t align
	EXTENDEDGAME_ACTION_PBAR_GET = 103, // (Server -> Client) uint8_t id
	EXTENDEDGAME_ACTION_PBAR_RESP = 104, // (Client -> Server) uint8_t id, uint8_t valid, ...
	EXTENDEDGAME_ACTION_FLASH_WANTED_LEVEL = 105, // uint8_t count, uint32_t intervalMs, uint32_t flashColor[, uint8_t starMask[, uint8_t flags]]

	// Actions 106..112: WantedStarFX extended styling, overrides, bursts & telemetry
	EXTENDEDGAME_ACTION_WANTED_FX_CONFIG = 106,
	EXTENDEDGAME_ACTION_WANTED_FX_SET_OVERRIDE = 107,
	EXTENDEDGAME_ACTION_WANTED_FX_CLEAR_OVERRIDE = 108,
	EXTENDEDGAME_ACTION_WANTED_FX_TRIGGER_BURST = 109,
	EXTENDEDGAME_ACTION_WANTED_FX_SET_TIER_STYLE = 110,
	EXTENDEDGAME_ACTION_WANTED_FX_GET_SNAPSHOT = 111,
	EXTENDEDGAME_ACTION_WANTED_FX_SNAPSHOT_RESP = 112,
};

constexpr uint8_t MAX_WANTED_STARS = 6;
constexpr uint8_t WANTED_STAR_ALL = 0;
constexpr uint8_t WANTED_STAR_1 = 1;
constexpr uint8_t WANTED_STAR_2 = 2;
constexpr uint8_t WANTED_STAR_3 = 3;
constexpr uint8_t WANTED_STAR_4 = 4;
constexpr uint8_t WANTED_STAR_5 = 5;
constexpr uint8_t WANTED_STAR_6 = 6;
constexpr uint8_t WANTED_STAR_INACTIVE = 7;

// Wanted Level Star Bitmasks (for per-star flashing; bit 0 = star 1 / rightmost, bit 5 = star 6 / leftmost)
constexpr uint8_t WANTED_STAR_MASK_NONE = 0x00;
constexpr uint8_t WANTED_STAR_MASK_1 = (1U << 0);
constexpr uint8_t WANTED_STAR_MASK_2 = (1U << 1);
constexpr uint8_t WANTED_STAR_MASK_3 = (1U << 2);
constexpr uint8_t WANTED_STAR_MASK_4 = (1U << 3);
constexpr uint8_t WANTED_STAR_MASK_5 = (1U << 4);
constexpr uint8_t WANTED_STAR_MASK_6 = (1U << 5);
constexpr uint8_t WANTED_STAR_MASK_ALL = 0x3F;

// Wanted Level Flash Flags
constexpr uint8_t WANTED_FLASH_FLAG_NONE = 0x00;
constexpr uint8_t WANTED_FLASH_FLAG_INFINITE = (1U << 0); // Flash continuously until stopped (count ignored)
constexpr uint8_t WANTED_FLASH_FLAG_START_ON = (1U << 1); // Start on normal star color instead of flashColor
constexpr uint8_t WANTED_FLASH_FLAG_INCLUDE_INACTIVE = (1U << 2); // Allow flashing inactive star slots (star > wanted level)

constexpr uint8_t MAX_WANTED_STAR_SLOTS = 16;
constexpr uint8_t WANTED_FX_TARGET_GLOBAL = 0xFF;
constexpr uint8_t WANTED_FX_TARGET_ALL_PER_STAR = 0xFE;
constexpr uint8_t WANTED_FX_TARGET_ALL_AND_BURST = 0xFD;

constexpr uint8_t WANTED_FX_STYLE_FLAG_OVERRIDE_DROP = (1U << 0);
constexpr uint8_t WANTED_FX_STYLE_FLAG_HIDE_OFF_PHASE = (1U << 1);
constexpr uint8_t WANTED_FX_STYLE_FLAG_USE_HSV_BLEND = (1U << 2);
constexpr uint8_t WANTED_FX_STYLE_FLAG_ALLOW_INACTIVE = (1U << 3);

constexpr uint8_t WantedStarToMask(uint8_t star)
{
	if (star == WANTED_STAR_ALL)
		return WANTED_STAR_MASK_ALL;
	if (star >= WANTED_STAR_1 && star <= WANTED_STAR_6)
		return static_cast<uint8_t>(1U << (star - 1));
	return WANTED_STAR_MASK_NONE;
}

// Road Side Status
constexpr uint8_t ROAD_STATUS_INVALID_NODE = 0;
constexpr uint8_t ROAD_STATUS_ON_INTERSECTION = 1;
constexpr uint8_t ROAD_STATUS_NO_CONNECTING_NODE = 2;
constexpr uint8_t ROAD_STATUS_NO_NAVI_FOUND = 3;
constexpr uint8_t ROAD_STATUS_ON_RIGHT_SIDE = 4;
constexpr uint8_t ROAD_STATUS_ON_WRONG_SIDE = 5;
constexpr uint8_t ROAD_STATUS_OFF_ROAD = 6;

// Road Sides
constexpr int8_t ROAD_SIDE_UNKNOWN = 0;
constexpr int8_t ROAD_SIDE_RIGHT = 1;
constexpr int8_t ROAD_SIDE_LEFT = -1;

// Traffic Maneuver Constants
constexpr uint8_t TRAFFIC_MANEUVER_STRAIGHT = 0;
constexpr uint8_t TRAFFIC_MANEUVER_RIGHT_TURN = 1;
constexpr uint8_t TRAFFIC_MANEUVER_LEFT_TURN = 2;
constexpr uint8_t TRAFFIC_MANEUVER_UTURN = 3;

// GTA:SA eTrafficLightsState values
constexpr uint8_t TRAFFIC_LIGHT_GREEN = 0;
constexpr uint8_t TRAFFIC_LIGHT_YELLOW = 1;
constexpr uint8_t TRAFFIC_LIGHT_RED = 2;
constexpr uint8_t TRAFFIC_LIGHT_OFF = 3;
constexpr uint8_t TRAFFIC_LIGHT_UNKNOWN = 254; // Public API/network only: hooks unavailable or invalid direction
constexpr uint8_t TRAFFIC_LIGHT_AUTO = 255; // Clear override; restore native cycle

// GTA:SA eTrafficLightsDirection values, plus the pedestrian extension
constexpr uint8_t TRAFFIC_LIGHT_DIR_ALL = 0; // Apply to NS + WE car cycles
constexpr uint8_t TRAFFIC_LIGHT_DIR_NORTH_SOUTH = 1; // Cars1 cycle
constexpr uint8_t TRAFFIC_LIGHT_DIR_WEST_EAST = 2; // Cars2 cycle
constexpr uint8_t TRAFFIC_LIGHT_DIR_PEDS = 3; // Pedestrian walk signal

// GPS Navigation Flags
constexpr uint8_t GPS_FLAG_RADAR_LINE = 1;
constexpr uint8_t GPS_FLAG_WORLD_MARKER = 2;
constexpr uint8_t GPS_FLAG_AUTO_REROUTE = 4;

// GPS Event Types
constexpr uint8_t GPS_EVENT_DESTINATION_REACHED = 1;
constexpr uint8_t GPS_EVENT_REROUTED = 2;
constexpr uint8_t GPS_EVENT_PATH_NOT_FOUND = 3;

// HUD Components Bitmask
constexpr uint32_t HUD_COMPONENT_AMMO = 1;
constexpr uint32_t HUD_COMPONENT_WEAPONICON = 2;
constexpr uint32_t HUD_COMPONENT_HEALTH = 4;
constexpr uint32_t HUD_COMPONENT_OXYGEN = 8;
constexpr uint32_t HUD_COMPONENT_ARMOUR = 16;
constexpr uint32_t HUD_COMPONENT_RADAR = 32;
constexpr uint32_t HUD_COMPONENT_CROSSHAIR = 64;
constexpr uint32_t HUD_COMPONENT_MONEY = 128;
constexpr uint32_t HUD_COMPONENT_LASERDOT = 256;
constexpr uint32_t HUD_COMPONENT_WANTED = 512;
constexpr uint32_t HUD_COMPONENT_RADIO = 1024;
constexpr uint32_t HUD_COMPONENT_RADIO_TUNING = 2048;
constexpr uint32_t HUD_COMPONENT_CLOCK = 4096;
constexpr uint32_t HUD_COMPONENT_ALL = 0x1FFF; // 8191
constexpr uint32_t HUD_COMPONENT_MONEY_SYMBOL = 8192; // Color-only flag for '$' symbol in money bar

// Pause Menu Event Types
constexpr uint8_t PAUSE_MENU_EVENT_OPEN = 1;
constexpr uint8_t PAUSE_MENU_EVENT_CLOSE = 2;
constexpr uint8_t PAUSE_MENU_EVENT_SUBMENU = 3;

// Pause Menu Pages (FrontEndMenuManager page IDs)
constexpr uint8_t PAUSE_MENU_PAGE_STATS = 0;
constexpr uint8_t PAUSE_MENU_PAGE_START_GAME = 1;
constexpr uint8_t PAUSE_MENU_PAGE_BRIEF = 2;
constexpr uint8_t PAUSE_MENU_PAGE_AUDIO = 3;
constexpr uint8_t PAUSE_MENU_PAGE_DISPLAY = 4;
constexpr uint8_t PAUSE_MENU_PAGE_MAP = 5;
constexpr uint8_t PAUSE_MENU_PAGE_LANGUAGE = 28;
constexpr uint8_t PAUSE_MENU_PAGE_OPTIONS = 33;
constexpr uint8_t PAUSE_MENU_PAGE_QUIT = 35;
constexpr uint8_t PAUSE_MENU_PAGE_CONTROLS = 36;
constexpr uint8_t PAUSE_MENU_PAGE_REDEFINE = 37;
constexpr uint8_t PAUSE_MENU_PAGE_MOUSE = 39;
constexpr uint8_t PAUSE_MENU_PAGE_MAIN = 41;

// Bike Knock Off States (CPed::CantBeKnockedOffBike)
constexpr uint8_t BIKE_KNOCK_OFF_DEFAULT = 0; // Default GTA:SA behavior
constexpr uint8_t BIKE_KNOCK_OFF_NEVER = 1; // Rider never falls off bike
constexpr uint8_t BIKE_KNOCK_OFF_ALWAYS = 2; // Rider always falls off bike on impact

// GTA:SA Clothes Texture Parts (Indices 0 to 18)
enum eCJSkinTextureSlot : uint8_t {
	CJ_SLOT_TORSO = 0, // Shirts, t-shirts, jackets, hoodies, vests
	CJ_SLOT_HEAD = 1, // Haircuts, bald, masks
	CJ_SLOT_LEGS = 2, // Jeans, trackpants, shorts
	CJ_SLOT_SHOES = 3, // Sneakers, boots, sandals
	CJ_SLOT_TATTOO_LOWER_LEFT = 4, // Lower left arm tattoo
	CJ_SLOT_TATTOO_UPPER_LEFT = 5, // Upper left arm tattoo
	CJ_SLOT_TATTOO_UPPER_RIGHT = 6, // Upper right arm tattoo
	CJ_SLOT_TATTOO_LOWER_RIGHT = 7, // Lower right arm tattoo
	CJ_SLOT_TATTOO_BACK_TOP = 8, // Upper back tattoo
	CJ_SLOT_TATTOO_LEFT_CHEST = 9, // Left chest tattoo
	CJ_SLOT_TATTOO_RIGHT_CHEST = 10, // Right chest tattoo
	CJ_SLOT_TATTOO_STOMACH = 11, // Stomach tattoo
	CJ_SLOT_TATTOO_LOWER_BACK = 12, // Lower back tattoo
	CJ_SLOT_NECKLACE = 13, // Chains, necklaces, bandanas
	CJ_SLOT_WATCH = 14, // Watches, bracelets
	CJ_SLOT_GLASSES = 15, // Sunglasses, shades, glasses
	CJ_SLOT_HATS = 16, // Baseball caps, helmets, beanies, berets
	CJ_SLOT_SPECIAL = 17, // Special outfits & suits (cop, valet, gimp, etc.)
	CJ_SLOT_EXTRA = 17, // Alias for special items
	CJ_SLOT_SUIT = 17, // Full-body special outfits & suits (slot 17)
	CJ_SLOT_COUNT = 18
};

// Represents a single clothes/tattoo item
struct CJSkinItem {
	uint8_t slot = 0;
	std::string textureName;
	std::string modelName;
	uint32_t textureHash = 0;
	uint32_t modelHash = 0;
	std::string model;
	std::string texture;
	bool active = false;
};

// Full state of a CJ skin
struct CJSkinState {
	bool hasCustomSkin = false;
	float fat = 0.0f;
	float muscle = 0.0f;
	uint32_t textureKeys[CJ_SLOT_COUNT] = { 0 };
	uint32_t modelKeys[10] = { 0 };
	uint32_t version = 1;
	uint32_t appliedVersion = 0;
	void* lastPed = nullptr;
};

// Complete CJ outfit including all slots and body fat/muscle stats
struct CJSkinOutfit {
	CJSkinItem items[CJ_SLOT_COUNT];
	float fat = 0.0f; // 0.0 to 1000.0 (GTA:SA stat 21)
	float muscle = 0.0f; // 0.0 to 1000.0 (GTA:SA stat 23)
	bool custom = false; // Has this player ever received custom clothes data?
};

// State tracker for a player's CJ outfit
struct CJSyncState {
	uint16_t playerId = 0;
	CJSkinOutfit currentOutfit;
	CJSkinOutfit targetOutfit;
	bool dirty = false;
	uint32_t lastRebuildTime = 0;
};

// Known item definition lookup structure
struct CJItemDef {
	const char* name;
	const char* model;
	const char* texture;
	uint8_t slot;
};

// Static table of standard CJ clothing items
constexpr CJItemDef CJ_ALL_ITEMS[] = {
	// Torso (Slot 0)
	{ "White Tank", "vest", "vest", CJ_SLOT_TORSO },
	{ "Black Tank", "vestblack", "vestblack", CJ_SLOT_TORSO },
	{ "Green Hoody", "hoodya", "hoodyaGreen", CJ_SLOT_TORSO },
	{ "Black Hoody", "hoodya", "hoodyaBlack", CJ_SLOT_TORSO },
	{ "Blue Hoody", "hoodya", "hoodyaBlue", CJ_SLOT_TORSO },
	{ "Brown Shirt", "shirtb", "shirtbBrown", CJ_SLOT_TORSO },
	{ "Checkered Shirt", "shirtb", "shirtbCheck", CJ_SLOT_TORSO },
	{ "Blue Shirt", "shirtb", "shirtbBlue", CJ_SLOT_TORSO },
	{ "Red T-Shirt", "tshirt", "tshirtRed", CJ_SLOT_TORSO },
	{ "Green T-Shirt", "tshirt", "tshirtGreen", CJ_SLOT_TORSO },
	{ "White T-Shirt", "tshirt", "tshirtWhite", CJ_SLOT_TORSO },
	{ "Black T-Shirt", "tshirt", "tshirtBlack", CJ_SLOT_TORSO },
	{ "Leather Jacket", "leather", "leather", CJ_SLOT_TORSO },
	{ "Tuxedo", "suit1", "suit1tr", CJ_SLOT_TORSO },
	{ "Track Top Green", "tracktr", "tracktrGreen", CJ_SLOT_TORSO },
	{ "Track Top Blue", "tracktr", "tracktrBlue", CJ_SLOT_TORSO },
	{ "Sweat Top", "sweat", "sweat", CJ_SLOT_TORSO },
	{ "Denim Jacket", "denim", "denim", CJ_SLOT_TORSO },
	{ "Biker Vest", "biker", "biker", CJ_SLOT_TORSO },
	{ "Hawaiian Shirt", "hawaii", "hawaii", CJ_SLOT_TORSO },
	// Legs (Slot 2)
	{ "Blue Jeans", "jeans", "jeansdenim", CJ_SLOT_LEGS },
	{ "Green Trackpants", "tracktr", "tracktrgrn", CJ_SLOT_LEGS },
	{ "Blue Trackpants", "tracktr", "tracktrblue", CJ_SLOT_LEGS },
	{ "Black Boxers", "boxers", "boxers", CJ_SLOT_LEGS },
	{ "Heart Boxers", "boxers", "boxersheart", CJ_SLOT_LEGS },
	{ "Khaki Pants", "chinos", "chinoskhaki", CJ_SLOT_LEGS },
	{ "Green Shorts", "shorts", "shortsgrn", CJ_SLOT_LEGS },
	{ "Grey Shorts", "shorts", "shortsgrey", CJ_SLOT_LEGS },
	{ "Denim Shorts", "shorts", "shortsdenim", CJ_SLOT_LEGS },
	{ "Beige Pants", "suit1tr", "suit1trbeige", CJ_SLOT_LEGS },
	{ "Black Pants", "suit1tr", "suit1trblk", CJ_SLOT_LEGS },
	{ "Blue Pants", "suit1tr", "suit1trblue", CJ_SLOT_LEGS },
	{ "Camouflage Pants", "camo", "camogrn", CJ_SLOT_LEGS },
	// Shoes (Slot 3)
	{ "Sneakers", "sneaker", "sneakerbincblk", CJ_SLOT_SHOES },
	{ "Blue Sneakers", "sneaker", "sneakerbincblue", CJ_SLOT_SHOES },
	{ "Black Hi-Tops", "bask1", "bask1blk", CJ_SLOT_SHOES },
	{ "White Hi-Tops", "bask1", "bask1wht", CJ_SLOT_SHOES },
	{ "Blue Hi-Tops", "bask1", "bask1blue", CJ_SLOT_SHOES },
	{ "Cowboy Boots", "cowboy", "cowboy", CJ_SLOT_SHOES },
	{ "Biker Boots", "biker", "bikerboot", CJ_SLOT_SHOES },
	{ "Sandals", "sandal", "sandal", CJ_SLOT_SHOES },
	{ "Flip-Flops", "flipflop", "flipflop", CJ_SLOT_SHOES },
	// Head / Hair (Slot 1)
	{ "Bald", "bald", "bald", CJ_SLOT_HEAD },
	{ "Afro", "afro", "afro", CJ_SLOT_HEAD },
	{ "Cornrows", "cornrows", "cornrows", CJ_SLOT_HEAD },
	{ "High Fade", "fade", "fade", CJ_SLOT_HEAD },
	{ "Caesar", "caesar", "caesar", CJ_SLOT_HEAD },
	{ "Wedge", "wedge", "wedge", CJ_SLOT_HEAD },
	{ "Jheri Curl", "jheri", "jheri", CJ_SLOT_HEAD },
	// Hats / Headwear (Slot 16)
	{ "Black Bandana", "bandana", "bandblack", CJ_SLOT_HATS },
	{ "Green Bandana", "bandana", "bandgreen", CJ_SLOT_HATS },
	{ "Blue Bandana", "bandana", "bandblue", CJ_SLOT_HATS },
	{ "Red Bandana", "bandana", "bandred", CJ_SLOT_HATS },
	{ "Green Cap Back", "capback", "capbackgrn", CJ_SLOT_HATS },
	{ "Black Cap Back", "capback", "capbackblk", CJ_SLOT_HATS },
	{ "Green Cap Front", "cap", "capgrn", CJ_SLOT_HATS },
	{ "Black Cap Front", "cap", "capblk", CJ_SLOT_HATS },
	{ "Motorcycle Helmet", "helmet", "helmet", CJ_SLOT_HATS },
	{ "Full-Face Helmet", "moto", "moto", CJ_SLOT_HATS },
	{ "Boxing Helmet", "boxingt", "boxingt", CJ_SLOT_HATS },
	// Glasses (Slot 15)
	{ "Aviator Shades", "glasses01", "glasses01dark", CJ_SLOT_GLASSES },
	{ "Sun Glasses", "glasses02", "glasses02dark", CJ_SLOT_GLASSES },
	{ "Square Glasses", "glasses03", "glasses03dark", CJ_SLOT_GLASSES },
	{ "Eye Patch", "eyepatch", "eyepatch", CJ_SLOT_GLASSES },
	// Watches (Slot 14)
	{ "Gold Watch", "watch", "watchgold", CJ_SLOT_WATCH },
	{ "Silver Watch", "watch", "watchsilver", CJ_SLOT_WATCH },
	// Necklaces (Slot 13)
	{ "Silver Chain", "neck", "necksilver", CJ_SLOT_NECKLACE },
	{ "Gold Chain", "neck", "neckgold", CJ_SLOT_NECKLACE },
	{ "Dog Tags", "neck", "dogtag", CJ_SLOT_NECKLACE },
	// Special Outfits & Suits (Slot 18)
	{ "Gimp Suit", "gimp", "gimp", CJ_SLOT_SUIT },
	{ "Medic Uniform", "medic", "medic", CJ_SLOT_SUIT },
	{ "Police Uniform", "cop", "cop", CJ_SLOT_SUIT },
	{ "Valet Uniform", "valet", "valet", CJ_SLOT_SUIT },
	{ "Croupier Uniform", "croupier", "croupier", CJ_SLOT_SUIT },
	{ "Country Outfit", "country", "country", CJ_SLOT_SUIT },
};

constexpr size_t CJ_ALL_ITEMS_COUNT = sizeof(CJ_ALL_ITEMS) / sizeof(CJ_ALL_ITEMS[0]);

// Find item definition by name
inline const CJItemDef* FindCJItem(const char* name, uint8_t slot = 0xFF)
{
	if (!name)
		return nullptr;
	for (size_t i = 0; i < CJ_ALL_ITEMS_COUNT; ++i) {
		if (slot != 0xFF && CJ_ALL_ITEMS[i].slot != slot)
			continue;
		if (_stricmp(CJ_ALL_ITEMS[i].name, name) == 0 || _stricmp(CJ_ALL_ITEMS[i].texture, name) == 0) {
			return &CJ_ALL_ITEMS[i];
		}
	}
	return nullptr;
}

// Find item definition by hash keys
inline const CJItemDef* FindCJItemByHash(uint32_t modelHash, uint32_t txdHash, uint8_t slot = 0xFF)
{
	for (size_t i = 0; i < CJ_ALL_ITEMS_COUNT; ++i) {
		if (slot != 0xFF && CJ_ALL_ITEMS[i].slot != slot)
			continue;
		if (modelHash != 0 && txdHash != 0) {
			return &CJ_ALL_ITEMS[i];
		}
	}
	return nullptr;
}
