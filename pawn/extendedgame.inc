#if defined _extendedgame_included
    #endinput
#endif
#define _extendedgame_included
#define _extendedgame_included

#if !defined _pawn_raknet_included && !defined PAWNRAKNET_INC_
    #tryinclude <Pawn.RakNet>
#endif

#if !defined _pawn_raknet_included && !defined PAWNRAKNET_INC_
    #error "Please include <Pawn.RakNet as it is a requirement for extendedgame."
#endif

#define EXTGAME:: extg_
// Packet Identification
#define EXTENDEDGAME_PACKET_ID          (252)
#if !defined EXTENDEDGAME_TARGET_LOCAL_PLAYER
    #define EXTENDEDGAME_TARGET_LOCAL_PLAYER (0xFFFF)
#endif
#if !defined CJ_LOCAL_PLAYER_ID
    #define CJ_LOCAL_PLAYER_ID             (0xFFFF)
#endif

// Versioning & Protocol Magic
#define EXTENDEDGAME_HANDSHAKE_MAGIC    (0x42544547) // 'BTEG' (BrownTurbo ExtendedGame)

// Packet Sub-actions
#define CJ_ACTION_SET_CLOTHES           (1)
#define CJ_ACTION_REMOVE_CLOTHES        (2)
#define CJ_ACTION_SET_BODY_STATS        (3)
#define CJ_ACTION_RESET_CLOTHES         (4)
#define CJ_ACTION_REBUILD               (5)
#define CJ_ACTION_SET_FULL_OUTFIT       (6)
#define CJ_ACTION_SET_CLOTHES_HASH      (7)
#define CJ_ACTION_SET_TATTOO            (8)
#define CJ_ACTION_CLEAR_CACHE           (9)
#define CJ_ACTION_REQUEST_SYNC          (10) // Client fallback request for uncached stream-in
#define CJ_ACTION_HANDSHAKE_PING        (11) // Server pings client to verify ASI plugin presence
#define CJ_ACTION_HANDSHAKE_PONG        (12) // Client responds to confirm ASI plugin presence & version
#define CJ_ACTION_HANDSHAKE_ACK         (13) // Server acknowledges handshake; confirms communication channel active

// ExtendedGame Gameplay & Environment Actions
#define EXTENDEDGAME_ACTION_SET_AIRCRAFT_HEIGHT_LIMIT (20)
#define EXTENDEDGAME_ACTION_SET_JETPACK_HEIGHT_LIMIT  (21)
#define EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF        (22)
#define EXTENDEDGAME_ACTION_SET_FIRE_PROOF            (23)
#define EXTENDEDGAME_ACTION_SET_INFINITE_SPRINT (24)
#define EXTENDEDGAME_ACTION_SET_SUN             (25)
// Actions 26 and 27 are reserved.

// ExtendedGame Sky & Environment Controls
#define EXTENDEDGAME_ACTION_TOGGLE_MOON               (28)
#define EXTENDEDGAME_ACTION_TOGGLE_STARS              (29)
#define EXTENDEDGAME_ACTION_TOGGLE_LOW_CLOUDS         (30)
#define EXTENDEDGAME_ACTION_TOGGLE_FLUFFY_CLOUDS      (31)
#define EXTENDEDGAME_ACTION_TOGGLE_RAINBOW            (32)

// ExtendedGame HUD Component Controls
#define EXTENDEDGAME_ACTION_TOGGLE_HUD_COMPONENTS     (33)
#define EXTENDEDGAME_ACTION_SET_HUD_COMPONENTS_COLOUR (34)
#define EXTENDEDGAME_ACTION_SET_WATER_LEVEL           (35)
#define EXTENDEDGAME_ACTION_SET_WATER_WAVE_HEIGHT     (36)
#define EXTENDEDGAME_ACTION_RESET_WATER_LEVEL         (37)

// ExtendedGame TextDraw Rotation Actions
#define EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION     (38)
#define EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION   (39)

// ExtendedGame Custom Water Zones Actions
#define EXTENDEDGAME_ACTION_CREATE_WATER_ZONE         (40)
#define EXTENDEDGAME_ACTION_SET_WATER_ZONE_LEVEL      (41)
#define EXTENDEDGAME_ACTION_SET_WATER_ZONE_COORDS     (42)
#define EXTENDEDGAME_ACTION_DESTROY_WATER_ZONE        (43)

// ExtendedGame Jetpack Placement & Orientation Actions
#define EXTENDEDGAME_ACTION_SET_JETPACK_OFFSET        (44)
#define EXTENDEDGAME_ACTION_RESET_JETPACK_OFFSET      (45)

// ExtendedGame Vision Actions
#define EXTENDEDGAME_ACTION_TOGGLE_NIGHT_VISION       (46)
#define EXTENDEDGAME_ACTION_TOGGLE_THERMAL_VISION     (47)

// ExtendedGame Weapon Reload Actions
#define EXTENDEDGAME_ACTION_SET_NO_RELOAD             (48)
#define EXTENDEDGAME_ACTION_TOGGLE_SWITCH_RELOAD      (49)
#define EXTENDEDGAME_ACTION_TOGGLE_QUICK_RELOAD       (50)

// ExtendedGame Physics & Movement Actions
#define EXTENDEDGAME_ACTION_TOGGLE_INFINITE_OXYGEN    (51)
#define EXTENDEDGAME_ACTION_SET_PLAYER_PED_ANIMS      (52)
#define EXTENDEDGAME_ACTION_TOGGLE_CURSOR             (53)

// ExtendedGame Plane Radar Altimeter Color (Hexadecimal RGBA)
#define EXTENDEDGAME_ACTION_SET_PLANE_RADAR_COLOR     (54)

// ExtendedGame Pause Menu Event (Client -> Server)
#define EXTENDEDGAME_ACTION_PAUSE_MENU_EVENT          (55)

// ExtendedGame Sun Color Actions (Hexadecimal RGBA)
#define EXTENDEDGAME_ACTION_SET_SUN_COLOR             (56)
#define EXTENDEDGAME_ACTION_RESET_SUN_COLOR           (57)

// ExtendedGame Moon Color Actions (Hexadecimal RGBA)
#define EXTENDEDGAME_ACTION_SET_MOON_COLOR            (58)
#define EXTENDEDGAME_ACTION_RESET_MOON_COLOR          (59)

// ExtendedGame Vehicle Speed Blur Motion Action
#define EXTENDEDGAME_ACTION_TOGGLE_VEHICLE_BLUR       (60)

// ExtendedGame Traffic Roads Tracing & GPS Navigation Actions
#define EXTENDEDGAME_ACTION_GPS_SET_DESTINATION       (61)
#define EXTENDEDGAME_ACTION_GPS_CANCEL                (62)
#define EXTENDEDGAME_ACTION_SET_ROAD_CHECK            (63)
#define EXTENDEDGAME_ACTION_ROAD_STATUS_EVENT         (64)
#define EXTENDEDGAME_ACTION_GPS_EVENT                 (65)

// ExtendedGame Custom Roads & Traffic Tracing Actions
#define EXTENDEDGAME_ACTION_REGISTER_ROAD_OBJECT      (66)
#define EXTENDEDGAME_ACTION_REGISTER_ROAD_SEGMENT     (67)
#define EXTENDEDGAME_ACTION_CLEAR_CUSTOM_ROADS        (68)
#define EXTENDEDGAME_ACTION_QUERY_TRAFFIC_REQ         (69)
#define EXTENDEDGAME_ACTION_QUERY_TRAFFIC_RESP        (70)

// ExtendedGame Traffic Light Actions (Actions 71..75)
#define EXTENDEDGAME_ACTION_SET_TRAFFIC_LIGHT         (71)
#define EXTENDEDGAME_ACTION_SET_TRAFFIC_MOVEMENT      (72)
#define EXTENDEDGAME_ACTION_RESET_TRAFFIC_LIGHTS      (73)
#define EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_REQ     (74)
#define EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_RESP    (75)

// Client-rendered progress bars (64 local bar slots per player)
#define EXTENDEDGAME_ACTION_PBAR_CREATE       (76)
#define EXTENDEDGAME_ACTION_PBAR_VALUE   (77)
#define EXTENDEDGAME_ACTION_PBAR_SHOW (78)
#define EXTENDEDGAME_ACTION_PBAR_DELETE     (79)
#define EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM         (80)
#define EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM         (81)
#define EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM        (82)
#define EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME  (83)
#define EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION (84)
#define EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION (85)
#define EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM_EX      (86)
#define EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM_EX      (87)
#define EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM_EX     (88)
#define EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME_EX (89)
#define EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION_EX (90)
#define EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION_EX (91)
#define EXTENDEDGAME_ACTION_SEEK_CLIENT_AUDIO_STREAM         (92)
#define EXTENDEDGAME_ACTION_QUEUE_CLIENT_AUDIO_STREAM        (93)
#define EXTENDEDGAME_ACTION_CLEAR_CLIENT_AUDIO_STREAM_QUEUE  (94)
#define EXTENDEDGAME_ACTION_PBAR_LABEL    (95)
#define EXTENDEDGAME_ACTION_PBAR_GRAD (96)
#define EXTENDEDGAME_ACTION_PBAR_RADIAL   (97)
#define EXTENDEDGAME_ACTION_PBAR_AUTO (98)
#define EXTENDEDGAME_ACTION_PBAR_BLINK    (99)
#define EXTENDEDGAME_ACTION_PBAR_POS      (100)
#define EXTENDEDGAME_ACTION_PBAR_STYLE    (101)
#define EXTENDEDGAME_ACTION_PBAR_LSTYLE (102)
#define EXTENDEDGAME_ACTION_PBAR_GET (103)
#define EXTENDEDGAME_ACTION_PBAR_RESP (104)
#define EXTENDEDGAME_ACTION_FLASH_WANTED_LEVEL (105)
#define EXTENDEDGAME_ACTION_WANTED_FX_CONFIG          (106)
#define EXTENDEDGAME_ACTION_WANTED_FX_SET_OVERRIDE    (107)
#define EXTENDEDGAME_ACTION_WANTED_FX_CLEAR_OVERRIDE  (108)
#define EXTENDEDGAME_ACTION_WANTED_FX_TRIGGER_BURST   (109)
#define EXTENDEDGAME_ACTION_WANTED_FX_SET_TIER_STYLE  (110)
#define EXTENDEDGAME_ACTION_WANTED_FX_GET_SNAPSHOT    (111)
#define EXTENDEDGAME_ACTION_WANTED_FX_SNAPSHOT_RESP   (112)

#define WANTED_FX_WAVEFORM_SOLID            (0)
#define WANTED_FX_WAVEFORM_SQUARE           (1)
#define WANTED_FX_WAVEFORM_SINE             (2)
#define WANTED_FX_WAVEFORM_TRIANGLE         (3)
#define WANTED_FX_WAVEFORM_SAWTOOTH         (4)
#define WANTED_FX_WAVEFORM_DOUBLE_STROBE    (5)
#define WANTED_FX_WAVEFORM_POLICE_SIREN     (6)
#define WANTED_FX_WAVEFORM_RAINBOW_HUE      (7)

#define WANTED_FX_SCOPE_ALL_ACTIVE          (0)
#define WANTED_FX_SCOPE_TOP_STAR_ONLY       (1)
#define WANTED_FX_SCOPE_PER_STAR_WAVE       (2)
#define WANTED_FX_SCOPE_ALTERNATING_EVENODD (3)

#define WANTED_FX_INACTIVE_KEEP_VANILLA     (0)
#define WANTED_FX_INACTIVE_CUSTOM_COLOR     (1)
#define WANTED_FX_INACTIVE_HIDE             (2)

#define WANTED_FX_CLOCK_GAME_TIME_MS        (0)
#define WANTED_FX_CLOCK_REAL_TIME_MS        (1)

#define WANTED_FX_BURST_NONE                (0)
#define WANTED_FX_BURST_LEVEL_INCREASED     (1)
#define WANTED_FX_BURST_LEVEL_DECREASED     (2)
#define WANTED_FX_BURST_LEVEL_CLEARED       (3)
#define WANTED_FX_BURST_CRIME_REPORTED      (4)
#define WANTED_FX_BURST_CHEAT_TRIGGERED     (5)

#define WANTED_FX_TARGET_GLOBAL             (0xFF)
#define WANTED_FX_TARGET_ALL_PER_STAR       (0xFE)
#define WANTED_FX_TARGET_ALL_AND_BURST      (0xFD)

#define WANTED_FX_STYLE_OVERRIDE_DROP       (1 << 0)
#define WANTED_FX_STYLE_HIDE_OFF_PHASE      (1 << 1)
#define WANTED_FX_STYLE_USE_HSV_BLEND       (1 << 2)
#define WANTED_FX_STYLE_ALLOW_INACTIVE      (1 << 3)
#define WANTED_FX_STYLE_DEFAULT_FLAGS       (WANTED_FX_STYLE_OVERRIDE_DROP | WANTED_FX_STYLE_ALLOW_INACTIVE)

#define MAX_CLIENT_AUDIO_STREAM_URL_LENGTH                  (255)
#define MAX_CLIENT_AUDIO_STREAMS                            (16)
#define CLIENT_AUDIO_STREAM_FLAG_LOOP                       (1)
#define CLIENT_AUDIO_STREAM_FLAG_POSITIONAL                 (2)
#define MAX_CLIENT_PROGRESS_BARS                            (64)

// Progress Bar Directions
#define CLIENT_PROGRESS_BAR_DIR_RIGHT                       (0)
#define CLIENT_PROGRESS_BAR_DIR_LEFT                        (1)
#define CLIENT_PROGRESS_BAR_DIR_UP                          (2)
#define CLIENT_PROGRESS_BAR_DIR_DOWN                        (3)
#define CLIENT_PROGRESS_BAR_DIR_RADIAL_CW                   (4)
#define CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW                  (5)

// Progress Bar Label Alignments
#define CLIENT_PROGRESS_BAR_ALIGN_CENTER                    (0)
#define CLIENT_PROGRESS_BAR_ALIGN_LEFT                      (1)
#define CLIENT_PROGRESS_BAR_ALIGN_RIGHT                     (2)

//! @brief Progress bar feature flags
#define CLIENT_PROGRESS_BAR_FLAG_GRADIENT                   (1 << 0)
#define CLIENT_PROGRESS_BAR_FLAG_LABEL                      (1 << 1)
#define CLIENT_PROGRESS_BAR_FLAG_RADIAL                     (1 << 2)
#define CLIENT_PROGRESS_BAR_FLAG_AUTOFILL                   (1 << 3)
#define CLIENT_PROGRESS_BAR_FLAG_BLINK                      (1 << 4)
#define CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE               (1 << 5)
#define CLIENT_PROGRESS_BAR_FLAG_LERP                       (1 << 6)

//! @brief All supported progress bar flags
#define CLIENT_PROGRESS_BAR_FLAGS_SUPPORTED                 (CLIENT_PROGRESS_BAR_FLAG_GRADIENT | CLIENT_PROGRESS_BAR_FLAG_LABEL | CLIENT_PROGRESS_BAR_FLAG_RADIAL | CLIENT_PROGRESS_BAR_FLAG_AUTOFILL | CLIENT_PROGRESS_BAR_FLAG_BLINK | CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE | CLIENT_PROGRESS_BAR_FLAG_LERP)

// Traffic Light Color States (matches GTA:SA eTrafficLightsState)
#define TRAFFIC_LIGHT_GREEN                           (0)
#define TRAFFIC_LIGHT_YELLOW                          (1)
#define TRAFFIC_LIGHT_RED                             (2)
#define TRAFFIC_LIGHT_OFF                             (3)
#define TRAFFIC_LIGHT_UNKNOWN                         (254)
#define TRAFFIC_LIGHT_AUTO                            (255)

// Traffic Light Directions (matches GTA:SA eTrafficLightsDirection + Peds)
// DIR_ALL applies to NS + WE car cycles on setters, and returns NS (Cars1) on getters.
// DIR_PEDS controls the pedestrian walk signal, not ped AI crossing paths.
#define TRAFFIC_LIGHT_DIR_ALL                         (0)
#define TRAFFIC_LIGHT_DIR_NORTH_SOUTH                 (1)
#define TRAFFIC_LIGHT_DIR_WEST_EAST                   (2)
#define TRAFFIC_LIGHT_DIR_PEDS                        (3)

// Road Side Status
#define ROAD_STATUS_INVALID_NODE                      (0)
#define ROAD_STATUS_ON_INTERSECTION                   (1)
#define ROAD_STATUS_NO_CONNECTING_NODE                (2)
#define ROAD_STATUS_NO_NAVI_FOUND                     (3)
#define ROAD_STATUS_ON_RIGHT_SIDE                     (4)
#define ROAD_STATUS_ON_WRONG_SIDE                     (5)
#define ROAD_STATUS_OFF_ROAD                          (6)

// Road Sides
#define ROAD_SIDE_UNKNOWN                             (0)
#define ROAD_SIDE_RIGHT                               (1)
#define ROAD_SIDE_LEFT                                (-1)

// Traffic Maneuver Constants
#define TRAFFIC_MANEUVER_STRAIGHT                     (0)
#define TRAFFIC_MANEUVER_RIGHT_TURN                   (1)
#define TRAFFIC_MANEUVER_LEFT_TURN                    (2)
#define TRAFFIC_MANEUVER_UTURN                        (3)

// GPS Navigation Flags
#define GPS_FLAG_RADAR_LINE                           (1)
#define GPS_FLAG_WORLD_MARKER                         (2)
#define GPS_FLAG_AUTO_REROUTE                         (4)
#define GPS_FLAG_ALL                                  (7)

// GPS Event Types
#define GPS_EVENT_DESTINATION_REACHED                 (1)
#define GPS_EVENT_REROUTED                            (2)
#define GPS_EVENT_PATH_NOT_FOUND                      (3)

#define MAX_WATER_ZONES                               (128)
#define INVALID_WATER_ZONE                            (0xFFFF)

enum E_EXTG_WATER_ZONE {
    bool:wzActive,
    Float:wzMinX,
    Float:wzMinY,
    Float:wzMaxX,
    Float:wzMaxY,
    Float:wzLevel,
    Float:wzBottomZ
};
static stock EXTGAME::GlobalWaterZones[MAX_WATER_ZONES][E_EXTG_WATER_ZONE];
static stock EXTGAME::ActiveWaterZonesCount = 0;

static stock bool:EXTGAME::GlobalWaterLevelSet;
static stock Float:EXTGAME::GlobalWaterLevel;
static stock bool:EXTGAME::GlobalWaterIncludeNonSea = true;
static stock bool:EXTGAME::GlobalWaterIncludeSea = true;
static stock bool:EXTGAME::GlobalWaterIncludeOutside = true;
static stock Float:EXTGAME::GlobalWaterWaveHeight;

enum E_EXTG_TD_ROTATION {
    bool:tdRotEnabled,
    Float:tdRotAngle,
    Float:tdRotPivotX,
    Float:tdRotPivotY,
    Float:tdRotSpinSpeed
};
static stock EXTGAME::GlobalTextDrawRotation[MAX_TEXT_DRAWS][E_EXTG_TD_ROTATION];
static stock EXTGAME::ActiveTextDrawRotationsCount = 0;
static stock EXTGAME::PlayerTextDrawRotation[MAX_PLAYERS][MAX_PLAYER_TEXT_DRAWS][E_EXTG_TD_ROTATION];

// HUD Component Defines
#define HUD_COMPONENT_AMMO                  1
#define HUD_COMPONENT_WEAPONICON            2
#define HUD_COMPONENT_HEALTH                4
#define HUD_COMPONENT_OXYGEN                8
#define HUD_COMPONENT_ARMOUR                16
#define HUD_COMPONENT_RADAR                 32
#define HUD_COMPONENT_CROSSHAIR             64
#define HUD_COMPONENT_MONEY                 128
#define HUD_COMPONENT_LASERDOT              256
#define HUD_COMPONENT_WANTED                512
#define HUD_COMPONENT_RADIO                 1024
#define HUD_COMPONENT_RADIO_TUNING          2048
#define HUD_COMPONENT_CLOCK                 4096
#define HUD_COMPONENT_ALL                   (8191)
#define HUD_COMPONENT_MONEY_SYMBOL          8192

// Wanted Level Star Indices (1 = rightmost / 1st star, 6 = leftmost / 6th star, 0 = all stars)
#define MAX_WANTED_STARS                    (6)
#define WANTED_STAR_ALL                     (0)
#define WANTED_STAR_1                       (1)
#define WANTED_STAR_2                       (2)
#define WANTED_STAR_3                       (3)
#define WANTED_STAR_4                       (4)
#define WANTED_STAR_5                       (5)
#define WANTED_STAR_6                       (6)
#define WANTED_STAR_INACTIVE                (7)

// Wanted Level Star Bitmasks (for per-star flashing; bit 0 = star 1 / rightmost, bit 5 = star 6 / leftmost)
#define WANTED_STAR_MASK_NONE               (0x00)
#define WANTED_STAR_MASK_1                  (1 << 0)
#define WANTED_STAR_MASK_2                  (1 << 1)
#define WANTED_STAR_MASK_3                  (1 << 2)
#define WANTED_STAR_MASK_4                  (1 << 3)
#define WANTED_STAR_MASK_5                  (1 << 4)
#define WANTED_STAR_MASK_6                  (1 << 5)
#define WANTED_STAR_MASK_ALL                (0x3F)

// Wanted Level Flash Flags
#define WANTED_FLASH_FLAG_NONE              (0x00)
#define WANTED_FLASH_FLAG_INFINITE          (1 << 0) // Flash continuously until stopped (count ignored)
#define WANTED_FLASH_FLAG_START_ON          (1 << 1) // Start on normal star color instead of flashColor
#define WANTED_FLASH_FLAG_INCLUDE_INACTIVE  (1 << 2) // Allow flashing inactive star slots (star > wanted level)

// HUD Component Colour Index Constants
#define HUD_COLOUR_MONEY                    (0)
#define HUD_COLOUR_MONEY_NEGATIVE           (1)
#define HUD_COLOUR_ARMOUR                   (2)
#define HUD_COLOUR_HEALTH                   (3)
#define HUD_COLOUR_BREATH                   (4)
#define HUD_COLOUR_AMMO                     (5)
#define HUD_COLOUR_WANTED                   (6)
#define HUD_COLOUR_RADIO                    (7)
#define HUD_COLOUR_RADIO_TUNING             (8)
#define HUD_COLOUR_CLOCK                    (9)
#define HUD_COLOUR_MONEY_SYMBOL             (10)
#define HUD_COLOUR_MONEY_DOLLAR             HUD_COLOUR_MONEY_SYMBOL

// Pause Menu Event Types
#define PAUSE_MENU_EVENT_OPEN               (1)
#define PAUSE_MENU_EVENT_CLOSE              (2)
#define PAUSE_MENU_EVENT_SUBMENU            (3)

// Pause Menu Pages (FrontEndMenuManager page IDs)
#define PAUSE_MENU_STATS                    (0)
#define PAUSE_MENU_START_GAME               (1)
#define PAUSE_MENU_BRIEF                    (2)
#define PAUSE_MENU_AUDIO                    (3)
#define PAUSE_MENU_DISPLAY                  (4)
#define PAUSE_MENU_MAP                      (5)
#define PAUSE_MENU_LANGUAGE                 (28)
#define PAUSE_MENU_OPTIONS                  (33)
#define PAUSE_MENU_QUIT                     (35)
#define PAUSE_MENU_CONTROLS                 (36)
#define PAUSE_MENU_REDEFINE                 (37)
#define PAUSE_MENU_MOUSE                    (39)
#define PAUSE_MENU_MAIN                     (41)

//// Affects how players can get knocked off bikes
#define BIKE_KNOCK_OFF_DEFAULT          (0)
#define BIKE_KNOCK_OFF_NEVER            (1)
#define BIKE_KNOCK_OFF_ALWAYS           (2)

// Clothes Slot IDs (eClothesTexturePart)
#define CJ_SLOT_TORSO                   (0)  // Shirts, Jackets, Hoodies, Vests
#define CJ_SLOT_HEAD                    (1)  // Haircuts, Bald, Masks
#define CJ_SLOT_LEGS                    (2)  // Pants, Jeans, Shorts, Trackpants
#define CJ_SLOT_SHOES                   (3)  // Sneakers, Boots, Sandals
#define CJ_SLOT_TATTOO_LOWER_LEFT       (4)  // Lower Left Arm Tattoo
#define CJ_SLOT_TATTOO_UPPER_LEFT       (5)  // Upper Left Arm Tattoo
#define CJ_SLOT_TATTOO_UPPER_RIGHT      (6)  // Upper Right Arm Tattoo
#define CJ_SLOT_TATTOO_LOWER_RIGHT      (7)  // Lower Right Arm Tattoo
#define CJ_SLOT_TATTOO_BACK_TOP         (8)  // Upper Back Tattoo
#define CJ_SLOT_TATTOO_LEFT_CHEST       (9)  // Left Chest Tattoo
#define CJ_SLOT_TATTOO_RIGHT_CHEST      (10) // Right Chest Tattoo
#define CJ_SLOT_TATTOO_STOMACH          (11) // Stomach Tattoo
#define CJ_SLOT_TATTOO_LOWER_BACK       (12) // Lower Back Tattoo
#define CJ_SLOT_NECKLACE                (13) // Chains, Necklaces, Bandanas
#define CJ_SLOT_WATCH                   (14) // Watches, Bracelets
#define CJ_SLOT_GLASSES                 (15) // Sunglasses, Shades
#define CJ_SLOT_HATS                    (16) // Baseball Caps, Hats, Helmets
#define CJ_SLOT_SPECIAL                 (17) // Special Outfits / Suits (Cop, Valet, etc.)
#define CJ_SLOT_COUNT                   (18)

// Tattoo Relative Slots (0 to 8)
#define CJ_TATTOO_LOWER_LEFT            (0)
#define CJ_TATTOO_UPPER_LEFT            (1)
#define CJ_TATTOO_UPPER_RIGHT           (2)
#define CJ_TATTOO_LOWER_RIGHT           (3)
#define CJ_TATTOO_BACK_TOP              (4)
#define CJ_TATTOO_LEFT_CHEST            (5)
#define CJ_TATTOO_RIGHT_CHEST           (6)
#define CJ_TATTOO_STOMACH               (7)
#define CJ_TATTOO_LOWER_BACK            (8)

// Popular Singleplayer Clothing Presets (Texture, Model)
#define CJ_CLOTHES_TORSO_VEST           "vest", "vest"
#define CJ_CLOTHES_TORSO_HOODIE_BLACK   "hoodyam", "hoody"
#define CJ_CLOTHES_TORSO_TSHIRT_WHITE   "tshirtwhite", "tshirt"
#define CJ_CLOTHES_TORSO_SHIRT_PLAID    "shirtbplaid", "shirt"
#define CJ_CLOTHES_TORSO_LEATHER        "leather", "leather"

#define CJ_CLOTHES_LEGS_JEANS           "jeansdenim", "jeans"
#define CJ_CLOTHES_LEGS_TRACKPANTS      "tracktrblue", "tracktr"
#define CJ_CLOTHES_LEGS_BOXERS          "boxer", "boxer"

#define CJ_CLOTHES_SHOES_SNEAKERS       "sneakerbincblk", "sneaker"
#define CJ_CLOTHES_SHOES_COWBOY         "cowboyboot", "cowboy"
#define CJ_CLOTHES_SHOES_FLIPFLOPS      "flipflop", "flipflop"

#define CJ_CLOTHES_HEAD_CAESAR          "player_face", "head"
#define CJ_CLOTHES_HEAD_AFRO            "afro", "afro"
#define CJ_CLOTHES_HEAD_DREADS          "cornrows", "cornrows"
#define CJ_CLOTHES_HEAD_CORNROWS        "cornrows", "cornrows"
#define CJ_CLOTHES_HEAD_BALD            "bald", "head"

// Server-side authoritative storage
static stock bool:EXTGAME::PlayerCJActive[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerCJFat[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerCJMuscle[MAX_PLAYERS];
static stock EXTGAME::PlayerCJTexture[MAX_PLAYERS][CJ_SLOT_COUNT][32];
static stock EXTGAME::PlayerCJModel[MAX_PLAYERS][CJ_SLOT_COUNT][32];

// Server-side presence tracking for client ASI plugin
static stock bool:EXTGAME::PlayerHasPlugin[MAX_PLAYERS];
static stock EXTGAME::PlayerPluginVersion[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerPluginChecked[MAX_PLAYERS];

#define MAX_PENDING_TRAFFIC_LIGHT_REQS (16)
#define TRAFFIC_LIGHT_PROBE_REQ_ID     (0xFFFF)

static stock bool:EXTGAME::PlayerTrafficLightConfirmed[MAX_PLAYERS];
static stock EXTGAME::PlayerTrafficLightState[MAX_PLAYERS][4];
static stock bool:EXTGAME::PlayerTrafficLightAllowed[MAX_PLAYERS][4];
static stock bool:EXTGAME::PlayerTrafficLightOverridden[MAX_PLAYERS][4];
static stock EXTGAME::PendingTLReqId[MAX_PLAYERS][MAX_PENDING_TRAFFIC_LIGHT_REQS];
static stock EXTGAME::PendingTLReqDir[MAX_PLAYERS][MAX_PENDING_TRAFFIC_LIGHT_REQS];
static stock EXTGAME::PendingTLReqCursor[MAX_PLAYERS];
static stock EXTGAME::NextTrafficLightReqId = 1;

// Sends a non-mutating capability probe (requestId = 0xFFFF).
stock EXTGAME::ProbeTrafficLightCapability(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !EXTGAME::PlayerHasPlugin[playerid]) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_REQ,
        PR_UINT16, TRAFFIC_LIGHT_PROBE_REQ_ID,
        PR_UINT8, TRAFFIC_LIGHT_DIR_ALL
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::ResetPlayerTrafficLightCache(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    EXTGAME::PlayerTrafficLightConfirmed[playerid] = false;
    for (new dir = 0; dir < 4; dir++) {
        EXTGAME::PlayerTrafficLightState[playerid][dir] = TRAFFIC_LIGHT_UNKNOWN;
        EXTGAME::PlayerTrafficLightAllowed[playerid][dir] = false;
        EXTGAME::PlayerTrafficLightOverridden[playerid][dir] = false;
    }
    for (new slot = 0; slot < MAX_PENDING_TRAFFIC_LIGHT_REQS; slot++) {
        EXTGAME::PendingTLReqId[playerid][slot] = 0;
        EXTGAME::PendingTLReqDir[playerid][slot] = TRAFFIC_LIGHT_DIR_ALL;
    }
    EXTGAME::PendingTLReqCursor[playerid] = 0;
    return 1;
}

stock bool:EXTGAME::HasTrafficLightSupport(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return false;
    return EXTGAME::PlayerHasPlugin[playerid] && EXTGAME::PlayerTrafficLightConfirmed[playerid];
}

// ExtendedGame server-side authoritative state storage
static stock Float:EXTGAME::PlayerAircraftHeightLimit[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackHeightLimit[MAX_PLAYERS];
static stock Float:EXTGAME::GlobalAircraftHeightLimit = 800.0;
static stock Float:EXTGAME::GlobalJetpackHeightLimit = 100.0;

// ExtendedGame Jetpack Placement & Orientation storage
static stock Float:EXTGAME::PlayerJetpackOffsetX[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackOffsetY[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackOffsetZ[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackRotAngle[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackRotAxisX[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackRotAxisY[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerJetpackRotAxisZ[MAX_PLAYERS];

static stock Float:EXTGAME::GlobalJetpackOffsetX  = 0.10;
static stock Float:EXTGAME::GlobalJetpackOffsetY  = -0.38;
static stock Float:EXTGAME::GlobalJetpackOffsetZ  = 0.00;
static stock Float:EXTGAME::GlobalJetpackRotAngle = 90.0;
static stock Float:EXTGAME::GlobalJetpackRotAxisX = 0.0;
static stock Float:EXTGAME::GlobalJetpackRotAxisY = 1.0;
static stock Float:EXTGAME::GlobalJetpackRotAxisZ = 0.0;
static stock EXTGAME::PlayerKnockOffBike[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerFireProof[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerInfiniteSprint[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerSunEnabled[MAX_PLAYERS];
static stock EXTGAME::GlobalKnockOffBike;
static stock bool:EXTGAME::GlobalFireProof;
static stock bool:EXTGAME::GlobalInfiniteSprint;
static stock bool:EXTGAME::GlobalSunEnabled = true;

// Global Sky Defaults
static stock bool:EXTGAME::GlobalMoonEnabled         = true;
static stock bool:EXTGAME::GlobalStarsEnabled        = true;
static stock bool:EXTGAME::GlobalLowCloudsEnabled    = true;
static stock bool:EXTGAME::GlobalFluffyCloudsEnabled = true;
static stock bool:EXTGAME::GlobalRainbowEnabled      = true;

// ExtendedGame Sky and HUD storage
static stock bool:EXTGAME::PlayerMoonEnabled[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerStarsEnabled[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerLowCloudsEnabled[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerFluffyCloudsEnabled[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerRainbowEnabled[MAX_PLAYERS];

static stock EXTGAME::PlayerHUDComponents[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourAmmo[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourWeaponIcon[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourHealth[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourOxygen[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourArmour[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourRadar[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourCrosshair[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourMoney[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourLaserDot[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourWanted[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourRadio[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourRadioTuning[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourClock[MAX_PLAYERS];
static stock EXTGAME::PlayerHUDColourMoneySymbol[MAX_PLAYERS];
static stock EXTGAME::GlobalHUDComponents = 8191;
static stock EXTGAME::GlobalHUDColours[14];
static stock EXTGAME::PlayerHUDColourWantedStars[MAX_PLAYERS][MAX_WANTED_STARS];
static stock EXTGAME::GlobalHUDColourWantedStars[MAX_WANTED_STARS];
static stock EXTGAME::PlayerHUDColourWantedInactive[MAX_PLAYERS];
static stock EXTGAME::GlobalHUDColourWantedInactive;

// Vision storage
static stock bool:EXTGAME::PlayerNightVision[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerThermalVision[MAX_PLAYERS];
static stock bool:EXTGAME::GlobalNightVision;
static stock bool:EXTGAME::GlobalThermalVision;

// Weapon reload storage
static stock bool:EXTGAME::PlayerNoReload[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerSwitchReload[MAX_PLAYERS] = { true, ... };
static stock bool:EXTGAME::PlayerQuickReload[MAX_PLAYERS];
static stock bool:EXTGAME::GlobalNoReload;
static stock bool:EXTGAME::GlobalSwitchReload = true;
static stock bool:EXTGAME::GlobalQuickReload;

// Physics & movement storage
static stock bool:EXTGAME::PlayerInfiniteOxygen[MAX_PLAYERS];
static stock EXTGAME::PlayerPedAnims[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerCursor[MAX_PLAYERS];
static stock bool:EXTGAME::GlobalInfiniteOxygen;

// Plane radar altimeter storage (hexadecimal 0xRRGGBBAA)
static stock EXTGAME::PlayerPlaneRadarColor[MAX_PLAYERS] = { 0xFFFFFFFF, ... };
static stock EXTGAME::GlobalPlaneRadarColor = 0xFFFFFFFF;

// Sun color storage (hexadecimal 0xRRGGBBAA)
static stock bool:EXTGAME::PlayerSunColorSet[MAX_PLAYERS];
static stock EXTGAME::PlayerSunCoreColor[MAX_PLAYERS] = { 0xFFFFFFFF, ... };
static stock EXTGAME::PlayerSunCoronaColor[MAX_PLAYERS] = { 0xFFFFFFFF, ... };
static stock bool:EXTGAME::GlobalSunColorSet;
static stock EXTGAME::GlobalSunCoreColor = 0xFFFFFFFF;
static stock EXTGAME::GlobalSunCoronaColor = 0xFFFFFFFF;

// Moon color storage (hexadecimal 0xRRGGBBAA)
static stock bool:EXTGAME::PlayerMoonColorSet[MAX_PLAYERS];
static stock EXTGAME::PlayerMoonColor[MAX_PLAYERS] = { 0xFFFFFFFF, ... };
static stock bool:EXTGAME::GlobalMoonColorSet;
static stock EXTGAME::GlobalMoonColor = 0xFFFFFFFF;

// Vehicle speed blur storage
static stock bool:EXTGAME::PlayerVehicleBlur[MAX_PLAYERS];
static stock EXTGAME::PlayerVehicleBlurIntensity[MAX_PLAYERS] = { 36, ... };
static stock bool:EXTGAME::GlobalVehicleBlur;
static stock EXTGAME::GlobalVehicleBlurIntensity = 36;

// Pause menu tracking storage
static stock bool:EXTGAME::PlayerInPauseMenu[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerWaterLevelSet[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerWaterLevel[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerWaterIncludeNonSea[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerWaterIncludeSea[MAX_PLAYERS];
static stock bool:EXTGAME::PlayerWaterIncludeOutside[MAX_PLAYERS];
static stock Float:EXTGAME::PlayerWaterWaveHeight[MAX_PLAYERS];

static stock bool:_IsPlayerStreamedIn(targetid, forplayerid)
{
    if (!IsPlayerConnected(targetid) || !IsPlayerConnected(forplayerid))
        return false;
    return !!IsPlayerStreamedIn(targetid, forplayerid);
}

static stock _SendPlayerBikeState(recipient, targetid)
{
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF,
        PR_UINT8, EXTGAME::PlayerKnockOffBike[targetid]
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

static stock _SendPlayerFireProofState(recipient, targetid)
{
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_FIRE_PROOF,
        PR_UINT8, EXTGAME::PlayerFireProof[targetid] ? 1 : 0
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

static stock _SyncExtGameActorState(targetid, recipient)
{
    if (!IsPlayerConnected(targetid) || !IsPlayerConnected(recipient))
        return 0;

    if (EXTGAME::PlayerCJActive[targetid] || GetPlayerSkin(targetid) == 0)
        SyncPlayerCJForPlayer(targetid, recipient);

    _SendPlayerBikeState(recipient, targetid);
    _SendPlayerFireProofState(recipient, targetid);
    _SendPlayerPedAnimsPacket(recipient, targetid, EXTGAME::PlayerPedAnims[targetid]);
    return 1;
}

static stock _SyncPlayerExtendedGameSettings(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 0;

    SetAircraftHeightLimitForPlayer(playerid, EXTGAME::PlayerAircraftHeightLimit[playerid]);
    SetJetpackHeightLimitForPlayer(playerid, EXTGAME::PlayerJetpackHeightLimit[playerid]);
    _SendJetpackOffsetPacket(playerid,
        EXTGAME::PlayerJetpackOffsetX[playerid],
        EXTGAME::PlayerJetpackOffsetY[playerid],
        EXTGAME::PlayerJetpackOffsetZ[playerid],
        EXTGAME::PlayerJetpackRotAngle[playerid],
        EXTGAME::PlayerJetpackRotAxisX[playerid],
        EXTGAME::PlayerJetpackRotAxisY[playerid],
        EXTGAME::PlayerJetpackRotAxisZ[playerid]
    );
    TogglePlayerInfiniteSprint(playerid, EXTGAME::PlayerInfiniteSprint[playerid]);
    TogglePlayerSun(playerid, EXTGAME::PlayerSunEnabled[playerid]);
    TogglePlayerMoon(playerid, EXTGAME::PlayerMoonEnabled[playerid]);
    TogglePlayerStars(playerid, EXTGAME::PlayerStarsEnabled[playerid]);
    TogglePlayerLowClouds(playerid, EXTGAME::PlayerLowCloudsEnabled[playerid]);
    TogglePlayerFluffyClouds(playerid, EXTGAME::PlayerFluffyCloudsEnabled[playerid]);
    TogglePlayerRainbow(playerid, EXTGAME::PlayerRainbowEnabled[playerid]);
    TogglePlayerHUDComponents(playerid, EXTGAME::PlayerHUDComponents[playerid]);

    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_AMMO, EXTGAME::PlayerHUDColourAmmo[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_WEAPONICON, EXTGAME::PlayerHUDColourWeaponIcon[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_HEALTH, EXTGAME::PlayerHUDColourHealth[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_OXYGEN, EXTGAME::PlayerHUDColourOxygen[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_ARMOUR, EXTGAME::PlayerHUDColourArmour[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_RADAR, EXTGAME::PlayerHUDColourRadar[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_CROSSHAIR, EXTGAME::PlayerHUDColourCrosshair[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_MONEY, EXTGAME::PlayerHUDColourMoney[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_LASERDOT, EXTGAME::PlayerHUDColourLaserDot[playerid]);
    new savedWantedStars[MAX_WANTED_STARS];
    for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
        savedWantedStars[starIdx] = EXTGAME::PlayerHUDColourWantedStars[playerid][starIdx];
    }
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_WANTED, EXTGAME::PlayerHUDColourWanted[playerid], WANTED_STAR_ALL);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_WANTED, EXTGAME::PlayerHUDColourWantedInactive[playerid], WANTED_STAR_INACTIVE);
    for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
        if (savedWantedStars[starIdx] != EXTGAME::PlayerHUDColourWanted[playerid]) {
            SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_WANTED, savedWantedStars[starIdx], starIdx + 1);
        }
    }
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_RADIO, EXTGAME::PlayerHUDColourRadio[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_RADIO_TUNING, EXTGAME::PlayerHUDColourRadioTuning[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_CLOCK, EXTGAME::PlayerHUDColourClock[playerid]);
    SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_MONEY_SYMBOL, EXTGAME::PlayerHUDColourMoneySymbol[playerid]);

    ToggleNightVision(playerid, EXTGAME::PlayerNightVision[playerid]);
    ToggleThermalVision(playerid, EXTGAME::PlayerThermalVision[playerid]);
    SetPlayerNoReload(playerid, EXTGAME::PlayerNoReload[playerid]);
    TogglePlayerSwitchReload(playerid, EXTGAME::PlayerSwitchReload[playerid]);
    ToggleQuickReloadForPlayer(playerid, EXTGAME::PlayerQuickReload[playerid]);
    TogglePlayerInfiniteOxygen(playerid, EXTGAME::PlayerInfiniteOxygen[playerid]);
    TogglePlayerCursor(playerid, EXTGAME::PlayerCursor[playerid]);

    SetPlaneRadarColor(playerid, EXTGAME::PlayerPlaneRadarColor[playerid]);

    if (EXTGAME::PlayerSunColorSet[playerid]) {
        SetPlayerSunColor(playerid, EXTGAME::PlayerSunCoreColor[playerid], EXTGAME::PlayerSunCoronaColor[playerid]);
    } else {
        ResetPlayerSunColor(playerid);
    }

    if (EXTGAME::PlayerMoonColorSet[playerid]) {
        SetPlayerMoonColor(playerid, EXTGAME::PlayerMoonColor[playerid]);
    } else {
        ResetPlayerMoonColor(playerid);
    }

    TogglePlayerVehicleBlur(playerid, EXTGAME::PlayerVehicleBlur[playerid], EXTGAME::PlayerVehicleBlurIntensity[playerid]);

    if (EXTGAME::PlayerWaterLevelSet[playerid]) {
        SetPlayerWaterLevel(
            playerid,
            EXTGAME::PlayerWaterLevel[playerid],
            EXTGAME::PlayerWaterIncludeNonSea[playerid],
            EXTGAME::PlayerWaterIncludeSea[playerid],
            EXTGAME::PlayerWaterIncludeOutside[playerid]
        );
    } else {
        ResetPlayerWaterLevel(playerid);
    }
    SetPlayerWaterWaveHeight(playerid, EXTGAME::PlayerWaterWaveHeight[playerid]);

    if (EXTGAME::ActiveTextDrawRotationsCount > 0) {
        for (new _td = 0; _td < MAX_TEXT_DRAWS; _td++) {
            if (EXTGAME::GlobalTextDrawRotation[_td][tdRotEnabled]) {
                SetTextDrawRotationForPlayer(
                    playerid,
                    Text:_td,
                    EXTGAME::GlobalTextDrawRotation[_td][tdRotAngle],
                    EXTGAME::GlobalTextDrawRotation[_td][tdRotPivotX],
                    EXTGAME::GlobalTextDrawRotation[_td][tdRotPivotY],
                    EXTGAME::GlobalTextDrawRotation[_td][tdRotSpinSpeed]
                );
            }
        }
    }

    if (EXTGAME::ActiveWaterZonesCount > 0) {
        for (new _wz = 0; _wz < MAX_WATER_ZONES; _wz++) {
            if (EXTGAME::GlobalWaterZones[_wz][wzActive]) {
                CreateWaterZoneForPlayer(
                    playerid,
                    _wz,
                    EXTGAME::GlobalWaterZones[_wz][wzMinX],
                    EXTGAME::GlobalWaterZones[_wz][wzMinY],
                    EXTGAME::GlobalWaterZones[_wz][wzMaxX],
                    EXTGAME::GlobalWaterZones[_wz][wzMaxY],
                    EXTGAME::GlobalWaterZones[_wz][wzLevel],
                    EXTGAME::GlobalWaterZones[_wz][wzBottomZ]
                );
            }
        }
    }
    return 1;
}

// Forward callback triggered when a player's plugin status is resolved:
forward OnPlayerExtendedGameCheck(playerid, bool:installed, version);

/**
 * Checks if a player has the BrownTurbo-ExtendedGame ASI plugin installed
 */
stock bool:HasPlayerExtendedGame(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerHasPlugin[playerid];
}

/**
 * Returns the version of the BrownTurbo-ExtendedGame ASI plugin installed by the player
 * Returns 0 if not installed
 */
stock GetPlayerExtendedGameVersion(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    return EXTGAME::PlayerPluginVersion[playerid];
}

/**
 * Sends an active presence-check ping to a player
 */
stock CheckPlayerExtendedGame(playerid, challenge = 0) {
    if (!IsPlayerConnected(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, CJ_ACTION_HANDSHAKE_PING,
        PR_UINT32, challenge
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Safely sets player skin: if skin is 0 (CJ) and player does not have the ASI plugin installed,
 * sets fallback_skinid instead to prevent GTA:SA client crash!
 */
stock SetPlayerSkinSafe(playerid, skinid, fallback_skinid = 299) {
    if (skinid == 0 && !HasPlayerExtendedGame(playerid)) {
        SetPlayerSkin(playerid, fallback_skinid);
        return 0; // Prevented crash
    }
    SetPlayerSkin(playerid, skinid);
    return 1;
}

/**
 * Internal helper to write an 8-bit length-prefixed ASCII string to BitStream
 * Works across all versions of Pawn.RakNet
 */
static stock _BS_WriteString(BitStream:bs, const string[]) {
    #if defined BS_WriteString8
        BS_WriteString8(bs, string);
    #elseif defined PR_STRING8
        BS_WriteValue(bs, PR_STRING8, string);
    #else
        new len = strlen(string);
        BS_WriteValue(bs, PR_UINT8, len);
        if (len > 0) {
            BS_WriteValue(bs, PR_STRING, string, len);
        }
    #endif
}

/**
 * Resets a player's server-side CJ outfit data
 */
stock ResetPlayerCJData(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerCJActive[playerid] = false;
    EXTGAME::PlayerCJFat[playerid] = 0.0;
    EXTGAME::PlayerCJMuscle[playerid] = 0.0;
    for (new s = 0; s < CJ_SLOT_COUNT; s++) {
        EXTGAME::PlayerCJTexture[playerid][s][0] = '\0';
        EXTGAME::PlayerCJModel[playerid][s][0] = '\0';
    }
    return 1;
}

/**
 * Checks whether a player currently has an active custom CJ skin on the server
 */
stock bool:IsPlayerUsingCJSkin(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerCJActive[playerid];
}

/**
 * Retrieves a player's current CJ body stats from server memory
 */
stock GetPlayerCJBodyStats(playerid, &Float:fat, &Float:muscle) {
    if (!IsPlayerConnected(playerid)) return 0;
    fat = EXTGAME::PlayerCJFat[playerid];
    muscle = EXTGAME::PlayerCJMuscle[playerid];
    return 1;
}

/**
 * Retrieves a player's current clothes item in a specific slot from server memory
 */
stock GetPlayerCJClothes(playerid, slot, texture[], model[], max_len = 32) {
    if (!IsPlayerConnected(playerid) || slot < 0 || slot >= CJ_SLOT_COUNT) return 0;
    format(texture, max_len, "%s", EXTGAME::PlayerCJTexture[playerid][slot]);
    format(model, max_len, "%s", EXTGAME::PlayerCJModel[playerid][slot]);
    return 1;
}

static stock _PR_BroadcastPacket(BitStream:bs) {
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            PR_SendPacket(bs, i, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        }
    }
}

/**
 * Sends a raw clothes packet to a recipient
 */
static stock _SendRawCJClothesPacket(recipient, targetid, slot, const texture[], const model[], bool:rebuild) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_SET_CLOTHES,
        PR_UINT8, slot
    );
    _BS_WriteString(bs, texture);
    _BS_WriteString(bs, model);
    BS_WriteValue(bs, PR_UINT8, rebuild ? 1 : 0);

    if (recipient == -1) {
        _PR_BroadcastPacket(bs);
    } else if (IsPlayerConnected(recipient)) {
        PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

/**
 * Sends a raw full outfit packet to a recipient
 */
static stock _SendRawCJOutfitPacket(recipient, targetid, Float:fat, Float:muscle, const slots[], const textures[][], const models[][], count) {
    if (count > CJ_SLOT_COUNT) count = CJ_SLOT_COUNT;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_SET_FULL_OUTFIT,
        PR_FLOAT, fat,
        PR_FLOAT, muscle,
        PR_UINT8, count
    );
    for (new i = 0; i < count; i++) {
        BS_WriteValue(bs, PR_UINT8, slots[i]);
        _BS_WriteString(bs, textures[i]);
        _BS_WriteString(bs, models[i]);
    }

    if (recipient == -1) {
        _PR_BroadcastPacket(bs);
    } else if (IsPlayerConnected(recipient)) {
        PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

/**
 * Synchronizes targetid's complete CJ outfit to forplayerid
 * Called automatically when targetid streams in for forplayerid
 */
stock SyncPlayerCJForPlayer(targetid, forplayerid) {
    if (!IsPlayerConnected(targetid)) return 0;
    if (!IsPlayerConnected(forplayerid)) return 0;

    if (EXTGAME::PlayerCJActive[targetid]) {
        new slots[CJ_SLOT_COUNT];
        new textures[CJ_SLOT_COUNT][32];
        new models[CJ_SLOT_COUNT][32];
        new count = 0;

        for (new s = 0; s < CJ_SLOT_COUNT; s++) {
            if (EXTGAME::PlayerCJTexture[targetid][s][0] != '\0') {
                slots[count] = s;
                format(textures[count], 32, "%s", EXTGAME::PlayerCJTexture[targetid][s]);
                format(models[count], 32, "%s", EXTGAME::PlayerCJModel[targetid][s]);
                count++;
            }
        }

        _SendRawCJOutfitPacket(forplayerid, targetid,
            EXTGAME::PlayerCJFat[targetid],
            EXTGAME::PlayerCJMuscle[targetid],
            slots, textures, models, count
        );
        return 1;
    } else if (GetPlayerSkin(targetid) == 0) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, targetid,
            PR_UINT8, CJ_ACTION_RESET_CLOTHES,
            PR_UINT8, 1,
            PR_UINT8, 1
        );
        PR_SendPacket(bs, forplayerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
        return 1;
    }
    return 0;
}

/**
 * Synchronizes targetid's CJ outfit to targetid AND to all players streaming targetid
 */
stock SyncPlayerCJ(targetid) {
    if (!IsPlayerConnected(targetid)) return 0;

    SyncPlayerCJForPlayer(targetid, targetid);

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (i != targetid && IsPlayerConnected(i)) {
            if (_IsPlayerStreamedIn(targetid, i)) {
                SyncPlayerCJForPlayer(targetid, i);
            }
        }
    }
    return 1;
}

/**
 * Sets clothes/tattoo for a player, updates server-side authoritative state,
 * and synchronizes with all streamed players (or specific recipient).
 */
stock SetPlayerCJClothes(playerid, targetid, slot, const texture[], const model[], bool:rebuild = true) {
    if (slot < 0 || slot >= CJ_SLOT_COUNT) return 0;

    if (targetid >= 0 && targetid < MAX_PLAYERS) {
        EXTGAME::PlayerCJActive[targetid] = true;
        format(EXTGAME::PlayerCJTexture[targetid][slot], 32, "%s", texture);
        format(EXTGAME::PlayerCJModel[targetid][slot], 32, "%s", model);
    }

    if (playerid == -1) {
        if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid)) {
            _SendRawCJClothesPacket(targetid, targetid, slot, texture, model, rebuild);
            for (new i = 0; i < MAX_PLAYERS; i++) {
                if (i != targetid && IsPlayerConnected(i)) {
                    if (_IsPlayerStreamedIn(targetid, i)) {
                        _SendRawCJClothesPacket(i, targetid, slot, texture, model, rebuild);
                    }
                }
            }
        } else {
            _SendRawCJClothesPacket(-1, targetid, slot, texture, model, rebuild);
        }
    } else {
        _SendRawCJClothesPacket(playerid, targetid, slot, texture, model, rebuild);
    }
    return 1;
}

/**
 * Removes clothes or tattoo from a specific slot
 */
stock RemovePlayerCJClothes(playerid, targetid, slot, bool:rebuild = true) {
    return SetPlayerCJClothes(playerid, targetid, slot, "", "", rebuild);
}

/**
 * Sets CJ fat and muscle stats (0.0 to 1000.0) and synchronizes
 */
stock SetPlayerCJBodyStats(playerid, targetid, Float:fat, Float:muscle, bool:rebuild = true) {
    if (targetid >= 0 && targetid < MAX_PLAYERS) {
        EXTGAME::PlayerCJActive[targetid] = true;
        EXTGAME::PlayerCJFat[targetid] = fat;
        EXTGAME::PlayerCJMuscle[targetid] = muscle;
    }

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_SET_BODY_STATS,
        PR_FLOAT, fat,
        PR_FLOAT, muscle,
        PR_UINT8, rebuild ? 1 : 0
    );

    if (playerid == -1) {
        if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid)) {
            PR_SendPacket(bs, targetid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
            for (new i = 0; i < MAX_PLAYERS; i++) {
                if (i != targetid && IsPlayerConnected(i)) {
                    if (_IsPlayerStreamedIn(targetid, i)) {
                        PR_SendPacket(bs, i, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
                    }
                }
            }
        } else {
            _PR_BroadcastPacket(bs);
        }
    } else if (IsPlayerConnected(playerid)) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

/**
 * Resets CJ clothes to default singleplayer or bare
 */
stock ResetPlayerCJClothes(playerid, targetid, bool:to_default = true, bool:rebuild = true) {
    if (targetid >= 0 && targetid < MAX_PLAYERS) {
        ResetPlayerCJData(targetid);
        EXTGAME::PlayerCJActive[targetid] = true;
        if (to_default) {
            format(EXTGAME::PlayerCJTexture[targetid][CJ_SLOT_TORSO], 32, "vest");
            format(EXTGAME::PlayerCJModel[targetid][CJ_SLOT_TORSO], 32, "vest");
            format(EXTGAME::PlayerCJTexture[targetid][CJ_SLOT_LEGS], 32, "jeansdenim");
            format(EXTGAME::PlayerCJModel[targetid][CJ_SLOT_LEGS], 32, "jeans");
            format(EXTGAME::PlayerCJTexture[targetid][CJ_SLOT_SHOES], 32, "sneakerbincblk");
            format(EXTGAME::PlayerCJModel[targetid][CJ_SLOT_SHOES], 32, "sneaker");
            format(EXTGAME::PlayerCJTexture[targetid][CJ_SLOT_HEAD], 32, "player_face");
            format(EXTGAME::PlayerCJModel[targetid][CJ_SLOT_HEAD], 32, "head");
        }
    }

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_RESET_CLOTHES,
        PR_UINT8, to_default ? 1 : 0,
        PR_UINT8, rebuild ? 1 : 0
    );

    if (playerid == -1) {
        if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid)) {
            PR_SendPacket(bs, targetid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
            for (new i = 0; i < MAX_PLAYERS; i++) {
                if (i != targetid && IsPlayerConnected(i)) {
                    if (_IsPlayerStreamedIn(targetid, i)) {
                        PR_SendPacket(bs, i, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
                    }
                }
            }
        } else {
            _PR_BroadcastPacket(bs);
        }
    } else if (IsPlayerConnected(playerid)) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

/**
 * Forces rebuild of the CJ ped mesh
 */
stock RebuildPlayerCJ(playerid, targetid) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_REBUILD
    );

    if (playerid == -1) {
        _PR_BroadcastPacket(bs);
    } else if (IsPlayerConnected(playerid)) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

/**
 * Sets a complete coordinated CJ outfit, updates server authoritative data,
 * and synchronizes with all streamed players (or specific recipient).
 */
stock SetPlayerCJFullOutfit(playerid, targetid, Float:fat, Float:muscle, const slots[], const textures[][], const models[][], count) {
    if (count > CJ_SLOT_COUNT) count = CJ_SLOT_COUNT;

    if (targetid >= 0 && targetid < MAX_PLAYERS) {
        ResetPlayerCJData(targetid);
        EXTGAME::PlayerCJActive[targetid] = true;
        EXTGAME::PlayerCJFat[targetid] = fat;
        EXTGAME::PlayerCJMuscle[targetid] = muscle;
        for (new i = 0; i < count; i++) {
            new s = slots[i];
            if (s >= 0 && s < CJ_SLOT_COUNT) {
                format(EXTGAME::PlayerCJTexture[targetid][s], 32, "%s", textures[i]);
                format(EXTGAME::PlayerCJModel[targetid][s], 32, "%s", models[i]);
            }
        }
    }

    if (playerid == -1) {
        if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid)) {
            _SendRawCJOutfitPacket(targetid, targetid, fat, muscle, slots, textures, models, count);
            for (new i = 0; i < MAX_PLAYERS; i++) {
                if (i != targetid && IsPlayerConnected(i)) {
                    if (_IsPlayerStreamedIn(targetid, i)) {
                        _SendRawCJOutfitPacket(i, targetid, fat, muscle, slots, textures, models, count);
                    }
                }
            }
        } else {
            _SendRawCJOutfitPacket(-1, targetid, fat, muscle, slots, textures, models, count);
        }
    } else {
        _SendRawCJOutfitPacket(playerid, targetid, fat, muscle, slots, textures, models, count);
    }
    return 1;
}

/**
 * Sets a tattoo on CJ (tattoo_slot 0..8 relative, or 4..12 absolute)
 */
stock SetPlayerCJTattoo(playerid, targetid, tattoo_slot, const texture[], bool:rebuild = true) {
    new absSlot = tattoo_slot;
    if (absSlot <= 8) {
        absSlot += CJ_SLOT_TATTOO_LOWER_LEFT;
    }
    return SetPlayerCJClothes(playerid, targetid, absSlot, texture, "", rebuild);
}

/**
 * Clears cached CJ skin state on the client and resets server memory
 */
stock ClearPlayerCJCache(playerid, targetid) {
    if (targetid >= 0 && targetid < MAX_PLAYERS) {
        ResetPlayerCJData(targetid);
    }

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, targetid,
        PR_UINT8, CJ_ACTION_CLEAR_CACHE
    );

    if (playerid == -1) {
        _PR_BroadcastPacket(bs);
    } else if (IsPlayerConnected(playerid)) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

// Global broadcast convenience macros (visible to all players)
#define BroadcastPlayerCJClothes(%0,%1,%2,%3,%4)        SetPlayerCJClothes(-1, %0, %1, %2, %3, %4)
#define BroadcastRemovePlayerCJClothes(%0,%1,%2)        RemovePlayerCJClothes(-1, %0, %1, %2)
#define BroadcastPlayerCJBodyStats(%0,%1,%2,%3)         SetPlayerCJBodyStats(-1, %0, %1, %2, %3)
#define BroadcastResetPlayerCJClothes(%0,%1,%2)         ResetPlayerCJClothes(-1, %0, %1, %2)
#define BroadcastRebuildPlayerCJ(%0)                    RebuildPlayerCJ(-1, %0)
#define BroadcastPlayerCJFullOutfit(%0,%1,%2,%3,%4,%5,%6) SetPlayerCJFullOutfit(-1, %0, %1, %2, %3, %4, %5, %6)
#define BroadcastPlayerCJTattoo(%0,%1,%2,%3)            SetPlayerCJTattoo(-1, %0, %1, %2, %3)
#define BroadcastClearPlayerCJCache(%0)                 ClearPlayerCJCache(-1, %0)

/*
 * =============================================================================
 * ExtendedGame Gameplay & Environmental Controls
 * =============================================================================
 */

// Internal helpers for packet delivery
static stock _SendAircraftHeightLimitPacket(recipient, Float:limit) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, recipient,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_AIRCRAFT_HEIGHT_LIMIT,
        PR_FLOAT, limit
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

static stock _SendJetpackHeightLimitPacket(recipient, Float:limit) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, recipient,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_JETPACK_HEIGHT_LIMIT,
        PR_FLOAT, limit
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

/**
 * Sets the aircraft ceiling height limit for a player (or -1 for global broadcast)
 */
stock SetAircraftHeightLimitForPlayer(playerid, Float:heightLimit) {
    if (playerid == -1) {
        EXTGAME::GlobalAircraftHeightLimit = heightLimit;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            EXTGAME::PlayerAircraftHeightLimit[i] = heightLimit;
            if (IsPlayerConnected(i)) {
                _SendAircraftHeightLimitPacket(i, heightLimit);
            }
        }
        return 1;
    }

    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerAircraftHeightLimit[playerid] = heightLimit;

    if (IsPlayerConnected(playerid)) {
        _SendAircraftHeightLimitPacket(playerid, heightLimit);
    }
    return 1;
}

stock Float:GetPlayerAircraftHeightLimit(playerid) {
    if (!IsPlayerConnected(playerid)) return 800.0;
    return EXTGAME::PlayerAircraftHeightLimit[playerid];
}

/**
 * Sets the jetpack ceiling height limit for a player (or -1 for global broadcast)
 */
stock SetJetpackHeightLimitForPlayer(playerid, Float:heightLimit) {
    if (playerid == -1) {
        EXTGAME::GlobalJetpackHeightLimit = heightLimit;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            EXTGAME::PlayerJetpackHeightLimit[i] = heightLimit;
            if (IsPlayerConnected(i)) {
                _SendJetpackHeightLimitPacket(i, heightLimit);
            }
        }
        return 1;
    }

    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerJetpackHeightLimit[playerid] = heightLimit;

    if (IsPlayerConnected(playerid)) {
        _SendJetpackHeightLimitPacket(playerid, heightLimit);
    }
    return 1;
}

stock Float:GetPlayerJetpackHeightLimit(playerid) {
    if (!IsPlayerConnected(playerid)) return 100.0;
    return EXTGAME::PlayerJetpackHeightLimit[playerid];
}

static stock _SendJetpackOffsetPacket(recipient, Float:x, Float:y, Float:z, Float:angle, Float:axisX, Float:axisY, Float:axisZ) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, recipient,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_JETPACK_OFFSET,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, angle,
        PR_FLOAT, axisX,
        PR_FLOAT, axisY,
        PR_FLOAT, axisZ
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

static stock _SendResetJetpackOffsetPacket(recipient) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, recipient,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_JETPACK_OFFSET
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

/**
 * Sets the jetpack clump translation offset for a player (or -1 for global broadcast)
 */
stock SetJetpackOffsetForPlayer(playerid, Float:x, Float:y, Float:z) {
    if (playerid == -1) {
        EXTGAME::GlobalJetpackOffsetX = x;
        EXTGAME::GlobalJetpackOffsetY = y;
        EXTGAME::GlobalJetpackOffsetZ = z;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            EXTGAME::PlayerJetpackOffsetX[i] = x;
            EXTGAME::PlayerJetpackOffsetY[i] = y;
            EXTGAME::PlayerJetpackOffsetZ[i] = z;
            if (IsPlayerConnected(i)) {
                _SendJetpackOffsetPacket(i, x, y, z, EXTGAME::PlayerJetpackRotAngle[i], EXTGAME::PlayerJetpackRotAxisX[i], EXTGAME::PlayerJetpackRotAxisY[i], EXTGAME::PlayerJetpackRotAxisZ[i]);
            }
        }
        return 1;
    }

    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerJetpackOffsetX[playerid] = x;
    EXTGAME::PlayerJetpackOffsetY[playerid] = y;
    EXTGAME::PlayerJetpackOffsetZ[playerid] = z;

    if (IsPlayerConnected(playerid)) {
        _SendJetpackOffsetPacket(playerid, x, y, z, EXTGAME::PlayerJetpackRotAngle[playerid], EXTGAME::PlayerJetpackRotAxisX[playerid], EXTGAME::PlayerJetpackRotAxisY[playerid], EXTGAME::PlayerJetpackRotAxisZ[playerid]);
    }
    return 1;
}

stock GetPlayerJetpackOffset(playerid, &Float:x, &Float:y, &Float:z) {
    if (!IsPlayerConnected(playerid)) {
        x = EXTGAME::GlobalJetpackOffsetX;
        y = EXTGAME::GlobalJetpackOffsetY;
        z = EXTGAME::GlobalJetpackOffsetZ;
        return 0;
    }
    x = EXTGAME::PlayerJetpackOffsetX[playerid];
    y = EXTGAME::PlayerJetpackOffsetY[playerid];
    z = EXTGAME::PlayerJetpackOffsetZ[playerid];
    return 1;
}

/**
 * Sets the jetpack clump rotation for a player (or -1 for global broadcast)
 */
stock SetJetpackRotationForPlayer(playerid, Float:angle, Float:axisX = 0.0, Float:axisY = 1.0, Float:axisZ = 0.0) {
    if (playerid == -1) {
        EXTGAME::GlobalJetpackRotAngle = angle;
        EXTGAME::GlobalJetpackRotAxisX = axisX;
        EXTGAME::GlobalJetpackRotAxisY = axisY;
        EXTGAME::GlobalJetpackRotAxisZ = axisZ;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            EXTGAME::PlayerJetpackRotAngle[i] = angle;
            EXTGAME::PlayerJetpackRotAxisX[i] = axisX;
            EXTGAME::PlayerJetpackRotAxisY[i] = axisY;
            EXTGAME::PlayerJetpackRotAxisZ[i] = axisZ;
            if (IsPlayerConnected(i)) {
                _SendJetpackOffsetPacket(i, EXTGAME::PlayerJetpackOffsetX[i], EXTGAME::PlayerJetpackOffsetY[i], EXTGAME::PlayerJetpackOffsetZ[i], angle, axisX, axisY, axisZ);
            }
        }
        return 1;
    }

    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerJetpackRotAngle[playerid] = angle;
    EXTGAME::PlayerJetpackRotAxisX[playerid] = axisX;
    EXTGAME::PlayerJetpackRotAxisY[playerid] = axisY;
    EXTGAME::PlayerJetpackRotAxisZ[playerid] = axisZ;

    if (IsPlayerConnected(playerid)) {
        _SendJetpackOffsetPacket(playerid, EXTGAME::PlayerJetpackOffsetX[playerid], EXTGAME::PlayerJetpackOffsetY[playerid], EXTGAME::PlayerJetpackOffsetZ[playerid], angle, axisX, axisY, axisZ);
    }
    return 1;
}

stock GetPlayerJetpackRotation(playerid, &Float:angle, &Float:axisX, &Float:axisY, &Float:axisZ) {
    if (!IsPlayerConnected(playerid)) {
        angle = EXTGAME::GlobalJetpackRotAngle;
        axisX = EXTGAME::GlobalJetpackRotAxisX;
        axisY = EXTGAME::GlobalJetpackRotAxisY;
        axisZ = EXTGAME::GlobalJetpackRotAxisZ;
        return 0;
    }
    angle = EXTGAME::PlayerJetpackRotAngle[playerid];
    axisX = EXTGAME::PlayerJetpackRotAxisX[playerid];
    axisY = EXTGAME::PlayerJetpackRotAxisY[playerid];
    axisZ = EXTGAME::PlayerJetpackRotAxisZ[playerid];
    return 1;
}

/**
 * Resets the jetpack clump placement and rotation to default
 */
stock ResetJetpackOffsetForPlayer(playerid) {
    if (playerid == -1) {
        EXTGAME::GlobalJetpackOffsetX  = 0.10;
        EXTGAME::GlobalJetpackOffsetY  = -0.38;
        EXTGAME::GlobalJetpackOffsetZ  = 0.00;
        EXTGAME::GlobalJetpackRotAngle = 90.0;
        EXTGAME::GlobalJetpackRotAxisX = 0.0;
        EXTGAME::GlobalJetpackRotAxisY = 1.0;
        EXTGAME::GlobalJetpackRotAxisZ = 0.0;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            EXTGAME::PlayerJetpackOffsetX[i]  = 0.10;
            EXTGAME::PlayerJetpackOffsetY[i]  = -0.38;
            EXTGAME::PlayerJetpackOffsetZ[i]  = 0.00;
            EXTGAME::PlayerJetpackRotAngle[i] = 90.0;
            EXTGAME::PlayerJetpackRotAxisX[i] = 0.0;
            EXTGAME::PlayerJetpackRotAxisY[i] = 1.0;
            EXTGAME::PlayerJetpackRotAxisZ[i] = 0.0;
            if (IsPlayerConnected(i)) {
                _SendResetJetpackOffsetPacket(i);
            }
        }
        return 1;
    }

    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerJetpackOffsetX[playerid]  = 0.10;
    EXTGAME::PlayerJetpackOffsetY[playerid]  = -0.38;
    EXTGAME::PlayerJetpackOffsetZ[playerid]  = 0.00;
    EXTGAME::PlayerJetpackRotAngle[playerid] = 90.0;
    EXTGAME::PlayerJetpackRotAxisX[playerid] = 0.0;
    EXTGAME::PlayerJetpackRotAxisY[playerid] = 1.0;
    EXTGAME::PlayerJetpackRotAxisZ[playerid] = 0.0;

    if (IsPlayerConnected(playerid)) {
        _SendResetJetpackOffsetPacket(playerid);
    }
    return 1;
}

/**
 * Affects how a player can get knocked off bikes
 * knockState: BIKE_KNOCK_OFF_DEFAULT (0), BIKE_KNOCK_OFF_NEVER (1), BIKE_KNOCK_OFF_ALWAYS (2)
 */
static stock _ApplyKnockedOffBike(playerid, knockState) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerKnockOffBike[playerid] = knockState;

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_BIKE_KNOCK_OFF,
            PR_UINT8, knockState
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);

        for (new i = 0; i < MAX_PLAYERS; i++) {
            if (i != playerid && IsPlayerConnected(i)) {
                if (_IsPlayerStreamedIn(playerid, i)) {
                    PR_SendPacket(bs, i, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
                }
            }
        }
        BS_Delete(bs);
    }
    return 1;
}

stock SetPlayerKnockedOffBikeState(playerid, knockState) {
    if (playerid == -1) {
        EXTGAME::GlobalKnockOffBike = knockState;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyKnockedOffBike(i, knockState);
        }
        return 1;
    }
    return _ApplyKnockedOffBike(playerid, knockState);
}

stock GetPlayerKnockedOffBikeState(playerid) {
    if (!IsPlayerConnected(playerid)) return BIKE_KNOCK_OFF_DEFAULT;
    return EXTGAME::PlayerKnockOffBike[playerid];
}

static stock _ApplyFireProof(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerFireProof[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_FIRE_PROOF,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);

        for (new i = 0; i < MAX_PLAYERS; i++) {
            if (i != playerid && IsPlayerConnected(i)) {
                if (_IsPlayerStreamedIn(playerid, i)) {
                    PR_SendPacket(bs, i, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
                }
            }
        }
        BS_Delete(bs);
    }
    return 1;
}

stock SetPlayerFireProof(playerid, enable) {
    if (playerid == -1) {
        EXTGAME::GlobalFireProof = (enable != 0);
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyFireProof(i, enable);
        }
        return 1;
    }
    return _ApplyFireProof(playerid, enable);
}

stock bool:IsPlayerFireProof(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerFireProof[playerid];
}

static stock _ApplyInfiniteSprint(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerInfiniteSprint[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_INFINITE_SPRINT,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock TogglePlayerInfiniteSprint(playerid, enable) {
    if (playerid == -1) {
        EXTGAME::GlobalInfiniteSprint = (enable != 0);
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyInfiniteSprint(i, enable);
        }
        return 1;
    }
    return _ApplyInfiniteSprint(playerid, enable);
}

stock bool:IsPlayerInfiniteSprintEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerInfiniteSprint[playerid];
}

static stock _ApplySun(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerSunEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_SUN,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock TogglePlayerSun(playerid, enable) {
    if (playerid == -1) {
        EXTGAME::GlobalSunEnabled = (enable != 0);
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplySun(i, enable);
        }
        return 1;
    }
    return _ApplySun(playerid, enable);
}

stock bool:IsPlayerSunEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerSunEnabled[playerid];
}

/**
 * Toggles the visibility of the moon globally for all players
 */
static stock _ApplyPlayerMoon(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerMoonEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_MOON,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ToggleMoon(enable) {
    EXTGAME::GlobalMoonEnabled = (enable != 0);
    for (new i = 0; i < MAX_PLAYERS; i++) {
        _ApplyPlayerMoon(i, enable);
    }
    return 1;
}

stock TogglePlayerMoon(playerid, enable) {
    if (playerid == -1) {
        return ToggleMoon(enable);
    }
    return _ApplyPlayerMoon(playerid, enable);
}

stock bool:IsPlayerMoonEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerMoonEnabled[playerid];
}

static stock _ApplyPlayerStars(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerStarsEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_STARS,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ToggleStars(enable) {
    EXTGAME::GlobalStarsEnabled = (enable != 0);
    for (new i = 0; i < MAX_PLAYERS; i++) {
        _ApplyPlayerStars(i, enable);
    }
    return 1;
}

stock TogglePlayerStars(playerid, enable) {
    if (playerid == -1) {
        return ToggleStars(enable);
    }
    return _ApplyPlayerStars(playerid, enable);
}

stock bool:IsPlayerStarsEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerStarsEnabled[playerid];
}

static stock _ApplyPlayerLowClouds(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerLowCloudsEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_LOW_CLOUDS,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ToggleLowClouds(enable) {
    EXTGAME::GlobalLowCloudsEnabled = (enable != 0);
    for (new i = 0; i < MAX_PLAYERS; i++) {
        _ApplyPlayerLowClouds(i, enable);
    }
    return 1;
}

stock TogglePlayerLowClouds(playerid, enable) {
    if (playerid == -1) {
        return ToggleLowClouds(enable);
    }
    return _ApplyPlayerLowClouds(playerid, enable);
}

stock bool:IsPlayerLowCloudsEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerLowCloudsEnabled[playerid];
}

static stock _ApplyPlayerFluffyClouds(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerFluffyCloudsEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_FLUFFY_CLOUDS,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ToggleFluffyClouds(enable) {
    EXTGAME::GlobalFluffyCloudsEnabled = (enable != 0);
    for (new i = 0; i < MAX_PLAYERS; i++) {
        _ApplyPlayerFluffyClouds(i, enable);
    }
    return 1;
}

stock TogglePlayerFluffyClouds(playerid, enable) {
    if (playerid == -1) {
        return ToggleFluffyClouds(enable);
    }
    return _ApplyPlayerFluffyClouds(playerid, enable);
}

stock bool:IsPlayerFluffyCloudsEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerFluffyCloudsEnabled[playerid];
}

static stock _ApplyPlayerRainbow(playerid, enable) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerRainbowEnabled[playerid] = (enable != 0);

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_RAINBOW,
            PR_UINT8, enable ? 1 : 0
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ToggleRainbow(enable) {
    EXTGAME::GlobalRainbowEnabled = (enable != 0);
    for (new i = 0; i < MAX_PLAYERS; i++) {
        _ApplyPlayerRainbow(i, enable);
    }
    return 1;
}

stock TogglePlayerRainbow(playerid, enable) {
    if (playerid == -1) {
        return ToggleRainbow(enable);
    }
    return _ApplyPlayerRainbow(playerid, enable);
}

stock bool:IsPlayerRainbowEnabled(playerid) {
    if (!IsPlayerConnected(playerid)) return true;
    return EXTGAME::PlayerRainbowEnabled[playerid];
}

/**
 * Sets world water vertices for a player (or all players with -1), like MTA's
 * world-water controls. Outside-world water is unchanged unless requested.
 */
static stock _ApplyPlayerWaterLevel(playerid, Float:level, bool:includeWorldNonSeaLevel, bool:includeWorldSeaLevel, bool:includeOutsideWorldLevel) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerWaterLevelSet[playerid] = true;
    EXTGAME::PlayerWaterLevel[playerid] = level;
    EXTGAME::PlayerWaterIncludeNonSea[playerid] = includeWorldNonSeaLevel;
    EXTGAME::PlayerWaterIncludeSea[playerid] = includeWorldSeaLevel;
    EXTGAME::PlayerWaterIncludeOutside[playerid] = includeOutsideWorldLevel;
    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_WATER_LEVEL,
            PR_FLOAT, level,
            PR_UINT8, (includeWorldNonSeaLevel ? 1 : 0) | (includeWorldSeaLevel ? 2 : 0) | (includeOutsideWorldLevel ? 4 : 0)
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock SetPlayerWaterLevel(playerid, Float:level, bool:includeWorldNonSeaLevel = true, bool:includeWorldSeaLevel = true, bool:includeOutsideWorldLevel = true) {
    if (level != level) return 0;
    if (playerid == -1) {
        EXTGAME::GlobalWaterLevelSet = true;
        EXTGAME::GlobalWaterLevel = level;
        EXTGAME::GlobalWaterIncludeNonSea = includeWorldNonSeaLevel;
        EXTGAME::GlobalWaterIncludeSea = includeWorldSeaLevel;
        EXTGAME::GlobalWaterIncludeOutside = includeOutsideWorldLevel;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyPlayerWaterLevel(i, level, includeWorldNonSeaLevel, includeWorldSeaLevel, includeOutsideWorldLevel);
        }
        return 1;
    }
    return _ApplyPlayerWaterLevel(playerid, level, includeWorldNonSeaLevel, includeWorldSeaLevel, includeOutsideWorldLevel);
}

stock Float:GetPlayerWaterLevel(playerid) {
    if (!IsPlayerConnected(playerid)) return 0.0;
    return EXTGAME::PlayerWaterLevel[playerid];
}

static stock _ApplyResetPlayerWaterLevel(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerWaterLevelSet[playerid] = false;
    EXTGAME::PlayerWaterLevel[playerid] = 0.0;
    EXTGAME::PlayerWaterIncludeNonSea[playerid] = true;
    EXTGAME::PlayerWaterIncludeSea[playerid] = true;
    EXTGAME::PlayerWaterIncludeOutside[playerid] = true;
    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_RESET_WATER_LEVEL
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock ResetPlayerWaterLevel(playerid) {
    if (playerid == -1) {
        EXTGAME::GlobalWaterLevelSet = false;
        EXTGAME::GlobalWaterLevel = 0.0;
        EXTGAME::GlobalWaterIncludeNonSea = true;
        EXTGAME::GlobalWaterIncludeSea = true;
        EXTGAME::GlobalWaterIncludeOutside = true;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyResetPlayerWaterLevel(i);
        }
        return 1;
    }
    return _ApplyResetPlayerWaterLevel(playerid);
}

static stock _ApplyPlayerWaterWaveHeight(playerid, Float:height) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerWaterWaveHeight[playerid] = height;
    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_WATER_WAVE_HEIGHT,
            PR_FLOAT, height
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock SetPlayerWaterWaveHeight(playerid, Float:height) {
    if (!(height >= -1.0 && height <= 100.0)) return 0;
    if (playerid == -1) {
        EXTGAME::GlobalWaterWaveHeight = height;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyPlayerWaterWaveHeight(i, height);
        }
        return 1;
    }
    return _ApplyPlayerWaterWaveHeight(playerid, height);
}

stock Float:GetPlayerWaterWaveHeight(playerid) {
    if (!IsPlayerConnected(playerid)) return 0.0;
    if (EXTGAME::PlayerWaterWaveHeight[playerid] < 0.0) return 0.6;
    return EXTGAME::PlayerWaterWaveHeight[playerid];
}

static stock _ApplyTogglePlayerHUD(playerid, hudComponents) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerHUDComponents[playerid] = hudComponents;

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_HUD_COMPONENTS,
            PR_UINT32, hudComponents
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock TogglePlayerHUDComponents(playerid, hudComponents) {
    if (playerid == -1) {
        EXTGAME::GlobalHUDComponents = hudComponents;
        for (new i = 0; i < MAX_PLAYERS; i++) {
            _ApplyTogglePlayerHUD(i, hudComponents);
        }
        return 1;
    }
    return _ApplyTogglePlayerHUD(playerid, hudComponents);
}

stock GetPlayerHUDComponents(playerid) {
    if (!IsPlayerConnected(playerid)) return HUD_COMPONENT_ALL;
    return EXTGAME::PlayerHUDComponents[playerid];
}

static stock _ApplyPlayerHUDColour(playerid, hudComponents, intColour, extra = 0) {
    if (!IsPlayerConnected(playerid)) return 0;

    if (hudComponents & HUD_COMPONENT_AMMO)       EXTGAME::PlayerHUDColourAmmo[playerid]       = intColour;
    if (hudComponents & HUD_COMPONENT_WEAPONICON) EXTGAME::PlayerHUDColourWeaponIcon[playerid] = intColour;
    if (hudComponents & HUD_COMPONENT_HEALTH)     EXTGAME::PlayerHUDColourHealth[playerid]     = intColour;
    if (hudComponents & HUD_COMPONENT_OXYGEN)     EXTGAME::PlayerHUDColourOxygen[playerid]     = intColour;
    if (hudComponents & HUD_COMPONENT_ARMOUR)     EXTGAME::PlayerHUDColourArmour[playerid]     = intColour;
    if (hudComponents & HUD_COMPONENT_RADAR)      EXTGAME::PlayerHUDColourRadar[playerid]      = intColour;
    if (hudComponents & HUD_COMPONENT_CROSSHAIR)  EXTGAME::PlayerHUDColourCrosshair[playerid]  = intColour;
    if (hudComponents & HUD_COMPONENT_MONEY)      EXTGAME::PlayerHUDColourMoney[playerid]      = intColour;
    if (hudComponents & HUD_COMPONENT_LASERDOT)   EXTGAME::PlayerHUDColourLaserDot[playerid]   = intColour;
    if (hudComponents & HUD_COMPONENT_WANTED) {
        if (extra == WANTED_STAR_ALL) {
            EXTGAME::PlayerHUDColourWanted[playerid] = intColour;
            for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
                EXTGAME::PlayerHUDColourWantedStars[playerid][starIdx] = intColour;
            }
        } else if (extra >= 1 && extra <= MAX_WANTED_STARS) {
            EXTGAME::PlayerHUDColourWantedStars[playerid][extra - 1] = intColour;
        } else if (extra == WANTED_STAR_INACTIVE) {
            EXTGAME::PlayerHUDColourWantedInactive[playerid] = intColour;
        }
    }
    if (hudComponents & HUD_COMPONENT_RADIO)      EXTGAME::PlayerHUDColourRadio[playerid]      = intColour;
    if (hudComponents & HUD_COMPONENT_RADIO_TUNING) EXTGAME::PlayerHUDColourRadioTuning[playerid] = intColour;
    if (hudComponents & HUD_COMPONENT_CLOCK)      EXTGAME::PlayerHUDColourClock[playerid]      = intColour;
    if (hudComponents & HUD_COMPONENT_MONEY_SYMBOL) EXTGAME::PlayerHUDColourMoneySymbol[playerid] = intColour;

    if (IsPlayerConnected(playerid)) {
        new BitStream:bs = BS_New();
        BS_WriteValue(bs,
            PR_UINT8, EXTENDEDGAME_PACKET_ID,
            PR_UINT16, playerid,
            PR_UINT8, EXTENDEDGAME_ACTION_SET_HUD_COMPONENTS_COLOUR,
            PR_UINT32, hudComponents,
            PR_UINT32, intColour,
            PR_UINT32, extra
        );
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
        BS_Delete(bs);
    }
    return 1;
}

stock SetPlayerHUDComponentsColour(playerid, hudComponents, intColour, extra = 0) {
    if (playerid == -1) {
        for (new component = 0; component < 14; component++) {
            if (hudComponents & (1 << component)) {
                if ((1 << component) == HUD_COMPONENT_WANTED) {
                    if (extra == WANTED_STAR_ALL) {
                        EXTGAME::GlobalHUDColours[component] = intColour;
                        for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
                            EXTGAME::GlobalHUDColourWantedStars[starIdx] = intColour;
                        }
                    } else if (extra >= 1 && extra <= MAX_WANTED_STARS) {
                        EXTGAME::GlobalHUDColourWantedStars[extra - 1] = intColour;
                    } else if (extra == WANTED_STAR_INACTIVE) {
                        EXTGAME::GlobalHUDColourWantedInactive = intColour;
                    }
                } else {
                    EXTGAME::GlobalHUDColours[component] = intColour;
                }
            }
        }
        for (new i = 0; i < MAX_PLAYERS; i++) {
            if (IsPlayerConnected(i))
                _ApplyPlayerHUDColour(i, hudComponents, intColour, extra);
        }
        return 1;
    }
    return _ApplyPlayerHUDColour(playerid, hudComponents, intColour, extra);
}

stock SetPlayerWantedLevelColour(playerid, colour, extra = WANTED_STAR_ALL)
{
    if ((extra < WANTED_STAR_ALL || extra > MAX_WANTED_STARS) && extra != WANTED_STAR_INACTIVE) return 0;
    return SetPlayerHUDComponentsColour(playerid, HUD_COMPONENT_WANTED, colour, extra);
}

stock GetPlayerWantedLevelColour(playerid, extra = WANTED_STAR_ALL)
{
    return GetPlayerHUDComponentColour(playerid, HUD_COMPONENT_WANTED, extra);
}

stock ResetPlayerWantedStarColours(playerid, bool:includeInactive = true)
{
    new ret = SetPlayerWantedLevelColour(playerid, 0, WANTED_STAR_ALL);
    if (includeInactive) {
        SetPlayerWantedLevelColour(playerid, 0, WANTED_STAR_INACTIVE);
    }
    return ret;
}

static stock WriteWantedFXStyle(BitStream:bs, primary, secondary, dropColor, edgeSize, waveform, scope, periodMs, Float:dutyCycle, Float:phaseStep, Float:minAlpha, Float:maxAlpha, Float:rainbowSpeedHz, styleFlags)
{
    BS_WriteValue(bs,
                  PR_UINT32, primary,
                  PR_UINT32, secondary,
                  PR_UINT32, dropColor,
                  PR_UINT8,  edgeSize & 0xFF,
                  PR_UINT8,  waveform & 0xFF,
                  PR_UINT8,  scope & 0xFF,
                  PR_UINT32, periodMs,
                  PR_FLOAT,  dutyCycle,
                  PR_FLOAT,  phaseStep,
                  PR_FLOAT,  minAlpha,
                  PR_FLOAT,  maxAlpha,
                  PR_FLOAT,  rainbowSpeedHz,
                  PR_UINT8,  styleFlags & 0xFF
                 );
}

stock SetPlayerWantedFXConfig(playerid, bool:enabled = true, clockSource = WANTED_FX_CLOCK_REAL_TIME_MS, inactivePolicy = WANTED_FX_INACTIVE_KEEP_VANILLA, inactiveColor = 0x3A404A90, inactiveDropColor = 0x00000080, inactiveEdgeSize = 1, bool:rightToLeft = true, bool:enableBursts = true, bool:usePredicates = true, bool:showInactiveWhenZero = false)
{
    if (!IsPlayerConnected(playerid)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_CONFIG,
                  PR_UINT8,  _:enabled,
                  PR_UINT8,  clockSource & 0xFF,
                  PR_UINT8,  inactivePolicy & 0xFF,
                  PR_UINT32, inactiveColor,
                  PR_UINT32, inactiveDropColor,
                  PR_UINT8,  inactiveEdgeSize & 0xFF,
                  PR_UINT8,  _:rightToLeft,
                  PR_UINT8,  _:enableBursts,
                  PR_UINT8,  _:usePredicates,
                  PR_UINT8,  _:showInactiveWhenZero
                 );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetPlayerWantedFXOverride(playerid, target, ttlMs, primary, secondary = 0xFF3333FF, dropColor = 0x000000DC, edgeSize = 2, waveform = WANTED_FX_WAVEFORM_POLICE_SIREN, scope = WANTED_FX_SCOPE_ALTERNATING_EVENODD, periodMs = 450, Float:dutyCycle = 0.5, Float:phaseStep = 0.1667, Float:minAlpha = 1.0, Float:maxAlpha = 1.0, Float:rainbowSpeedHz = 0.35, styleFlags = WANTED_FX_STYLE_DEFAULT_FLAGS)
{
    if (!IsPlayerConnected(playerid)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_SET_OVERRIDE,
                  PR_UINT8,  target & 0xFF,
                  PR_UINT32, ttlMs
                 );
    WriteWantedFXStyle(bs, primary, secondary, dropColor, edgeSize, waveform, scope, periodMs, dutyCycle, phaseStep, minAlpha, maxAlpha, rainbowSpeedHz, styleFlags);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ClearPlayerWantedFXOverride(playerid, target = WANTED_FX_TARGET_ALL_AND_BURST)
{
    if (!IsPlayerConnected(playerid)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_CLEAR_OVERRIDE,
                  PR_UINT8,  target & 0xFF
                 );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock TriggerPlayerWantedFXBurst(playerid, burstType, overrideDurationMs = 0)
{
    if (!IsPlayerConnected(playerid)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_TRIGGER_BURST,
                  PR_UINT8,  burstType & 0xFF,
                  PR_UINT32, overrideDurationMs
                 );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetPlayerWantedFXTierStyle(playerid, tier, primary, secondary = 0xFF3333FF, dropColor = 0x000000DC, edgeSize = 2, waveform = WANTED_FX_WAVEFORM_SOLID, scope = WANTED_FX_SCOPE_ALL_ACTIVE, periodMs = 600, Float:dutyCycle = 0.5, Float:phaseStep = 0.1667, Float:minAlpha = 1.0, Float:maxAlpha = 1.0, Float:rainbowSpeedHz = 0.35, styleFlags = WANTED_FX_STYLE_OVERRIDE_DROP)
{
    if (!IsPlayerConnected(playerid) || tier < 1 || tier > 6) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_SET_TIER_STYLE,
                  PR_UINT8,  tier & 0xFF
                 );
    WriteWantedFXStyle(bs, primary, secondary, dropColor, edgeSize, waveform, scope, periodMs, dutyCycle, phaseStep, minAlpha, maxAlpha, rainbowSpeedHz, styleFlags);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock RequestPlayerWantedFXSnapshot(playerid, requestId = 1)
{
    if (!IsPlayerConnected(playerid)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
                  PR_UINT8,  EXTENDEDGAME_PACKET_ID,
                  PR_UINT16, playerid,
                  PR_UINT8,  EXTENDEDGAME_ACTION_WANTED_FX_GET_SNAPSHOT,
                  PR_UINT16, requestId & 0xFFFF
                 );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock GetPlayerHUDComponentColour(playerid, hudComponent, extra = 0) {
    if (!IsPlayerConnected(playerid)) return 0;
    switch (hudComponent) {
        case HUD_COMPONENT_AMMO:         return EXTGAME::PlayerHUDColourAmmo[playerid];
        case HUD_COMPONENT_WEAPONICON:   return EXTGAME::PlayerHUDColourWeaponIcon[playerid];
        case HUD_COMPONENT_HEALTH:       return EXTGAME::PlayerHUDColourHealth[playerid];
        case HUD_COMPONENT_OXYGEN:       return EXTGAME::PlayerHUDColourOxygen[playerid];
        case HUD_COMPONENT_ARMOUR:       return EXTGAME::PlayerHUDColourArmour[playerid];
        case HUD_COMPONENT_RADAR:        return EXTGAME::PlayerHUDColourRadar[playerid];
        case HUD_COMPONENT_CROSSHAIR:    return EXTGAME::PlayerHUDColourCrosshair[playerid];
        case HUD_COMPONENT_MONEY:        return EXTGAME::PlayerHUDColourMoney[playerid];
        case HUD_COMPONENT_LASERDOT:     return EXTGAME::PlayerHUDColourLaserDot[playerid];
        case HUD_COMPONENT_WANTED: {
            if (extra == WANTED_STAR_ALL) return EXTGAME::PlayerHUDColourWanted[playerid];
            if (extra >= 1 && extra <= MAX_WANTED_STARS) return EXTGAME::PlayerHUDColourWantedStars[playerid][extra - 1];
            if (extra == WANTED_STAR_INACTIVE) return EXTGAME::PlayerHUDColourWantedInactive[playerid];
            return 0;
        }
        case HUD_COMPONENT_RADIO:        return EXTGAME::PlayerHUDColourRadio[playerid];
        case HUD_COMPONENT_RADIO_TUNING: return EXTGAME::PlayerHUDColourRadioTuning[playerid];
        case HUD_COMPONENT_CLOCK:        return EXTGAME::PlayerHUDColourClock[playerid];
        case HUD_COMPONENT_MONEY_SYMBOL: return EXTGAME::PlayerHUDColourMoneySymbol[playerid];
    }
    return 0;
}

static stock EXTGAME::WantedStarToMask(star) {
    if (star == WANTED_STAR_ALL) return WANTED_STAR_MASK_ALL;
    if (star >= WANTED_STAR_1 && star <= WANTED_STAR_6) return (1 << (star - 1));
    return WANTED_STAR_MASK_NONE;
}

stock FlashPlayerWantedLevel(playerid, count = 1, intervalMs = 500, flashColor = 0x808080FF, starMask = WANTED_STAR_MASK_ALL, flags = WANTED_FLASH_FLAG_NONE) {
    if (!IsPlayerConnected(playerid)) return 0;
    new clampedMask = starMask & WANTED_STAR_MASK_ALL;
    if (clampedMask == WANTED_STAR_MASK_NONE) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_FLASH_WANTED_LEVEL,
        PR_UINT8, count,
        PR_UINT32, intervalMs,
        PR_UINT32, flashColor,
        PR_UINT8, clampedMask,
        PR_UINT8, flags & 0xFF
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock FlashPlayerWantedStars(playerid, starMask, count = 1, intervalMs = 500, flashColor = 0x808080FF, flags = WANTED_FLASH_FLAG_NONE) {
    return FlashPlayerWantedLevel(playerid, count, intervalMs, flashColor, starMask, flags);
}

stock FlashPlayerWantedStar(playerid, star, count = 1, intervalMs = 500, flashColor = 0x808080FF, flags = WANTED_FLASH_FLAG_NONE) {
    new mask = EXTGAME::WantedStarToMask(star);
    if (mask == WANTED_STAR_MASK_NONE) return 0;
    return FlashPlayerWantedLevel(playerid, count, intervalMs, flashColor, mask, flags);
}

stock StopPlayerWantedStarsFlash(playerid, starMask) {
    return FlashPlayerWantedLevel(playerid, 0, 0, 0, starMask, WANTED_FLASH_FLAG_NONE);
}

stock StopPlayerWantedStarFlash(playerid, star = WANTED_STAR_ALL) {
    new mask = EXTGAME::WantedStarToMask(star);
    if (mask == WANTED_STAR_MASK_NONE) return 0;
    return StopPlayerWantedStarsFlash(playerid, mask);
}

stock StopPlayerWantedLevelFlash(playerid) {
    return StopPlayerWantedStarsFlash(playerid, WANTED_STAR_MASK_ALL);
}

/**
 * Sets rotation and optional continuous spin animation for a global TextDraw for a specific player.
 *
 * @param playerid The player ID
 * @param textdrawid The global TextDraw ID (0 .. 2047)
 * @param angle Rotation angle in degrees (positive = clockwise)
 * @param pivotX X coordinate of rotation pivot (-1.0 = auto center, 0.0..1.0 = normalized, >1.0 = 640x480 space)
 * @param pivotY Y coordinate of rotation pivot (-1.0 = auto center, 0.0..1.0 = normalized, >1.0 = 640x480 space)
 * @param spinSpeed Continuous rotation speed in degrees per second (0.0 = static angle)
 */
stock SetTextDrawRotationForPlayer(playerid, Text:textdrawid, Float:angle, Float:pivotX = -1.0, Float:pivotY = -1.0, Float:spinSpeed = 0.0) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION,
        PR_UINT16, _:textdrawid,
        PR_UINT8, 0, // isPlayerTextDraw = 0
        PR_FLOAT, angle,
        PR_FLOAT, pivotX,
        PR_FLOAT, pivotY,
        PR_FLOAT, spinSpeed
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Sets rotation and optional continuous spin animation for a global TextDraw for all players.
 */
stock SetTextDrawRotation(Text:textdrawid, Float:angle, Float:pivotX = -1.0, Float:pivotY = -1.0, Float:spinSpeed = 0.0) {
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return 0;
    if (!EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled]) {
        EXTGAME::ActiveTextDrawRotationsCount++;
    }
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled] = true;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotAngle] = angle;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotX] = pivotX;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotY] = pivotY;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotSpinSpeed] = spinSpeed;

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            SetTextDrawRotationForPlayer(i, textdrawid, angle, pivotX, pivotY, spinSpeed);
        }
    }
    return 1;
}

/**
 * Resets rotation of a global TextDraw for a specific player.
 */
stock ResetTextDrawRotationForPlayer(playerid, Text:textdrawid) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION,
        PR_UINT16, _:textdrawid,
        PR_UINT8, 0 // isPlayerTextDraw = 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Resets rotation of a global TextDraw for all players.
 */
stock ResetTextDrawRotation(Text:textdrawid) {
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return 0;
    if (EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled]) {
        EXTGAME::ActiveTextDrawRotationsCount--;
    }
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled] = false;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotAngle] = 0.0;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotX] = -1.0;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotY] = -1.0;
    EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotSpinSpeed] = 0.0;

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            ResetTextDrawRotationForPlayer(i, textdrawid);
        }
    }
    return 1;
}

/**
 * Sets rotation and optional continuous spin animation for a Player TextDraw.
 */
stock SetPlayerTextDrawRotation(playerid, PlayerText:textdrawid, Float:angle, Float:pivotX = -1.0, Float:pivotY = -1.0, Float:spinSpeed = 0.0) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_PLAYER_TEXT_DRAWS) return 0;

    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotEnabled] = true;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotAngle] = angle;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotX] = pivotX;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotY] = pivotY;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotSpinSpeed] = spinSpeed;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_TEXTDRAW_ROTATION,
        PR_UINT16, _:textdrawid,
        PR_UINT8, 1, // isPlayerTextDraw = 1
        PR_FLOAT, angle,
        PR_FLOAT, pivotX,
        PR_FLOAT, pivotY,
        PR_FLOAT, spinSpeed
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Resets rotation of a Player TextDraw.
 */
stock ResetPlayerTextDrawRotation(playerid, PlayerText:textdrawid) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_PLAYER_TEXT_DRAWS) return 0;

    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotEnabled] = false;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotAngle] = 0.0;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotX] = -1.0;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotY] = -1.0;
    EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotSpinSpeed] = 0.0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_TEXTDRAW_ROTATION,
        PR_UINT16, _:textdrawid,
        PR_UINT8, 1 // isPlayerTextDraw = 1
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Returns true if a global TextDraw has active rotation.
 */
stock bool:IsTextDrawRotated(Text:textdrawid) {
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return false;
    return EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled];
}

/**
 * Retrieves the global TextDraw rotation parameters.
 */
stock GetTextDrawRotation(Text:textdrawid, &Float:angle, &Float:pivotX, &Float:pivotY, &Float:spinSpeed) {
    if (_:textdrawid < 0 || _:textdrawid >= MAX_TEXT_DRAWS) return 0;
    angle = EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotAngle];
    pivotX = EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotX];
    pivotY = EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotPivotY];
    spinSpeed = EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotSpinSpeed];
    return EXTGAME::GlobalTextDrawRotation[_:textdrawid][tdRotEnabled] ? 1 : 0;
}

/**
 * Returns true if a Player TextDraw has active rotation.
 */
stock bool:IsPlayerTextDrawRotated(playerid, PlayerText:textdrawid) {
    if (!IsPlayerConnected(playerid)) return false;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_PLAYER_TEXT_DRAWS) return false;
    return EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotEnabled];
}

/**
 * Retrieves the Player TextDraw rotation parameters.
 */
stock GetPlayerTextDrawRotation(playerid, PlayerText:textdrawid, &Float:angle, &Float:pivotX, &Float:pivotY, &Float:spinSpeed) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (_:textdrawid < 0 || _:textdrawid >= MAX_PLAYER_TEXT_DRAWS) return 0;
    angle = EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotAngle];
    pivotX = EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotX];
    pivotY = EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotPivotY];
    spinSpeed = EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotSpinSpeed];
    return EXTGAME::PlayerTextDrawRotation[playerid][_:textdrawid][tdRotEnabled] ? 1 : 0;
}

/*
 * =============================================================================
 * Custom Water Zones Functions
 * =============================================================================
 */

/**
 * Creates or updates a custom water zone for a specific player.
 */
stock CreateWaterZoneForPlayer(playerid, zoneid, Float:minX, Float:minY, Float:maxX, Float:maxY, Float:level, Float:bottomZ = -100.0) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_CREATE_WATER_ZONE,
        PR_UINT16, zoneid,
        PR_FLOAT, minX,
        PR_FLOAT, minY,
        PR_FLOAT, maxX,
        PR_FLOAT, maxY,
        PR_FLOAT, level,
        PR_FLOAT, bottomZ
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Creates a global custom water zone for all players.
 * Returns the created zone ID (0..MAX_WATER_ZONES-1), or INVALID_WATER_ZONE on failure.
 */
stock CreateWaterZone(Float:minX, Float:minY, Float:maxX, Float:maxY, Float:level, Float:bottomZ = -100.0) {
    new zoneid = INVALID_WATER_ZONE;
    for (new i = 0; i < MAX_WATER_ZONES; i++) {
        if (!EXTGAME::GlobalWaterZones[i][wzActive]) {
            zoneid = i;
            break;
        }
    }
    if (zoneid == INVALID_WATER_ZONE) return INVALID_WATER_ZONE;

    EXTGAME::ActiveWaterZonesCount++;
    EXTGAME::GlobalWaterZones[zoneid][wzActive] = true;
    EXTGAME::GlobalWaterZones[zoneid][wzMinX] = (minX < maxX) ? minX : maxX;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxX] = (minX > maxX) ? minX : maxX;
    EXTGAME::GlobalWaterZones[zoneid][wzMinY] = (minY < maxY) ? minY : maxY;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxY] = (minY > maxY) ? minY : maxY;
    EXTGAME::GlobalWaterZones[zoneid][wzLevel] = level;
    EXTGAME::GlobalWaterZones[zoneid][wzBottomZ] = (bottomZ < level) ? bottomZ : (level - 5.0);

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            CreateWaterZoneForPlayer(i, zoneid, minX, minY, maxX, maxY, level, bottomZ);
        }
    }
    return zoneid;
}

/**
 * Changes the level of a custom water zone for a specific player.
 */
stock SetWaterZoneLevelForPlayer(playerid, zoneid, Float:level) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_WATER_ZONE_LEVEL,
        PR_UINT16, zoneid,
        PR_FLOAT, level
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Changes the level of a global custom water zone for all players.
 */
stock SetWaterZoneLevel(zoneid, Float:level) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES || !EXTGAME::GlobalWaterZones[zoneid][wzActive]) return 0;
    EXTGAME::GlobalWaterZones[zoneid][wzLevel] = level;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            SetWaterZoneLevelForPlayer(i, zoneid, level);
        }
    }
    return 1;
}

/**
 * Resizes / moves a custom water zone for a specific player.
 */
stock SetWaterZoneCoordsForPlayer(playerid, zoneid, Float:minX, Float:minY, Float:maxX, Float:maxY, Float:level, Float:bottomZ = -100.0) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_WATER_ZONE_COORDS,
        PR_UINT16, zoneid,
        PR_FLOAT, minX,
        PR_FLOAT, minY,
        PR_FLOAT, maxX,
        PR_FLOAT, maxY,
        PR_FLOAT, level,
        PR_FLOAT, bottomZ
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Resizes / moves a global custom water zone for all players.
 */
stock SetWaterZoneCoords(zoneid, Float:minX, Float:minY, Float:maxX, Float:maxY, Float:level, Float:bottomZ = -100.0) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES || !EXTGAME::GlobalWaterZones[zoneid][wzActive]) return 0;
    EXTGAME::GlobalWaterZones[zoneid][wzMinX] = (minX < maxX) ? minX : maxX;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxX] = (minX > maxX) ? minX : maxX;
    EXTGAME::GlobalWaterZones[zoneid][wzMinY] = (minY < maxY) ? minY : maxY;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxY] = (minY > maxY) ? minY : maxY;
    EXTGAME::GlobalWaterZones[zoneid][wzLevel] = level;
    EXTGAME::GlobalWaterZones[zoneid][wzBottomZ] = (bottomZ < level) ? bottomZ : (level - 5.0);

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            SetWaterZoneCoordsForPlayer(i, zoneid, minX, minY, maxX, maxY, level, bottomZ);
        }
    }
    return 1;
}

/**
 * Destroys a custom water zone for a specific player.
 */
stock DestroyWaterZoneForPlayer(playerid, zoneid) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_DESTROY_WATER_ZONE,
        PR_UINT16, zoneid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Destroys a global custom water zone for all players.
 */
stock DestroyWaterZone(zoneid) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES || !EXTGAME::GlobalWaterZones[zoneid][wzActive]) return 0;
    EXTGAME::ActiveWaterZonesCount--;
    EXTGAME::GlobalWaterZones[zoneid][wzActive] = false;
    EXTGAME::GlobalWaterZones[zoneid][wzMinX] = 0.0;
    EXTGAME::GlobalWaterZones[zoneid][wzMinY] = 0.0;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxX] = 0.0;
    EXTGAME::GlobalWaterZones[zoneid][wzMaxY] = 0.0;
    EXTGAME::GlobalWaterZones[zoneid][wzLevel] = 0.0;
    EXTGAME::GlobalWaterZones[zoneid][wzBottomZ] = -100.0;

    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            DestroyWaterZoneForPlayer(i, zoneid);
        }
    }
    return 1;
}

/**
 * Returns true if a water zone ID is active.
 */
stock bool:IsValidWaterZone(zoneid) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES) return false;
    return EXTGAME::GlobalWaterZones[zoneid][wzActive];
}

/**
 * Gets the water level of a custom water zone.
 */
stock GetWaterZoneLevel(zoneid, &Float:level) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES || !EXTGAME::GlobalWaterZones[zoneid][wzActive]) return 0;
    level = EXTGAME::GlobalWaterZones[zoneid][wzLevel];
    return 1;
}

/**
 * Gets the coordinates and bounds of a custom water zone.
 */
stock GetWaterZoneCoords(zoneid, &Float:minX, &Float:minY, &Float:maxX, &Float:maxY, &Float:level, &Float:bottomZ) {
    if (zoneid < 0 || zoneid >= MAX_WATER_ZONES || !EXTGAME::GlobalWaterZones[zoneid][wzActive]) return 0;
    minX = EXTGAME::GlobalWaterZones[zoneid][wzMinX];
    minY = EXTGAME::GlobalWaterZones[zoneid][wzMinY];
    maxX = EXTGAME::GlobalWaterZones[zoneid][wzMaxX];
    maxY = EXTGAME::GlobalWaterZones[zoneid][wzMaxY];
    level = EXTGAME::GlobalWaterZones[zoneid][wzLevel];
    bottomZ = EXTGAME::GlobalWaterZones[zoneid][wzBottomZ];
    return 1;
}

/*
 * =============================================================================
 * Vision Controls
 * =============================================================================
 */
stock ToggleNightVision(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerNightVision[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_NIGHT_VISION,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ToggleNightVisionForAll(bool:toggle) {
    EXTGAME::GlobalNightVision = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) ToggleNightVision(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerNightVision(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerNightVision[playerid];
}

stock ToggleThermalVision(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerThermalVision[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_THERMAL_VISION,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ToggleThermalVisionForAll(bool:toggle) {
    EXTGAME::GlobalThermalVision = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) ToggleThermalVision(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerThermalVision(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerThermalVision[playerid];
}

/*
 * =============================================================================
 * Weapon Reload Mechanics
 * =============================================================================
 */
stock SetPlayerNoReload(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerNoReload[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_NO_RELOAD,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetPlayerNoReloadForAll(bool:toggle) {
    EXTGAME::GlobalNoReload = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) SetPlayerNoReload(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerNoReload(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerNoReload[playerid];
}

stock TogglePlayerSwitchReload(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerSwitchReload[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_SWITCH_RELOAD,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock TogglePlayerSwitchReloadForAll(bool:toggle) {
    EXTGAME::GlobalSwitchReload = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) TogglePlayerSwitchReload(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerSwitchReload(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerSwitchReload[playerid];
}

stock ToggleQuickReloadForPlayer(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerQuickReload[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_QUICK_RELOAD,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ToggleQuickReloadForAll(bool:toggle) {
    EXTGAME::GlobalQuickReload = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) ToggleQuickReloadForPlayer(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerQuickReload(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerQuickReload[playerid];
}

/*
 * =============================================================================
 * Physics & Movement Controls
 * =============================================================================
 */
stock TogglePlayerInfiniteOxygen(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerInfiniteOxygen[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_INFINITE_OXYGEN,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock TogglePlayerInfiniteOxygenForAll(bool:toggle) {
    EXTGAME::GlobalInfiniteOxygen = toggle;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) TogglePlayerInfiniteOxygen(i, toggle);
    }
    return 1;
}

stock bool:GetPlayerInfiniteOxygen(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerInfiniteOxygen[playerid];
}

static stock _SendPlayerPedAnimsPacket(recipient, targetid, mode) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, recipient,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_PLAYER_PED_ANIMS,
        PR_UINT16, targetid,
        PR_UINT8, mode
    );
    PR_SendPacket(bs, recipient, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
}

stock SetPlayerPedAnims(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    new mode = toggle ? 1 : 2;
    EXTGAME::PlayerPedAnims[playerid] = mode;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) {
            _SendPlayerPedAnimsPacket(i, playerid, mode);
        }
    }
    return 1;
}

stock GetPlayerPedAnims(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    return EXTGAME::PlayerPedAnims[playerid];
}

stock TogglePlayerCursor(playerid, bool:toggle) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerCursor[playerid] = toggle;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_CURSOR,
        PR_UINT8, toggle ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock bool:GetCursorState(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerCursor[playerid];
}

/*
 * =============================================================================
 * Plane Radar Altimeter Color (Hexadecimal RGBA)
 * =============================================================================
 */
stock SetPlaneRadarColor(playerid, color, g = -1, b = -1, a = -1) {
    if (!IsPlayerConnected(playerid)) return 0;
    new hexColor = color;
    if (g != -1 && b != -1 && a != -1) {
        hexColor = ((color & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
    }
    EXTGAME::PlayerPlaneRadarColor[playerid] = hexColor;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_PLANE_RADAR_COLOR,
        PR_UINT32, hexColor
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetPlaneRadarColorForAll(color, g = -1, b = -1, a = -1) {
    new hexColor = color;
    if (g != -1 && b != -1 && a != -1) {
        hexColor = ((color & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
    }
    EXTGAME::GlobalPlaneRadarColor = hexColor;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) SetPlaneRadarColor(i, hexColor);
    }
    return 1;
}

stock GetPlaneRadarColor(playerid) {
    if (!IsPlayerConnected(playerid)) return 0xFFFFFFFF;
    return EXTGAME::PlayerPlaneRadarColor[playerid];
}

/*
 * =============================================================================
 * Sun Color Controls (Hexadecimal RGBA)
 * =============================================================================
 */
stock SetPlayerSunColor(playerid, coreColor, coronaColor = -1) {
    if (!IsPlayerConnected(playerid)) return 0;
    if (coronaColor == -1) coronaColor = coreColor;
    EXTGAME::PlayerSunColorSet[playerid] = true;
    EXTGAME::PlayerSunCoreColor[playerid] = coreColor;
    EXTGAME::PlayerSunCoronaColor[playerid] = coronaColor;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_SUN_COLOR,
        PR_UINT32, coreColor,
        PR_UINT32, coronaColor
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetSunColorForAll(coreColor, coronaColor = -1) {
    if (coronaColor == -1) coronaColor = coreColor;
    EXTGAME::GlobalSunColorSet = true;
    EXTGAME::GlobalSunCoreColor = coreColor;
    EXTGAME::GlobalSunCoronaColor = coronaColor;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) SetPlayerSunColor(i, coreColor, coronaColor);
    }
    return 1;
}

stock ResetPlayerSunColor(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerSunColorSet[playerid] = false;
    EXTGAME::PlayerSunCoreColor[playerid] = 0xFFFFFFFF;
    EXTGAME::PlayerSunCoronaColor[playerid] = 0xFFFFFFFF;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_SUN_COLOR
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ResetSunColorForAll() {
    EXTGAME::GlobalSunColorSet = false;
    EXTGAME::GlobalSunCoreColor = 0xFFFFFFFF;
    EXTGAME::GlobalSunCoronaColor = 0xFFFFFFFF;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) ResetPlayerSunColor(i);
    }
    return 1;
}

stock bool:GetPlayerSunColor(playerid, &coreColor, &coronaColor) {
    if (!IsPlayerConnected(playerid)) return false;
    coreColor = EXTGAME::PlayerSunCoreColor[playerid];
    coronaColor = EXTGAME::PlayerSunCoronaColor[playerid];
    return EXTGAME::PlayerSunColorSet[playerid];
}

/*
 * =============================================================================
 * Moon Color Controls (Hexadecimal RGBA)
 * =============================================================================
 */
stock SetPlayerMoonColor(playerid, color) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerMoonColorSet[playerid] = true;
    EXTGAME::PlayerMoonColor[playerid] = color;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_MOON_COLOR,
        PR_UINT32, color
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock SetMoonColorForAll(color) {
    EXTGAME::GlobalMoonColorSet = true;
    EXTGAME::GlobalMoonColor = color;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) SetPlayerMoonColor(i, color);
    }
    return 1;
}

stock ResetPlayerMoonColor(playerid) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerMoonColorSet[playerid] = false;
    EXTGAME::PlayerMoonColor[playerid] = 0xFFFFFFFF;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_MOON_COLOR
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ResetMoonColorForAll() {
    EXTGAME::GlobalMoonColorSet = false;
    EXTGAME::GlobalMoonColor = 0xFFFFFFFF;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) ResetPlayerMoonColor(i);
    }
    return 1;
}

stock bool:GetPlayerMoonColor(playerid, &color) {
    if (!IsPlayerConnected(playerid)) return false;
    color = EXTGAME::PlayerMoonColor[playerid];
    return EXTGAME::PlayerMoonColorSet[playerid];
}

/*
 * =============================================================================
 * Vehicle Blur Motion Controls
 * =============================================================================
 */
stock TogglePlayerVehicleBlur(playerid, bool:toggle, intensity = 36) {
    if (!IsPlayerConnected(playerid)) return 0;
    EXTGAME::PlayerVehicleBlur[playerid] = toggle;
    EXTGAME::PlayerVehicleBlurIntensity[playerid] = intensity;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, playerid,
        PR_UINT8, EXTENDEDGAME_ACTION_TOGGLE_VEHICLE_BLUR,
        PR_UINT8, toggle ? 1 : 0,
        PR_UINT8, intensity
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock ToggleVehicleBlurForAll(bool:toggle, intensity = 36) {
    EXTGAME::GlobalVehicleBlur = toggle;
    EXTGAME::GlobalVehicleBlurIntensity = intensity;
    for (new i = 0; i < MAX_PLAYERS; i++) {
        if (IsPlayerConnected(i)) TogglePlayerVehicleBlur(i, toggle, intensity);
    }
    return 1;
}

stock bool:GetPlayerVehicleBlur(playerid, &intensity = 0) {
    if (!IsPlayerConnected(playerid)) return false;
    intensity = EXTGAME::PlayerVehicleBlurIntensity[playerid];
    return EXTGAME::PlayerVehicleBlur[playerid];
}

/*
 * =============================================================================
 * Pause Menu Tracking
 * =============================================================================
 */
forward OnPlayerOpenPauseMenu(playerid);
forward OnPlayerClosePauseMenu(playerid);
forward OnPlayerEnterPauseSubmenu(playerid, from, to);

stock bool:IsPlayerInPauseMenu(playerid) {
    if (!IsPlayerConnected(playerid)) return false;
    return EXTGAME::PlayerInPauseMenu[playerid];
}

/*
 * =============================================================================
 * HUD Colour Functions
 * =============================================================================
 */
stock SetPlayerHUDComponentColor(playerid, componentid, colour, extra = 0) {
    new hudComp = 0;
    switch (componentid) {
        case HUD_COLOUR_MONEY:          hudComp = HUD_COMPONENT_MONEY;
        case HUD_COLOUR_ARMOUR:         hudComp = HUD_COMPONENT_ARMOUR;
        case HUD_COLOUR_HEALTH:         hudComp = HUD_COMPONENT_HEALTH;
        case HUD_COLOUR_BREATH:         hudComp = HUD_COMPONENT_OXYGEN;
        case HUD_COLOUR_AMMO:           hudComp = HUD_COMPONENT_AMMO;
        case HUD_COLOUR_WANTED:         hudComp = HUD_COMPONENT_WANTED;
        case HUD_COLOUR_RADIO:          hudComp = HUD_COMPONENT_RADIO;
        case HUD_COLOUR_RADIO_TUNING:   hudComp = HUD_COMPONENT_RADIO_TUNING;
        case HUD_COLOUR_CLOCK:          hudComp = HUD_COMPONENT_CLOCK;
        case HUD_COLOUR_MONEY_SYMBOL:   hudComp = HUD_COMPONENT_MONEY_SYMBOL;
        default: return 0;
    }
    return SetPlayerHUDComponentsColour(playerid, hudComp, colour, extra);
}

stock GetPlayerHUDComponentColor(playerid, componentid, extra = 0) {
    new hudComp = 0;
    switch (componentid) {
        case HUD_COLOUR_MONEY:          hudComp = HUD_COMPONENT_MONEY;
        case HUD_COLOUR_ARMOUR:         hudComp = HUD_COMPONENT_ARMOUR;
        case HUD_COLOUR_HEALTH:         hudComp = HUD_COMPONENT_HEALTH;
        case HUD_COLOUR_BREATH:         hudComp = HUD_COMPONENT_OXYGEN;
        case HUD_COLOUR_AMMO:           hudComp = HUD_COMPONENT_AMMO;
        case HUD_COLOUR_WANTED:         hudComp = HUD_COMPONENT_WANTED;
        case HUD_COLOUR_RADIO:          hudComp = HUD_COMPONENT_RADIO;
        case HUD_COLOUR_RADIO_TUNING:   hudComp = HUD_COMPONENT_RADIO_TUNING;
        case HUD_COLOUR_CLOCK:          hudComp = HUD_COMPONENT_CLOCK;
        case HUD_COLOUR_MONEY_SYMBOL:   hudComp = HUD_COMPONENT_MONEY_SYMBOL;
        default: return 0;
    }
    return GetPlayerHUDComponentColour(playerid, hudComp, extra);
}

/*
 * =============================================================================
 * Automatic Server-Side Hooks (ALS Chaining)
 * =============================================================================
 */

// 1. Hook OnPlayerStreamIn: Auto-sync outfit and physics attributes when playerid streams in for forplayerid
public OnPlayerStreamIn(playerid, forplayerid) {
    if (playerid >= 0 && playerid < MAX_PLAYERS && forplayerid >= 0 && forplayerid < MAX_PLAYERS &&
        IsPlayerConnected(playerid) && IsPlayerConnected(forplayerid)) {
        _SyncExtGameActorState(playerid, forplayerid);
    }
    #if defined EXTG_OnPlayerStreamIn
        return EXTG_OnPlayerStreamIn(playerid, forplayerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerStreamIn
    #undef OnPlayerStreamIn
#else
    #define _ALS_OnPlayerStreamIn
#endif
#define OnPlayerStreamIn EXTG_OnPlayerStreamIn
#if defined EXTG_OnPlayerStreamIn
    forward EXTG_OnPlayerStreamIn(playerid, forplayerid);
#endif

// 2. Hook OnPlayerSpawn: Auto-sync when playerid spawns with Model 0
public OnPlayerSpawn(playerid) {
    if (!EXTGAME::PlayerHasPlugin[playerid]) {
        // Re-ping in case client was slow to load or connect
        CheckPlayerExtendedGame(playerid, 0);
    } else {
        _SyncPlayerExtendedGameSettings(playerid);
    }

    if (IsPlayerConnected(playerid)) {
        _SendPlayerBikeState(playerid, playerid);
        _SendPlayerFireProofState(playerid, playerid);
        for (new i = 0; i < MAX_PLAYERS; i++) {
            if (i != playerid && IsPlayerConnected(i) && _IsPlayerStreamedIn(playerid, i)) {
                _SendPlayerBikeState(i, playerid);
                _SendPlayerFireProofState(i, playerid);
            }
        }
    }

    if (GetPlayerSkin(playerid) == 0) {
        if (EXTGAME::PlayerCJActive[playerid]) {
            SyncPlayerCJ(playerid);
        } else {
            // Apply singleplayer default clothes
            ResetPlayerCJClothes(-1, playerid, true, true);
        }
    }
    #if defined EXTG_OnPlayerSpawn
        return EXTG_OnPlayerSpawn(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerSpawn
    #undef OnPlayerSpawn
#else
    #define _ALS_OnPlayerSpawn
#endif
#define OnPlayerSpawn EXTG_OnPlayerSpawn
#if defined EXTG_OnPlayerSpawn
    forward EXTG_OnPlayerSpawn(playerid);
#endif

enum E_EXTGAME_PBAR_INFO {
    bool:ePBarActive,
    bool:ePBarVisible,
    Float:ePBarX,
    Float:ePBarY,
    Float:ePBarWidth,
    Float:ePBarHeight,
    Float:ePBarValue,
    Float:ePBarMaxValue,
    Float:ePBarMinValue,
    ePBarDirection,
    ePBarColour,
    ePBarFillColourEnd,
    ePBarBgColour,
    ePBarBorderColour,
    Float:ePBarBorderSize,
    ePBarFlags,
    ePBarLabelColour,
    Float:ePBarLabelScale,
    ePBarLabelAlign,
    Float:ePBarRadialThickness,
    Float:ePBarRadialStartAngle,
    bool:ePBarRadialClockwise,
    Float:ePBarAutoFillRate,
    bool:ePBarAutoFillLoop,
    Float:ePBarBlinkInterval,
    Float:ePBarBlinkThreshold
};

static stock EXTGAME::ClientPBar[MAX_PLAYERS][MAX_CLIENT_PROGRESS_BARS][E_EXTGAME_PBAR_INFO];
static stock EXTGAME::ClientPBarLabel[MAX_PLAYERS][MAX_CLIENT_PROGRESS_BARS][64];

static stock EXTGAME::ResetClientPBars(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return;
    for (new ProgressBar:i = 0; _:i < MAX_CLIENT_PROGRESS_BARS; _:i++) {
        EXTGAME::ClientPBar[playerid][_:i][ePBarActive] = false;
        EXTGAME::ClientPBar[playerid][_:i][ePBarVisible] = false;
        EXTGAME::ClientPBar[playerid][_:i][ePBarFillColourEnd] = 0x2ECC71FF;
        EXTGAME::ClientPBar[playerid][_:i][ePBarLabelColour] = 0xFFFFFFFF;
        EXTGAME::ClientPBar[playerid][_:i][ePBarLabelScale] = 0.0;
        EXTGAME::ClientPBar[playerid][_:i][ePBarLabelAlign] = CLIENT_PROGRESS_BAR_ALIGN_CENTER;
        EXTGAME::ClientPBar[playerid][_:i][ePBarRadialThickness] = 0.0;
        EXTGAME::ClientPBar[playerid][_:i][ePBarRadialStartAngle] = -90.0;
        EXTGAME::ClientPBar[playerid][_:i][ePBarRadialClockwise] = true;
        EXTGAME::ClientPBar[playerid][_:i][ePBarAutoFillRate] = 20.0;
        EXTGAME::ClientPBar[playerid][_:i][ePBarAutoFillLoop] = false;
        EXTGAME::ClientPBar[playerid][_:i][ePBarBlinkInterval] = 0.5;
        EXTGAME::ClientPBar[playerid][_:i][ePBarBlinkThreshold] = -1.0;
        EXTGAME::ClientPBarLabel[playerid][_:i][0] = EOS;
    }
}

// 3. Hook OnPlayerDisconnect: Purge server state & notify clients
public OnPlayerDisconnect(playerid, reason) {
    ResetPlayerCJData(playerid);
    EXTGAME::ResetPlayerTrafficLightCache(playerid);
    EXTGAME::PlayerHasPlugin[playerid] = false;
    EXTGAME::ResetClientPBars(playerid);
    EXTGAME::PlayerPluginVersion[playerid] = 0;
    EXTGAME::PlayerPluginChecked[playerid] = false;

    EXTGAME::PlayerAircraftHeightLimit[playerid] = EXTGAME::GlobalAircraftHeightLimit;
    EXTGAME::PlayerJetpackHeightLimit[playerid]  = EXTGAME::GlobalJetpackHeightLimit;
    EXTGAME::PlayerJetpackOffsetX[playerid]      = EXTGAME::GlobalJetpackOffsetX;
    EXTGAME::PlayerJetpackOffsetY[playerid]      = EXTGAME::GlobalJetpackOffsetY;
    EXTGAME::PlayerJetpackOffsetZ[playerid]      = EXTGAME::GlobalJetpackOffsetZ;
    EXTGAME::PlayerJetpackRotAngle[playerid]     = EXTGAME::GlobalJetpackRotAngle;
    EXTGAME::PlayerJetpackRotAxisX[playerid]     = EXTGAME::GlobalJetpackRotAxisX;
    EXTGAME::PlayerJetpackRotAxisY[playerid]     = EXTGAME::GlobalJetpackRotAxisY;
    EXTGAME::PlayerJetpackRotAxisZ[playerid]     = EXTGAME::GlobalJetpackRotAxisZ;
    EXTGAME::PlayerKnockOffBike[playerid]        = EXTGAME::GlobalKnockOffBike;
    EXTGAME::PlayerFireProof[playerid]           = EXTGAME::GlobalFireProof;
    EXTGAME::PlayerInfiniteSprint[playerid]      = EXTGAME::GlobalInfiniteSprint;
    EXTGAME::PlayerSunEnabled[playerid]          = EXTGAME::GlobalSunEnabled;

    EXTGAME::PlayerMoonEnabled[playerid]         = EXTGAME::GlobalMoonEnabled;
    EXTGAME::PlayerStarsEnabled[playerid]        = EXTGAME::GlobalStarsEnabled;
    EXTGAME::PlayerLowCloudsEnabled[playerid]    = EXTGAME::GlobalLowCloudsEnabled;
    EXTGAME::PlayerFluffyCloudsEnabled[playerid] = EXTGAME::GlobalFluffyCloudsEnabled;
    EXTGAME::PlayerRainbowEnabled[playerid]      = EXTGAME::GlobalRainbowEnabled;
    EXTGAME::PlayerWaterLevelSet[playerid]       = EXTGAME::GlobalWaterLevelSet;
    EXTGAME::PlayerWaterLevel[playerid]          = EXTGAME::GlobalWaterLevel;
    EXTGAME::PlayerWaterIncludeNonSea[playerid]  = EXTGAME::GlobalWaterIncludeNonSea;
    EXTGAME::PlayerWaterIncludeSea[playerid]     = EXTGAME::GlobalWaterIncludeSea;
    EXTGAME::PlayerWaterIncludeOutside[playerid] = EXTGAME::GlobalWaterIncludeOutside;
    EXTGAME::PlayerWaterWaveHeight[playerid]     = EXTGAME::GlobalWaterWaveHeight;
    EXTGAME::PlayerHUDComponents[playerid]       = EXTGAME::GlobalHUDComponents;
    EXTGAME::PlayerHUDColourAmmo[playerid]       = EXTGAME::GlobalHUDColours[0];
    EXTGAME::PlayerHUDColourWeaponIcon[playerid] = EXTGAME::GlobalHUDColours[1];
    EXTGAME::PlayerHUDColourHealth[playerid]      = EXTGAME::GlobalHUDColours[2];
    EXTGAME::PlayerHUDColourOxygen[playerid]      = EXTGAME::GlobalHUDColours[3];
    EXTGAME::PlayerHUDColourArmour[playerid]      = EXTGAME::GlobalHUDColours[4];
    EXTGAME::PlayerHUDColourRadar[playerid]       = EXTGAME::GlobalHUDColours[5];
    EXTGAME::PlayerHUDColourCrosshair[playerid]   = EXTGAME::GlobalHUDColours[6];
    EXTGAME::PlayerHUDColourMoney[playerid]       = EXTGAME::GlobalHUDColours[7];
    EXTGAME::PlayerHUDColourLaserDot[playerid]    = EXTGAME::GlobalHUDColours[8];
    EXTGAME::PlayerHUDColourWanted[playerid]      = EXTGAME::GlobalHUDColours[9];
    EXTGAME::PlayerHUDColourRadio[playerid]       = EXTGAME::GlobalHUDColours[10];
    EXTGAME::PlayerHUDColourRadioTuning[playerid] = EXTGAME::GlobalHUDColours[11];
    EXTGAME::PlayerHUDColourClock[playerid]       = EXTGAME::GlobalHUDColours[12];
    EXTGAME::PlayerHUDColourMoneySymbol[playerid] = EXTGAME::GlobalHUDColours[13];

    EXTGAME::PlayerNightVision[playerid]          = EXTGAME::GlobalNightVision;
    EXTGAME::PlayerThermalVision[playerid]        = EXTGAME::GlobalThermalVision;
    EXTGAME::PlayerNoReload[playerid]             = EXTGAME::GlobalNoReload;
    EXTGAME::PlayerSwitchReload[playerid]         = EXTGAME::GlobalSwitchReload;
    EXTGAME::PlayerQuickReload[playerid]          = EXTGAME::GlobalQuickReload;
    EXTGAME::PlayerInfiniteOxygen[playerid]       = EXTGAME::GlobalInfiniteOxygen;
    EXTGAME::PlayerPedAnims[playerid]             = 0;
    EXTGAME::PlayerCursor[playerid]               = false;
    EXTGAME::PlayerPlaneRadarColor[playerid]      = EXTGAME::GlobalPlaneRadarColor;
    EXTGAME::PlayerSunColorSet[playerid]          = EXTGAME::GlobalSunColorSet;
    EXTGAME::PlayerSunCoreColor[playerid]         = EXTGAME::GlobalSunCoreColor;
    EXTGAME::PlayerSunCoronaColor[playerid]       = EXTGAME::GlobalSunCoronaColor;
    EXTGAME::PlayerMoonColorSet[playerid]         = EXTGAME::GlobalMoonColorSet;
    EXTGAME::PlayerMoonColor[playerid]            = EXTGAME::GlobalMoonColor;
    EXTGAME::PlayerVehicleBlur[playerid]          = EXTGAME::GlobalVehicleBlur;
    EXTGAME::PlayerVehicleBlurIntensity[playerid] = EXTGAME::GlobalVehicleBlurIntensity;
    EXTGAME::PlayerInPauseMenu[playerid]          = false;

    BroadcastClearPlayerCJCache(playerid);

    for (new _ptd = 0; _ptd < MAX_PLAYER_TEXT_DRAWS; _ptd++) {
        EXTGAME::PlayerTextDrawRotation[playerid][_ptd][tdRotEnabled] = false;
        EXTGAME::PlayerTextDrawRotation[playerid][_ptd][tdRotAngle] = 0.0;
        EXTGAME::PlayerTextDrawRotation[playerid][_ptd][tdRotPivotX] = -1.0;
        EXTGAME::PlayerTextDrawRotation[playerid][_ptd][tdRotPivotY] = -1.0;
        EXTGAME::PlayerTextDrawRotation[playerid][_ptd][tdRotSpinSpeed] = 0.0;
    }

    EXTGAME::PlayerHUDColourWantedInactive[playerid] = EXTGAME::GlobalHUDColourWantedInactive;
    for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
        EXTGAME::PlayerHUDColourWantedStars[playerid][starIdx] = EXTGAME::GlobalHUDColourWantedStars[starIdx];
    }
    #if defined EXTG_OnPlayerDisconnect
        return EXTG_OnPlayerDisconnect(playerid, reason);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect EXTG_OnPlayerDisconnect
#if defined EXTG_OnPlayerDisconnect
    forward EXTG_OnPlayerDisconnect(playerid, reason);
#endif

// 4. Hook OnIncomingPacket: Respond to client-side CJ_ACTION_REQUEST_SYNC fallback & HANDSHAKE_PONG
public OnIncomingPacket(playerid, packetid, BitStream:bs) {
    if (packetid == EXTENDEDGAME_PACKET_ID) {
        BS_SetReadOffset(bs, 8); // Ensure offset is at bit 8 (byte 1, payload after packetid)
        new targetid, actionid;
        BS_ReadValue(bs,
            PR_UINT16, targetid,
            PR_UINT8, actionid
        );
        if (actionid == CJ_ACTION_REQUEST_SYNC) {
            if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid)) {
                SyncPlayerCJForPlayer(targetid, playerid);
            }
            return 0; // Handled, discard packet
        } else if (actionid == CJ_ACTION_HANDSHAKE_PONG) {
            new magic, version, challenge;
            BS_ReadValue(bs,
                PR_UINT32, magic,
                PR_UINT16, version,
                PR_UINT32, challenge
            );
            if (magic == EXTENDEDGAME_HANDSHAKE_MAGIC) {
                new bool:wasInstalled = EXTGAME::PlayerHasPlugin[playerid];
                EXTGAME::PlayerHasPlugin[playerid] = true;
                EXTGAME::PlayerPluginVersion[playerid] = version;
                EXTGAME::PlayerPluginChecked[playerid] = true;

                // Send immediate Handshake ACK back to the client
                new BitStream:ack = BS_New();
                BS_WriteValue(ack,
                    PR_UINT8, EXTENDEDGAME_PACKET_ID,
                    PR_UINT16, playerid,
                    PR_UINT8, CJ_ACTION_HANDSHAKE_ACK,
                    PR_UINT32, challenge
                );
                PR_SendPacket(ack, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
                BS_Delete(ack);
                EXTGAME::ProbeTrafficLightCapability(playerid);

                if (!wasInstalled) {
                    printf("[ExtendedGame] Player %d confirmed BrownTurbo-ExtendedGame ASI (version 0x%04x).", playerid, version);
                    SetTimerEx("_DeferredSyncPlayerExtendedGame", 50, false, "i", playerid);

                    CallLocalFunction("OnPlayerExtendedGameCheck", "iii", playerid, true, version);
                }
            }
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_PAUSE_MENU_EVENT) {
            new eventType, fromPage, toPage;
            BS_ReadValue(bs,
                PR_UINT8, eventType,
                PR_UINT8, fromPage,
                PR_UINT8, toPage
            );
            if (eventType == PAUSE_MENU_EVENT_OPEN) {
                EXTGAME::PlayerInPauseMenu[playerid] = true;
                CallLocalFunction("OnPlayerOpenPauseMenu", "i", playerid);
            } else if (eventType == PAUSE_MENU_EVENT_CLOSE) {
                EXTGAME::PlayerInPauseMenu[playerid] = false;
                CallLocalFunction("OnPlayerClosePauseMenu", "i", playerid);
            } else if (eventType == PAUSE_MENU_EVENT_SUBMENU) {
                CallLocalFunction("OnPlayerEnterPauseSubmenu", "iii", playerid, fromPage, toPage);
            }
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_ROAD_STATUS_EVENT) {
            new status, closestNode;
            new Float:distanceToRoad, Float:roadAngle, Float:vehicleAngle;
            BS_ReadValue(bs,
                PR_UINT8, status,
                PR_INT32, closestNode,
                PR_FLOAT, distanceToRoad,
                PR_FLOAT, roadAngle,
                PR_FLOAT, vehicleAngle
            );
            CallLocalFunction("OnPlayerRoadStatusChange", "iifff", playerid, status, closestNode, distanceToRoad, roadAngle, vehicleAngle);
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_GPS_EVENT) {
            new eventType;
            new Float:remainingDistance;
            BS_ReadValue(bs,
                PR_UINT8, eventType,
                PR_FLOAT, remainingDistance
            );
            CallLocalFunction("OnPlayerGPSEvent", "iif", playerid, eventType, remainingDistance);
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_QUERY_TRAFFIC_RESP) {
            if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
            if (targetid != EXTENDEDGAME_TARGET_LOCAL_PLAYER && targetid != playerid) return 0;

            new unreadBits = 0;
            BS_GetNumberOfUnreadBits(bs, unreadBits);
            if (unreadBits < 232) return 0;

            new status, side, laneIndex, totalLanes;
            new Float:lateralDeviation, Float:targetX, Float:targetY, Float:targetZ, Float:inclineDeg;
            new isCustomRoad, customObjectId;
            new trafficLightDir = TRAFFIC_LIGHT_DIR_ALL;
            new trafficLightState = TRAFFIC_LIGHT_UNKNOWN;
            new movementAllowed, hasTrafficLight;
            BS_ReadValue(bs,
                PR_UINT8, status,
                PR_INT8, side,
                PR_UINT8, laneIndex,
                PR_UINT8, totalLanes,
                PR_FLOAT, lateralDeviation,
                PR_FLOAT, targetX,
                PR_FLOAT, targetY,
                PR_FLOAT, targetZ,
                PR_FLOAT, inclineDeg,
                PR_UINT8, isCustomRoad,
                PR_UINT32, customObjectId
            );
            BS_GetNumberOfUnreadBits(bs, unreadBits);
            if (unreadBits >= 32) {
                EXTGAME::PlayerTrafficLightConfirmed[playerid] = true;
                BS_ReadValue(bs,
                    PR_UINT8, trafficLightDir,
                    PR_UINT8, trafficLightState,
                    PR_UINT8, movementAllowed,
                    PR_UINT8, hasTrafficLight
                );
                if (trafficLightDir >= TRAFFIC_LIGHT_DIR_ALL && trafficLightDir <= TRAFFIC_LIGHT_DIR_PEDS) {
                    EXTGAME::PlayerTrafficLightState[playerid][trafficLightDir] = trafficLightState;
                    EXTGAME::PlayerTrafficLightAllowed[playerid][trafficLightDir] = (movementAllowed != 0);
                }
            }
            CallLocalFunction("OnPlayerTrafficQuery", "iiiiifffffiiiiii", playerid, status, side, laneIndex, totalLanes,
                lateralDeviation, targetX, targetY, targetZ, inclineDeg, (isCustomRoad != 0), customObjectId,
                trafficLightDir, trafficLightState, (movementAllowed != 0), (hasTrafficLight != 0));
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_RESP) {
            if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
            if (targetid != EXTENDEDGAME_TARGET_LOCAL_PLAYER && targetid != playerid) return 0;

            new unreadBits = 0;
            BS_GetNumberOfUnreadBits(bs, unreadBits);
            if (unreadBits < 56) return 0;

            new requestId, direction, trafficLightState, movementAllowed, isOverridden, isValid;
            BS_ReadValue(bs,
                PR_UINT16, requestId,
                PR_UINT8, direction,
                PR_UINT8, trafficLightState,
                PR_UINT8, movementAllowed,
                PR_UINT8, isOverridden,
                PR_UINT8, isValid
            );

            if (requestId == TRAFFIC_LIGHT_PROBE_REQ_ID) {
                EXTGAME::PlayerTrafficLightConfirmed[playerid] = true;
                if (isValid != 0 && direction >= TRAFFIC_LIGHT_DIR_ALL && direction <= TRAFFIC_LIGHT_DIR_PEDS) {
                    EXTGAME::PlayerTrafficLightState[playerid][direction] = trafficLightState;
                    EXTGAME::PlayerTrafficLightAllowed[playerid][direction] = (movementAllowed != 0);
                    EXTGAME::PlayerTrafficLightOverridden[playerid][direction] = (isOverridden != 0);
                }
                return 0;
            }

            if (requestId == 0) return 0;

            new matchedSlot = -1;
            for (new slot = 0; slot < MAX_PENDING_TRAFFIC_LIGHT_REQS; slot++) {
                if (EXTGAME::PendingTLReqId[playerid][slot] == requestId &&
                    EXTGAME::PendingTLReqDir[playerid][slot] == direction) {
                    matchedSlot = slot;
                    break;
                }
            }
            if (matchedSlot == -1) return 0;

            EXTGAME::PendingTLReqId[playerid][matchedSlot] = 0;
            EXTGAME::PlayerTrafficLightConfirmed[playerid] = true;

            if (isValid != 0 && direction >= TRAFFIC_LIGHT_DIR_ALL && direction <= TRAFFIC_LIGHT_DIR_PEDS) {
                EXTGAME::PlayerTrafficLightState[playerid][direction] = trafficLightState;
                EXTGAME::PlayerTrafficLightAllowed[playerid][direction] = (movementAllowed != 0);
                EXTGAME::PlayerTrafficLightOverridden[playerid][direction] = (isOverridden != 0);
            }

            CallLocalFunction("OnPlayerTrafficLightState", "iiiiiii",
                playerid, requestId, direction, trafficLightState,
                movementAllowed, isOverridden, isValid);
            return 0; // Handled, discard packet
        } else if (actionid == EXTENDEDGAME_ACTION_PBAR_RESP) {
            new ProgressBar:barid, validByte, visibleByte, direction, colour, fillColourEnd, bgColour, borderColour, Float:borderSize, flags;
            new labelColour, Float:labelScale, labelAlign, Float:x, Float:y, Float:width, Float:height;
            new Float:value, Float:displayValue, Float:maxValue, Float:minValue, labelLen, label[64];
            new Float:radialThickness = 0.0, Float:radialStartAngle = -90.0, radialClockwiseByte = 1;
            new Float:autoFillRate = 20.0, autoFillLoopByte = 0, Float:blinkInterval = 0.5, Float:blinkThreshold = -1.0;
            if (BS_ReadValue(bs,
            PR_UINT8, _:barid,
            PR_UINT8, validByte,
            PR_UINT8, visibleByte,
            PR_UINT8, direction,
            PR_UINT32, colour,
            PR_UINT32, fillColourEnd,
            PR_UINT32, bgColour,
            PR_UINT32, borderColour,
            PR_FLOAT, borderSize,
            PR_UINT8, flags,
            PR_UINT32, labelColour,
            PR_FLOAT, labelScale,
            PR_UINT8, labelAlign,
            PR_FLOAT, x,
            PR_FLOAT, y,
            PR_FLOAT, width,
            PR_FLOAT, height,
            PR_FLOAT, value,
            PR_FLOAT, displayValue,
            PR_FLOAT, maxValue,
            PR_FLOAT, minValue,
            PR_FLOAT, radialThickness,
            PR_FLOAT, radialStartAngle,
            PR_UINT8, radialClockwiseByte,
            PR_FLOAT, autoFillRate,
            PR_UINT8, autoFillLoopByte,
            PR_FLOAT, blinkInterval,
            PR_FLOAT, blinkThreshold,
            PR_UINT8, labelLen
            )) {
                if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS || labelLen > 63) return 0;
                new unreadBits;
                BS_GetNumberOfUnreadBits(bs, unreadBits);
                if (unreadBits < labelLen * 8) return 0;
                for (new c = 0; c < labelLen; c++) {
                    new ch;
                    if (!BS_ReadValue(bs, PR_UINT8, ch)) return 0;
                    label[c] = ch;
                }
                label[labelLen] = EOS;
                if (!EXTGAME_IsFiniteFloat(borderSize) || !EXTGAME_IsFiniteFloat(labelScale) ||
                    !EXTGAME_IsFiniteFloat(x) || !EXTGAME_IsFiniteFloat(y) ||
                    !EXTGAME_IsFiniteFloat(width) || !EXTGAME_IsFiniteFloat(height) ||
                    !EXTGAME_IsFiniteFloat(value) || !EXTGAME_IsFiniteFloat(displayValue) ||
                    !EXTGAME_IsFiniteFloat(maxValue) || !EXTGAME_IsFiniteFloat(minValue) ||
                    !EXTGAME_IsFiniteFloat(radialThickness) || !EXTGAME_IsFiniteFloat(radialStartAngle) ||
                    !EXTGAME_IsFiniteFloat(autoFillRate) || !EXTGAME_IsFiniteFloat(blinkInterval) ||
                    !EXTGAME_IsFiniteFloat(blinkThreshold)) return 0;
                if (validByte != 0) {
                    if (direction < 0 || direction > CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) return 0;
                    if (labelAlign < CLIENT_PROGRESS_BAR_ALIGN_CENTER || labelAlign > CLIENT_PROGRESS_BAR_ALIGN_RIGHT) return 0;
                    if (borderSize < 0.0 || borderSize > 8.0 || labelScale < 0.0 || labelScale > 3.0) return 0;
                    if (width <= 0.0 || height <= 0.0) return 0;
                    if (radialThickness < 0.0 || radialThickness > 320.0) return 0;
                    if (autoFillRate < -1000000.0 || autoFillRate > 1000000.0) return 0;
                    if (blinkInterval < 0.34) return 0;
                    new Float:rMin = 0.0;
                    if (flags & CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE) rMin = minValue;
                    if (!(maxValue > rMin)) return 0;
                }
                if (_:barid >= 0 && _:barid < MAX_CLIENT_PROGRESS_BARS) {
                    EXTGAME::ClientPBar[playerid][_:barid][ePBarActive] = (validByte != 0);
                    if (validByte != 0) {
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarVisible] = (visibleByte != 0);
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] = direction;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarColour] = colour;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarFillColourEnd] = fillColourEnd;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarBgColour] = bgColour;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderColour] = borderColour;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderSize] = borderSize;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] = flags;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelColour] = labelColour;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelScale] = labelScale;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelAlign] = labelAlign;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarX] = x;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarY] = y;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarWidth] = width;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarHeight] = height;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] = value;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue] = maxValue;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarMinValue] = minValue;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialThickness] = radialThickness;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialStartAngle] = radialStartAngle;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise] = (radialClockwiseByte != 0);
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillRate] = autoFillRate;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillLoop] = (autoFillLoopByte != 0);
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkInterval] = blinkInterval;
                        EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkThreshold] = blinkThreshold;
                        EXTGAME::ClientPBarLabel[playerid][_:barid][0] = EOS;
                        strcat(EXTGAME::ClientPBarLabel[playerid][_:barid], label, 64);
                    }
                }
                if (funcidx("OnPlayerProgressBarStyle") != -1) {
                    CallLocalFunction("OnPlayerProgressBarStyle", "iiiiiiiiiifiiffffffffffififfis", playerid, _:barid, validByte != 0, visibleByte != 0, direction, colour, fillColourEnd, bgColour, borderColour, borderSize, flags, labelColour, labelScale, labelAlign, x, y, width, height, value, displayValue, maxValue, minValue, radialThickness, radialStartAngle, radialClockwiseByte != 0, autoFillRate, autoFillLoopByte != 0, blinkInterval, blinkThreshold, label);
                }
            }
            return 0;
        }
    }
    #if defined EXTG_OnIncomingPacket
        return EXTG_OnIncomingPacket(playerid, packetid, BitStream:bs);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnIncomingPacket
    #undef OnIncomingPacket
#else
    #define _ALS_OnIncomingPacket
#endif
#define OnIncomingPacket EXTG_OnIncomingPacket
#if defined EXTG_OnIncomingPacket
    forward EXTG_OnIncomingPacket(playerid, packetid, BitStream:bs);
#endif

// Deferred synchronization callback executed 50ms after handshake to keep OnIncomingPacket lightweight
forward _DeferredSyncPlayerExtendedGame(playerid);
public _DeferredSyncPlayerExtendedGame(playerid) {
    if (!IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid])
        return 0;

    _SyncPlayerExtendedGameSettings(playerid);
    _SyncExtGameActorState(playerid, playerid);
    for (new _targetid = 0; _targetid < MAX_PLAYERS; _targetid++) {
        if (_targetid == playerid || !_IsPlayerStreamedIn(_targetid, playerid))
            continue;
        _SyncExtGameActorState(_targetid, playerid);
    }
    return 1;
}

// 5. Hook OnPlayerConnect: Initialize player state and start presence handshake
forward EXTG_OnPlayerPluginTimeout(playerid);
public EXTG_OnPlayerPluginTimeout(playerid) {
    if (IsPlayerConnected(playerid) && !EXTGAME::PlayerPluginChecked[playerid]) {
        EXTGAME::PlayerPluginChecked[playerid] = true;
        EXTGAME::PlayerHasPlugin[playerid] = false;
        EXTGAME::ResetClientPBars(playerid);
        CallLocalFunction("OnPlayerExtendedGameCheck", "iii", playerid, false, 0);
    }
    return 1;
}

static stock _InitPlayerExtendedGame(playerid) {
    ResetPlayerCJData(playerid);
    EXTGAME::ResetPlayerTrafficLightCache(playerid);
    EXTGAME::PlayerHasPlugin[playerid] = false;
    EXTGAME::ResetClientPBars(playerid);
    EXTGAME::PlayerPluginVersion[playerid] = 0;
    EXTGAME::PlayerPluginChecked[playerid] = false;

    EXTGAME::PlayerAircraftHeightLimit[playerid] = EXTGAME::GlobalAircraftHeightLimit;
    EXTGAME::PlayerJetpackHeightLimit[playerid]  = EXTGAME::GlobalJetpackHeightLimit;
    EXTGAME::PlayerJetpackOffsetX[playerid]      = EXTGAME::GlobalJetpackOffsetX;
    EXTGAME::PlayerJetpackOffsetY[playerid]      = EXTGAME::GlobalJetpackOffsetY;
    EXTGAME::PlayerJetpackOffsetZ[playerid]      = EXTGAME::GlobalJetpackOffsetZ;
    EXTGAME::PlayerJetpackRotAngle[playerid]     = EXTGAME::GlobalJetpackRotAngle;
    EXTGAME::PlayerJetpackRotAxisX[playerid]     = EXTGAME::GlobalJetpackRotAxisX;
    EXTGAME::PlayerJetpackRotAxisY[playerid]     = EXTGAME::GlobalJetpackRotAxisY;
    EXTGAME::PlayerJetpackRotAxisZ[playerid]     = EXTGAME::GlobalJetpackRotAxisZ;
    EXTGAME::PlayerKnockOffBike[playerid]        = EXTGAME::GlobalKnockOffBike;
    EXTGAME::PlayerFireProof[playerid]           = EXTGAME::GlobalFireProof;
    EXTGAME::PlayerInfiniteSprint[playerid]      = EXTGAME::GlobalInfiniteSprint;
    EXTGAME::PlayerSunEnabled[playerid]          = EXTGAME::GlobalSunEnabled;

    EXTGAME::PlayerMoonEnabled[playerid]         = EXTGAME::GlobalMoonEnabled;
    EXTGAME::PlayerStarsEnabled[playerid]        = EXTGAME::GlobalStarsEnabled;
    EXTGAME::PlayerLowCloudsEnabled[playerid]    = EXTGAME::GlobalLowCloudsEnabled;
    EXTGAME::PlayerFluffyCloudsEnabled[playerid] = EXTGAME::GlobalFluffyCloudsEnabled;
    EXTGAME::PlayerRainbowEnabled[playerid]      = EXTGAME::GlobalRainbowEnabled;
    EXTGAME::PlayerWaterLevelSet[playerid]       = EXTGAME::GlobalWaterLevelSet;
    EXTGAME::PlayerWaterLevel[playerid]          = EXTGAME::GlobalWaterLevel;
    EXTGAME::PlayerWaterIncludeNonSea[playerid]  = EXTGAME::GlobalWaterIncludeNonSea;
    EXTGAME::PlayerWaterIncludeSea[playerid]     = EXTGAME::GlobalWaterIncludeSea;
    EXTGAME::PlayerWaterIncludeOutside[playerid] = EXTGAME::GlobalWaterIncludeOutside;
    EXTGAME::PlayerWaterWaveHeight[playerid]     = EXTGAME::GlobalWaterWaveHeight;
    EXTGAME::PlayerHUDComponents[playerid]       = EXTGAME::GlobalHUDComponents;
    EXTGAME::PlayerHUDColourAmmo[playerid]       = EXTGAME::GlobalHUDColours[0];
    EXTGAME::PlayerHUDColourWeaponIcon[playerid] = EXTGAME::GlobalHUDColours[1];
    EXTGAME::PlayerHUDColourHealth[playerid]     = EXTGAME::GlobalHUDColours[2];
    EXTGAME::PlayerHUDColourOxygen[playerid]      = EXTGAME::GlobalHUDColours[3];
    EXTGAME::PlayerHUDColourArmour[playerid]      = EXTGAME::GlobalHUDColours[4];
    EXTGAME::PlayerHUDColourRadar[playerid]       = EXTGAME::GlobalHUDColours[5];
    EXTGAME::PlayerHUDColourCrosshair[playerid]   = EXTGAME::GlobalHUDColours[6];
    EXTGAME::PlayerHUDColourMoney[playerid]       = EXTGAME::GlobalHUDColours[7];
    EXTGAME::PlayerHUDColourLaserDot[playerid]    = EXTGAME::GlobalHUDColours[8];
    EXTGAME::PlayerHUDColourWanted[playerid]      = EXTGAME::GlobalHUDColours[9];
    EXTGAME::PlayerHUDColourWantedInactive[playerid] = EXTGAME::GlobalHUDColourWantedInactive;
    for (new starIdx = 0; starIdx < MAX_WANTED_STARS; starIdx++) {
        EXTGAME::PlayerHUDColourWantedStars[playerid][starIdx] = EXTGAME::GlobalHUDColourWantedStars[starIdx];
    }
    EXTGAME::PlayerHUDColourRadio[playerid]       = EXTGAME::GlobalHUDColours[10];
    EXTGAME::PlayerHUDColourRadioTuning[playerid] = EXTGAME::GlobalHUDColours[11];
    EXTGAME::PlayerHUDColourClock[playerid]       = EXTGAME::GlobalHUDColours[12];
    EXTGAME::PlayerHUDColourMoneySymbol[playerid] = EXTGAME::GlobalHUDColours[13];

    EXTGAME::PlayerNightVision[playerid]          = EXTGAME::GlobalNightVision;
    EXTGAME::PlayerThermalVision[playerid]        = EXTGAME::GlobalThermalVision;
    EXTGAME::PlayerNoReload[playerid]             = EXTGAME::GlobalNoReload;
    EXTGAME::PlayerSwitchReload[playerid]         = EXTGAME::GlobalSwitchReload;
    EXTGAME::PlayerQuickReload[playerid]          = EXTGAME::GlobalQuickReload;
    EXTGAME::PlayerInfiniteOxygen[playerid]       = EXTGAME::GlobalInfiniteOxygen;
    EXTGAME::PlayerPedAnims[playerid]             = 0;
    EXTGAME::PlayerCursor[playerid]               = false;
    EXTGAME::PlayerPlaneRadarColor[playerid]      = EXTGAME::GlobalPlaneRadarColor;
    EXTGAME::PlayerSunColorSet[playerid]          = EXTGAME::GlobalSunColorSet;
    EXTGAME::PlayerSunCoreColor[playerid]         = EXTGAME::GlobalSunCoreColor;
    EXTGAME::PlayerSunCoronaColor[playerid]       = EXTGAME::GlobalSunCoronaColor;
    EXTGAME::PlayerMoonColorSet[playerid]         = EXTGAME::GlobalMoonColorSet;
    EXTGAME::PlayerMoonColor[playerid]            = EXTGAME::GlobalMoonColor;
    EXTGAME::PlayerVehicleBlur[playerid]          = EXTGAME::GlobalVehicleBlur;
    EXTGAME::PlayerVehicleBlurIntensity[playerid] = EXTGAME::GlobalVehicleBlurIntensity;
    EXTGAME::PlayerInPauseMenu[playerid]          = false;

    // Send handshake ping to detect ASI plugin presence
    CheckPlayerExtendedGame(playerid, 0);
    SetTimerEx("EXTG_OnPlayerPluginTimeout", 6000, false, "i", playerid);
}

public OnPlayerConnect(playerid) {
    _InitPlayerExtendedGame(playerid);

    #if defined EXTG_OnPlayerConnect
        return EXTG_OnPlayerConnect(playerid);
    #else
        return 1;
    #endif
}
#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect EXTG_OnPlayerConnect
#if defined EXTG_OnPlayerConnect
    forward EXTG_OnPlayerConnect(playerid);
#endif

// 6. Hook OnFilterScriptInit: Ensure Pawn.RakNet registers this AMX and check existing connected players
#if defined FILTERSCRIPT
public OnFilterScriptInit()
{
    PR_Init();
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i))
        {
            _InitPlayerExtendedGame(i);
        }
    }
    #if defined EXTG_OnFilterScriptInit
    return EXTG_OnFilterScriptInit();
    #else
    return 1;
    #endif
}
#if defined _ALS_OnFilterScriptInit
    #undef OnFilterScriptInit
#else
    #define _ALS_OnFilterScriptInit
#endif
#define OnFilterScriptInit EXTG_OnFilterScriptInit
#if defined EXTG_OnFilterScriptInit
forward EXTG_OnFilterScriptInit();
#endif
#else
// 6. Hook OnGameModeInit: Ensure Pawn.RakNet registers this AMX and check existing connected players
public OnGameModeInit()
{
    PR_Init();
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsPlayerConnected(i))
        {
            _InitPlayerExtendedGame(i);
        }
    }
    #if defined EXTG_OnGameModeInit
    return EXTG_OnGameModeInit();
    #else
    return 1;
    #endif
}
#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit EXTG_OnGameModeInit
#if defined EXTG_OnGameModeInit
forward EXTG_OnGameModeInit();
#endif
#endif

// 8. Hook TextDrawDestroy: Auto-reset rotation state when textdraw is destroyed
stock EXTG_TextDrawDestroy(Text:text) {
    if (_:text >= 0 && _:text < MAX_TEXT_DRAWS) {
        ResetTextDrawRotation(text);
    }
    return TextDrawDestroy(text);
}
#if defined _ALS_TextDrawDestroy
    #undef TextDrawDestroy
#else
    #define _ALS_TextDrawDestroy
#endif
#define TextDrawDestroy EXTG_TextDrawDestroy

// 9. Hook PlayerTextDrawDestroy: Auto-reset rotation state when player textdraw is destroyed
stock EXTG_PlayerTextDrawDestroy(playerid, PlayerText:text) {
    if (_:text >= 0 && _:text < MAX_PLAYER_TEXT_DRAWS) {
        ResetPlayerTextDrawRotation(playerid, text);
    }
    return PlayerTextDrawDestroy(playerid, text);
}
#if defined _ALS_PlayerTextDrawDestroy
    #undef PlayerTextDrawDestroy
#else
    #define _ALS_PlayerTextDrawDestroy
#endif
#define PlayerTextDrawDestroy EXTG_PlayerTextDrawDestroy

// 10. Hook TextDrawShowForPlayer: Auto-sync rotation when textdraw is shown
stock EXTG_TextDrawShowForPlayer(playerid, Text:text) {
    new ret = TextDrawShowForPlayer(playerid, text);
    if (_:text >= 0 && _:text < MAX_TEXT_DRAWS && EXTGAME::GlobalTextDrawRotation[_:text][tdRotEnabled]) {
        SetTextDrawRotationForPlayer(playerid, text,
            EXTGAME::GlobalTextDrawRotation[_:text][tdRotAngle],
            EXTGAME::GlobalTextDrawRotation[_:text][tdRotPivotX],
            EXTGAME::GlobalTextDrawRotation[_:text][tdRotPivotY],
            EXTGAME::GlobalTextDrawRotation[_:text][tdRotSpinSpeed]
        );
    }
    return ret;
}
#if defined _ALS_TextDrawShowForPlayer
    #undef TextDrawShowForPlayer
#else
    #define _ALS_TextDrawShowForPlayer
#endif
#define TextDrawShowForPlayer EXTG_TextDrawShowForPlayer

// 11. Hook TextDrawShowForAll: Auto-sync rotation when textdraw is shown for all
stock EXTG_TextDrawShowForAll(Text:text) {
    new ret = TextDrawShowForAll(text);
    if (_:text >= 0 && _:text < MAX_TEXT_DRAWS && EXTGAME::GlobalTextDrawRotation[_:text][tdRotEnabled]) {
        for (new i = 0; i < MAX_PLAYERS; i++) {
            if (IsPlayerConnected(i)) {
                SetTextDrawRotationForPlayer(i, text,
                    EXTGAME::GlobalTextDrawRotation[_:text][tdRotAngle],
                    EXTGAME::GlobalTextDrawRotation[_:text][tdRotPivotX],
                    EXTGAME::GlobalTextDrawRotation[_:text][tdRotPivotY],
                    EXTGAME::GlobalTextDrawRotation[_:text][tdRotSpinSpeed]
                );
            }
        }
    }
    return ret;
}
#if defined _ALS_TextDrawShowForAll
    #undef TextDrawShowForAll
#else
    #define _ALS_TextDrawShowForAll
#endif
#define TextDrawShowForAll EXTG_TextDrawShowForAll

// 12. Hook PlayerTextDrawShow: Auto-sync rotation when player textdraw is shown
stock EXTG_PlayerTextDrawShow(playerid, PlayerText:text) {
    new ret = PlayerTextDrawShow(playerid, text);
    if (playerid >= 0 && playerid < MAX_PLAYERS && _:text >= 0 && _:text < MAX_PLAYER_TEXT_DRAWS) {
        if (EXTGAME::PlayerTextDrawRotation[playerid][_:text][tdRotEnabled]) {
            SetPlayerTextDrawRotation(playerid, text,
                EXTGAME::PlayerTextDrawRotation[playerid][_:text][tdRotAngle],
                EXTGAME::PlayerTextDrawRotation[playerid][_:text][tdRotPivotX],
                EXTGAME::PlayerTextDrawRotation[playerid][_:text][tdRotPivotY],
                EXTGAME::PlayerTextDrawRotation[playerid][_:text][tdRotSpinSpeed]
            );
        }
    }
    return ret;
}
#if defined _ALS_PlayerTextDrawShow
    #undef PlayerTextDrawShow
#else
    #define _ALS_PlayerTextDrawShow
#endif
#define PlayerTextDrawShow EXTG_PlayerTextDrawShow

// ==============================================================================
// ExtendedGame Traffic Roads Tracing & GPS Navigation API
// ==============================================================================

forward OnPlayerRoadStatusChange(playerid, status, closestNode, Float:distanceToRoad, Float:roadAngle, Float:vehicleAngle);
forward OnPlayerGPSEvent(playerid, eventType, Float:remainingDistance);

stock EXTGAME::SetGPSDestination(playerid, Float:x, Float:y, Float:z, flags = GPS_FLAG_ALL) {
    if (!EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_GPS_SET_DESTINATION,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_UINT8, flags
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::CancelGPS(playerid) {
    if (!EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_GPS_CANCEL
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::ToggleRoadSideCheck(playerid, bool:enable, bool:autoWarn = true, warnIntervalMs = 3000) {
    if (!EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_ROAD_CHECK,
        PR_UINT8, (enable ? 1 : 0),
        PR_UINT8, (autoWarn ? 1 : 0),
        PR_UINT32, warnIntervalMs
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

forward OnPlayerTrafficQuery(playerid, status, side, laneIndex, totalLanes,
    Float:lateralDeviation, Float:targetX, Float:targetY, Float:targetZ, Float:inclineDeg,
    bool:isCustomRoad, customObjectId, trafficLightDir, trafficLightState,
    bool:movementAllowed, bool:hasTrafficLight);

forward OnPlayerTrafficLightState(playerid, requestId, direction, trafficLightState,
    bool:movementAllowed, bool:isOverridden, bool:isValid);

stock EXTGAME::RegisterCustomRoadObject(playerid, objectid, modelid, Float:x, Float:y, Float:z, Float:rx, Float:ry, Float:rz, leftLanes = 1, rightLanes = 1, Float:width = 8.0) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_REGISTER_ROAD_OBJECT,
        PR_UINT32, objectid,
        PR_UINT16, modelid,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, rx,
        PR_FLOAT, ry,
        PR_FLOAT, rz,
        PR_UINT8, leftLanes,
        PR_UINT8, rightLanes,
        PR_FLOAT, width
    );
    if (playerid == -1) {
        PR_SendPacket(bs, -1, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    } else if (EXTGAME::PlayerHasPlugin[playerid]) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::RegisterCustomRoadSegment(playerid, Float:startX, Float:startY, Float:startZ, Float:endX, Float:endY, Float:endZ, leftLanes = 1, rightLanes = 1, Float:laneWidth = 4.0) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_REGISTER_ROAD_SEGMENT,
        PR_FLOAT, startX,
        PR_FLOAT, startY,
        PR_FLOAT, startZ,
        PR_FLOAT, endX,
        PR_FLOAT, endY,
        PR_FLOAT, endZ,
        PR_UINT8, leftLanes,
        PR_UINT8, rightLanes,
        PR_FLOAT, laneWidth
    );
    if (playerid == -1) {
        PR_SendPacket(bs, -1, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    } else if (EXTGAME::PlayerHasPlugin[playerid]) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::ClearCustomRoads(playerid = -1) {
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_CLEAR_CUSTOM_ROADS
    );
    if (playerid == -1) {
        PR_SendPacket(bs, -1, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    } else if (EXTGAME::PlayerHasPlugin[playerid]) {
        PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    }
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::RequestTrafficQuery(playerid, Float:lookahead = 12.0) {
    if (!EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_QUERY_TRAFFIC_REQ,
        PR_FLOAT, lookahead
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

// Mutating commands require confirmed traffic-light capability.
stock EXTGAME::SetTrafficLightState(playerid, direction, trafficLightState) {
    if (!EXTGAME::HasTrafficLightSupport(playerid)) return 0;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return 0;
    if (trafficLightState < TRAFFIC_LIGHT_GREEN || (trafficLightState > TRAFFIC_LIGHT_OFF && trafficLightState != TRAFFIC_LIGHT_AUTO)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_TRAFFIC_LIGHT,
        PR_UINT8, direction,
        PR_UINT8, trafficLightState
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::SetTrafficMovementAllowed(playerid, direction, bool:allowed) {
    if (!EXTGAME::HasTrafficLightSupport(playerid)) return 0;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_TRAFFIC_MOVEMENT,
        PR_UINT8, direction,
        PR_UINT8, allowed ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::ResetTrafficLights(playerid) {
    if (!EXTGAME::HasTrafficLightSupport(playerid)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_RESET_TRAFFIC_LIGHTS
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

stock EXTGAME::RequestTrafficLightState(playerid, direction = TRAFFIC_LIGHT_DIR_ALL) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return 0;

    new requestId = EXTGAME::NextTrafficLightReqId++;
    if (EXTGAME::NextTrafficLightReqId >= TRAFFIC_LIGHT_PROBE_REQ_ID) {
        EXTGAME::NextTrafficLightReqId = 1;
    }

    new slot = EXTGAME::PendingTLReqCursor[playerid];
    EXTGAME::PendingTLReqId[playerid][slot] = requestId;
    EXTGAME::PendingTLReqDir[playerid][slot] = direction;
    EXTGAME::PendingTLReqCursor[playerid] = (slot + 1) % MAX_PENDING_TRAFFIC_LIGHT_REQS;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_GET_TRAFFIC_LIGHT_REQ,
        PR_UINT16, requestId,
        PR_UINT8, direction
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return requestId;
}

stock EXTGAME::GetCachedTrafficLightState(playerid, direction = TRAFFIC_LIGHT_DIR_ALL) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return TRAFFIC_LIGHT_UNKNOWN;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return TRAFFIC_LIGHT_UNKNOWN;
    return EXTGAME::PlayerTrafficLightState[playerid][direction];
}

stock bool:EXTGAME::IsCachedTrafficMovementAllowed(playerid, direction = TRAFFIC_LIGHT_DIR_ALL) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return false;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return false;
    return EXTGAME::PlayerTrafficLightAllowed[playerid][direction];
}

stock bool:EXTGAME::AreCachedTrafficLightsOverridden(playerid, direction = TRAFFIC_LIGHT_DIR_ALL) {
    if (playerid < 0 || playerid >= MAX_PLAYERS) return false;
    if (direction < TRAFFIC_LIGHT_DIR_ALL || direction > TRAFFIC_LIGHT_DIR_PEDS) return false;
    return EXTGAME::PlayerTrafficLightOverridden[playerid][direction];
}

// Bounded heading-to-direction resolver.
stock EXTGAME::ResolveTrafficLightDirection(Float:headingDeg) {
    if ((_:headingDeg & 0x7F800000) == 0x7F800000) {
        return TRAFFIC_LIGHT_DIR_ALL;
    }
    if (headingDeg < -360000.0 || headingDeg > 360000.0) {
        return TRAFFIC_LIGHT_DIR_ALL;
    }

    headingDeg -= 360.0 * float(floatround(headingDeg / 360.0, floatround_floor));
    if (headingDeg < 0.0 || headingDeg >= 360.0) {
        headingDeg = 0.0;
    }

    // Matches CTrafficLights::FindTrafficLightTypeFromOrientation (0x49D4D0).
    if ((headingDeg <= 60.0 || headingDeg >= 150.0) &&
        (headingDeg <= 240.0 || headingDeg >= 330.0)) {
        return TRAFFIC_LIGHT_DIR_WEST_EAST;
    }
    return TRAFFIC_LIGHT_DIR_NORTH_SOUTH;
}

/*
 * =============================================================================
 * Client-Rendered Progress Bar Functions
 * =============================================================================
 */

/**
 * Creates or replaces a client-rendered progress bar for the specified player.
 *
 * Coordinates use a 640x448 screen space. Bar IDs are local to each player and
 * range from 0 to MAX_CLIENT_PROGRESS_BARS - 1. The client clamps value to its
 * valid range. This requires the recipient's plugin handshake to be complete.
 */
stock CreateProgressBar(playerid, ProgressBar:barid, Float:x, Float:y, Float:width, Float:height,
    colour = 0xE74C3CFF, Float:maxValue = 100.0, Float:minValue = 0.0, direction = CLIENT_PROGRESS_BAR_DIR_RIGHT,
    backgroundColour = 0x00000080, borderColour = 0x000000FF, Float:borderSize = 1.0,
    Float:value = 0.0, bool:visible = true, flags = 0, const label[] = "") {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (x < 0.0 || y < 0.0 || width <= 0.0 || height <= 0.0 ||
        x + width > 640.0 || y + height > 448.0 ||
        direction < CLIENT_PROGRESS_BAR_DIR_RIGHT ||
        direction > CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) return 0;
    if (borderSize < 0.0 || borderSize > 8.0) return 0;
    if (flags & ~CLIENT_PROGRESS_BAR_FLAGS_SUPPORTED) return 0;
    if (strlen(label) > 63) return 0;

    new effectiveFlags = flags;
    if (minValue != 0.0) effectiveFlags |= CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE;
    if (strlen(label) > 0) effectiveFlags |= CLIENT_PROGRESS_BAR_FLAG_LABEL;
    if (direction == CLIENT_PROGRESS_BAR_DIR_RADIAL_CW || direction == CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) {
        effectiveFlags |= CLIENT_PROGRESS_BAR_FLAG_RADIAL;
    }

    new Float:rangeMin = (effectiveFlags & CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE) ? minValue : 0.0;
    if (maxValue <= rangeMin) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_CREATE,
        PR_UINT8, _:barid,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, width,
        PR_FLOAT, height,
        PR_FLOAT, value,
        PR_FLOAT, maxValue,
        PR_FLOAT, minValue,
        PR_UINT8, direction,
        PR_UINT32, colour,
        PR_UINT32, backgroundColour,
        PR_UINT32, borderColour,
        PR_FLOAT, borderSize,
        PR_UINT8, visible ? 1 : 0,
        PR_UINT8, effectiveFlags
    );
    _BS_WriteString(bs, label);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);

    new Float:clampedVal = value;
    if (clampedVal < rangeMin) clampedVal = rangeMin;
    if (clampedVal > maxValue) clampedVal = maxValue;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarActive] = true;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarVisible] = visible;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarX] = x;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarY] = y;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarWidth] = width;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarHeight] = height;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] = clampedVal;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue] = maxValue;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarMinValue] = minValue;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] = direction;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarColour] = colour;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarFillColourEnd] = 0x2ECC71FF;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarBgColour] = backgroundColour;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderColour] = borderColour;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderSize] = borderSize;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] = effectiveFlags;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelColour] = 0xFFFFFFFF;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelScale] = 0.0;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelAlign] = CLIENT_PROGRESS_BAR_ALIGN_CENTER;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialThickness] = 0.0;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialStartAngle] = -90.0;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise] = (direction != CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW);
    EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillRate] = 20.0;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillLoop] = false;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkInterval] = 0.5;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkThreshold] = -1.0;
    EXTGAME::ClientPBarLabel[playerid][_:barid][0] = EOS;
    strcat(EXTGAME::ClientPBarLabel[playerid][_:barid], label, 64);
    return 1;
}

/**
 * Sets the current value; the client clamps it to [minValue, maxValue].
 * Supports optional label text update in the same packet.
 */
stock SetProgressBarValue(playerid, ProgressBar:barid, Float:value, const label[] = "") {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (strlen(label) > 63) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_VALUE,
        PR_UINT8, _:barid,
        PR_FLOAT, value
    );
    _BS_WriteString(bs, label);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);

    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        new Float:rMin = 0.0;
        if (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE) rMin = EXTGAME::ClientPBar[playerid][_:barid][ePBarMinValue];
        new Float:rMax = EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue];
        new Float:v = value;
        if (v < rMin) v = rMin;
        if (v > rMax) v = rMax;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] = v;
        if (strlen(label) > 0) {
            EXTGAME::ClientPBarLabel[playerid][_:barid][0] = EOS;
            strcat(EXTGAME::ClientPBarLabel[playerid][_:barid], label, 64);
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_LABEL;
        }
    }
    return 1;
}

/**
 * Shows or hides an existing client-rendered progress bar.
 */
stock SetProgressBarVisible(playerid, ProgressBar:barid, bool:visible) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_SHOW,
        PR_UINT8, _:barid,
        PR_UINT8, visible ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) EXTGAME::ClientPBar[playerid][_:barid][ePBarVisible] = visible;
    return 1;
}

stock ShowProgressBar(playerid, ProgressBar:barid) {
    return SetProgressBarVisible(playerid, ProgressBar:barid, true);
}

stock HideProgressBar(playerid, ProgressBar:barid) {
    return SetProgressBarVisible(playerid, ProgressBar:barid, false);
}

/**
 * Destroys a client-rendered progress bar and releases its local slot.
 */
stock DestroyProgressBar(playerid, ProgressBar:barid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_DELETE,
        PR_UINT8, _:barid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    EXTGAME::ClientPBar[playerid][_:barid][ePBarActive] = false;
    EXTGAME::ClientPBar[playerid][_:barid][ePBarVisible] = false;
    EXTGAME::ClientPBarLabel[playerid][_:barid][0] = EOS;
    return 1;
}

// IEEE-754 exponent 0xFF denotes NaN or infinity. Pawn's tag cast preserves
// the underlying 32-bit float representation, allowing protocol-side validation.
stock bool:EXTGAME_IsFiniteFloat(Float:value) {
    return ((_:value & 0x7F800000) != 0x7F800000);
}

/**
 * Configures text label rendering on a progress bar.
 * Supports tokens: {val}, {max}, {min}, {pct}. Pass "" to disable label rendering.
 */
stock SetProgressBarLabel(playerid, ProgressBar:barid, const label[], colour = 0xFFFFFFFF,
    Float:scale = 0.0, align = CLIENT_PROGRESS_BAR_ALIGN_CENTER) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (strlen(label) > 63 || !EXTGAME_IsFiniteFloat(scale) || scale < 0.0 || scale > 3.0 || align < CLIENT_PROGRESS_BAR_ALIGN_CENTER || align > CLIENT_PROGRESS_BAR_ALIGN_RIGHT) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_LABEL,
        PR_UINT8, _:barid,
        PR_UINT32, colour,
        PR_FLOAT, scale,
        PR_UINT8, align
    );
    _BS_WriteString(bs, label);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        EXTGAME::ClientPBarLabel[playerid][_:barid][0] = EOS;
        strcat(EXTGAME::ClientPBarLabel[playerid][_:barid], label, 64);
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelColour] = colour;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelScale] = scale;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelAlign] = align;
        if (strlen(label) > 0) EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_LABEL;
        else EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] &= ~CLIENT_PROGRESS_BAR_FLAG_LABEL;
    }
    return 1;
}

/**
 * Updates label colour, font scale (0.0 = auto), and alignment without changing label text.
 */
stock SetProgressBarLabelStyle(playerid, ProgressBar:barid, colour = 0xFFFFFFFF,
    Float:scale = 0.0, align = CLIENT_PROGRESS_BAR_ALIGN_CENTER) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (!EXTGAME_IsFiniteFloat(scale) || scale < 0.0 || scale > 3.0 || align < CLIENT_PROGRESS_BAR_ALIGN_CENTER || align > CLIENT_PROGRESS_BAR_ALIGN_RIGHT) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_LSTYLE,
        PR_UINT8, _:barid,
        PR_UINT32, colour,
        PR_FLOAT, scale,
        PR_UINT8, align
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelColour] = colour;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelScale] = scale;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelAlign] = align;
    }
    return 1;
}

/**
 * Configures a two-color gradient fill (0xRRGGBBAA) on a progress bar.
 */
stock SetProgressBarGradient(playerid, ProgressBar:barid, startColour, endColour, bool:enable = true) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_GRAD,
        PR_UINT8, _:barid,
        PR_UINT8, enable ? 1 : 0,
        PR_UINT32, startColour,
        PR_UINT32, endColour
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        if (enable) {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_GRADIENT;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarColour] = startColour;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFillColourEnd] = endColour;
        } else {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] &= ~CLIENT_PROGRESS_BAR_FLAG_GRADIENT;
        }
    }
    return 1;
}

/**
 * Configures circular/radial ring rendering on a progress bar.
 * thickness = 0.0 uses 30% of radius; thickness >= radius renders a solid pie.
 */
stock SetProgressBarRadial(playerid, ProgressBar:barid, bool:enable = true, bool:clockwise = true,
    Float:thickness = 0.0, Float:startAngleDeg = -90.0) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS || !EXTGAME_IsFiniteFloat(thickness) || thickness < 0.0 || thickness > 320.0 || !EXTGAME_IsFiniteFloat(startAngleDeg)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_RADIAL,
        PR_UINT8, _:barid,
        PR_UINT8, enable ? 1 : 0,
        PR_UINT8, clockwise ? 1 : 0,
        PR_FLOAT, thickness,
        PR_FLOAT, startAngleDeg
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        if (enable) {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_RADIAL;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise] = clockwise;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialThickness] = thickness;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialStartAngle] = startAngleDeg;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] = clockwise ? CLIENT_PROGRESS_BAR_DIR_RADIAL_CW : CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW;
        } else {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] &= ~CLIENT_PROGRESS_BAR_FLAG_RADIAL;
            if (EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] == CLIENT_PROGRESS_BAR_DIR_RADIAL_CW ||
                EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] == CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) {
                EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] = CLIENT_PROGRESS_BAR_DIR_RIGHT;
            }
        }
    }
    return 1;
}

/**
 * Configures automatic client-side progress fill/drain (ratePerSecond in units/sec).
 */
stock SetProgressBarAutoFill(playerid, ProgressBar:barid, Float:ratePerSecond, bool:loop = false, bool:enable = true) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (!EXTGAME_IsFiniteFloat(ratePerSecond) || ratePerSecond < -1000000.0 || ratePerSecond > 1000000.0) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_AUTO,
        PR_UINT8, _:barid,
        PR_UINT8, enable ? 1 : 0,
        PR_UINT8, loop ? 1 : 0,
        PR_FLOAT, ratePerSecond
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        if (enable) {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_AUTOFILL;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillLoop] = loop;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillRate] = ratePerSecond;
        } else {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] &= ~CLIENT_PROGRESS_BAR_FLAG_AUTOFILL;
        }
    }
    return 1;
}

/**
 * Configures blinking on a progress bar.
 * When threshold >= 0.0, blinks only when value <= threshold; threshold < 0.0 blinks continuously.
 */
stock SetProgressBarBlink(playerid, ProgressBar:barid, Float:intervalSeconds = 0.5, Float:threshold = -1.0, bool:enable = true) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS || !EXTGAME_IsFiniteFloat(intervalSeconds) || intervalSeconds < 0.34 || !EXTGAME_IsFiniteFloat(threshold)) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_BLINK,
        PR_UINT8, _:barid,
        PR_UINT8, enable ? 1 : 0,
        PR_FLOAT, intervalSeconds,
        PR_FLOAT, threshold
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        if (enable) {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] |= CLIENT_PROGRESS_BAR_FLAG_BLINK;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkInterval] = intervalSeconds;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkThreshold] = threshold;
        } else {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] &= ~CLIENT_PROGRESS_BAR_FLAG_BLINK;
        }
    }
    return 1;
}

/**
 * Moves and resizes an existing progress bar without resetting animation state.
 */
stock SetProgressBarPos(playerid, ProgressBar:barid, Float:x, Float:y, Float:width, Float:height) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (!EXTGAME_IsFiniteFloat(x) || !EXTGAME_IsFiniteFloat(y) || !EXTGAME_IsFiniteFloat(width) || !EXTGAME_IsFiniteFloat(height)) return 0;
    if (x < 0.0 || y < 0.0 || width <= 0.0 || height <= 0.0 || x + width > 640.0 || y + height > 448.0) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_POS,
        PR_UINT8, _:barid,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, width,
        PR_FLOAT, height
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        EXTGAME::ClientPBar[playerid][_:barid][ePBarX] = x;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarY] = y;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarWidth] = width;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarHeight] = height;
    }
    return 1;
}

/**
 * Updates direction, colors, border size, and flags on an existing progress bar.
 */
stock SetProgressBarStyle(playerid, ProgressBar:barid, direction, colour, backgroundColour, borderColour, Float:borderSize, flags) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;
    if (direction < CLIENT_PROGRESS_BAR_DIR_RIGHT || direction > CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) return 0;
    if (!EXTGAME_IsFiniteFloat(borderSize) || borderSize < 0.0 || borderSize > 8.0 || (flags & ~CLIENT_PROGRESS_BAR_FLAGS_SUPPORTED) != 0) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_STYLE,
        PR_UINT8, _:barid,
        PR_UINT8, direction,
        PR_UINT32, colour,
        PR_UINT32, backgroundColour,
        PR_UINT32, borderColour,
        PR_FLOAT, borderSize,
        PR_UINT8, flags
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    if (EXTGAME::ClientPBar[playerid][_:barid][ePBarActive]) {
        new Float:rMin = (flags & CLIENT_PROGRESS_BAR_FLAG_CUSTOM_RANGE) ? EXTGAME::ClientPBar[playerid][_:barid][ePBarMinValue] : 0.0;
        if (!(EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue] > rMin)) return 1;
        new normFlags = flags;
        if (direction == CLIENT_PROGRESS_BAR_DIR_RADIAL_CW || direction == CLIENT_PROGRESS_BAR_DIR_RADIAL_CCW) {
            normFlags |= CLIENT_PROGRESS_BAR_FLAG_RADIAL;
            EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise] = (direction == CLIENT_PROGRESS_BAR_DIR_RADIAL_CW);
        } else if (normFlags & CLIENT_PROGRESS_BAR_FLAG_RADIAL) {
            EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise] = (direction != CLIENT_PROGRESS_BAR_DIR_LEFT && direction != CLIENT_PROGRESS_BAR_DIR_UP);
        }
        EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection] = direction;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarColour] = colour;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarBgColour] = backgroundColour;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderColour] = borderColour;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderSize] = borderSize;
        new preserveMask = CLIENT_PROGRESS_BAR_FLAG_LABEL | CLIENT_PROGRESS_BAR_FLAG_GRADIENT | CLIENT_PROGRESS_BAR_FLAG_AUTOFILL | CLIENT_PROGRESS_BAR_FLAG_BLINK;
        EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] = (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & preserveMask) | (normFlags & ~preserveMask);
        if (EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] < rMin) EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] = rMin;
        if (EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] > EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue]) EXTGAME::ClientPBar[playerid][_:barid][ePBarValue] = EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue];
    }
    return 1;
}

stock bool:IsValidProgressBar(playerid, ProgressBar:barid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || _:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return false;
    return EXTGAME::ClientPBar[playerid][_:barid][ePBarActive];
}

stock bool:IsProgressBarVisible(playerid, ProgressBar:barid) {
    if (!IsValidProgressBar(playerid, barid)) return false;
    return EXTGAME::ClientPBar[playerid][_:barid][ePBarVisible];
}

stock GetProgressBarStyle(playerid, ProgressBar:barid, &direction, &colour, &backgroundColour, &borderColour, &Float:borderSize, &flags) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    direction = EXTGAME::ClientPBar[playerid][_:barid][ePBarDirection];
    colour = EXTGAME::ClientPBar[playerid][_:barid][ePBarColour];
    backgroundColour = EXTGAME::ClientPBar[playerid][_:barid][ePBarBgColour];
    borderColour = EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderColour];
    borderSize = EXTGAME::ClientPBar[playerid][_:barid][ePBarBorderSize];
    flags = EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags];
    return 1;
}

stock GetProgressBarLabelStyle(playerid, ProgressBar:barid, &colour, &Float:scale, &align) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    colour = EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelColour];
    scale = EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelScale];
    align = EXTGAME::ClientPBar[playerid][_:barid][ePBarLabelAlign];
    return 1;
}

stock GetProgressBarLabel(playerid, ProgressBar:barid, label[], len = sizeof(label)) {
    if (len > 0) label[0] = EOS;
    if (!IsValidProgressBar(playerid, barid) || len <= 0) return 0;
    strcat(label, EXTGAME::ClientPBarLabel[playerid][_:barid], len);
    return 1;
}

stock GetProgressBarPos(playerid, ProgressBar:barid, &Float:x, &Float:y, &Float:width, &Float:height) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    x = EXTGAME::ClientPBar[playerid][_:barid][ePBarX];
    y = EXTGAME::ClientPBar[playerid][_:barid][ePBarY];
    width = EXTGAME::ClientPBar[playerid][_:barid][ePBarWidth];
    height = EXTGAME::ClientPBar[playerid][_:barid][ePBarHeight];
    return 1;
}

stock GetProgressBarValue(playerid, ProgressBar:barid, &Float:value) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    value = EXTGAME::ClientPBar[playerid][_:barid][ePBarValue];
    return 1;
}

stock GetProgressBarRange(playerid, ProgressBar:barid, &Float:minValue, &Float:maxValue) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    minValue = EXTGAME::ClientPBar[playerid][_:barid][ePBarMinValue];
    maxValue = EXTGAME::ClientPBar[playerid][_:barid][ePBarMaxValue];
    return 1;
}

stock GetProgressBarGradient(playerid, ProgressBar:barid, &startColour, &endColour, &bool:enabled) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    startColour = EXTGAME::ClientPBar[playerid][_:barid][ePBarColour];
    endColour = EXTGAME::ClientPBar[playerid][_:barid][ePBarFillColourEnd];
    enabled = (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & CLIENT_PROGRESS_BAR_FLAG_GRADIENT) != 0;
    return 1;
}

stock GetProgressBarRadial(playerid, ProgressBar:barid, &bool:enabled, &bool:clockwise, &Float:thickness, &Float:startAngleDeg) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    enabled = (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & CLIENT_PROGRESS_BAR_FLAG_RADIAL) != 0;
    clockwise = EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialClockwise];
    thickness = EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialThickness];
    startAngleDeg = EXTGAME::ClientPBar[playerid][_:barid][ePBarRadialStartAngle];
    return 1;
}

stock GetProgressBarAutoFill(playerid, ProgressBar:barid, &Float:ratePerSecond, &bool:loop, &bool:enabled) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    ratePerSecond = EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillRate];
    loop = EXTGAME::ClientPBar[playerid][_:barid][ePBarAutoFillLoop];
    enabled = (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & CLIENT_PROGRESS_BAR_FLAG_AUTOFILL) != 0;
    return 1;
}

stock GetProgressBarBlink(playerid, ProgressBar:barid, &Float:intervalSeconds, &Float:threshold, &bool:enabled) {
    if (!IsValidProgressBar(playerid, barid)) return 0;
    intervalSeconds = EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkInterval];
    threshold = EXTGAME::ClientPBar[playerid][_:barid][ePBarBlinkThreshold];
    enabled = (EXTGAME::ClientPBar[playerid][_:barid][ePBarFlags] & CLIENT_PROGRESS_BAR_FLAG_BLINK) != 0;
    return 1;
}

/**
 * Requests the live client-side style and state of a progress bar from the player's plugin.
 * Triggers OnPlayerProgressBarStyle when the client replies.
 */
stock RequestProgressBarStyle(playerid, ProgressBar:barid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:barid < 0 || _:barid >= MAX_CLIENT_PROGRESS_BARS) return 0;

    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PBAR_GET,
        PR_UINT8, _:barid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

forward OnPlayerProgressBarStyle(playerid, ProgressBar:barid, bool:valid, bool:visible, direction, colour, fillColourEnd, backgroundColour, borderColour, Float:borderSize, flags, labelColour, Float:labelScale, labelAlign, Float:x, Float:y, Float:width, Float:height, Float:value, Float:displayValue, Float:maxValue, Float:minValue, const label[]);

/*
 * =============================================================================
 * Client Audio Stream Functions
 * =============================================================================
 */

/**
 * Starts a direct HTTP(S) audio stream for the specified player. The client
 * accepts one stream at a time; a new request replaces the current stream.
 * Positional streams use client-side distance attenuation and stereo panning.
 */
stock PlayAudioStream(playerid, const url[], Float:volume = 100.0,
    bool:loop = false, bool:positional = false, Float:x = 0.0, Float:y = 0.0,
    Float:z = 0.0, Float:distance = 50.0) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new urlLength = strlen(url);
    if (urlLength < 1 || urlLength > MAX_CLIENT_AUDIO_STREAM_URL_LENGTH ||
        (strfind(url, "http://", true) != 0 && strfind(url, "https://", true) != 0) ||
        volume < 0.0 || volume > 100.0 || (positional && distance <= 0.0)) return 0;

    new flags = (loop ? CLIENT_AUDIO_STREAM_FLAG_LOOP : 0) |
        (positional ? CLIENT_AUDIO_STREAM_FLAG_POSITIONAL : 0);
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM,
        PR_UINT8, flags,
        PR_FLOAT, volume,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, distance
    );
    _BS_WriteString(bs, url);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Stops and releases the player's current client-side audio stream.
 */
stock StopAudioStream(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Pauses or resumes the current client-side audio stream.
 */
stock PauseAudioStream(playerid, bool:pause = true) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM,
        PR_UINT8, pause ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Changes the current stream volume (0.0..100.0 percent).
 */
stock SetAudioStreamVolume(playerid, Float:volume) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid] || volume < 0.0 || volume > 100.0) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME,
        PR_FLOAT, volume
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Updates positional attenuation/panning for the current stream.
 */
stock SetAudioStreamPosition(playerid, Float:x, Float:y, Float:z, Float:distance) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid] || distance <= 0.0) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, distance
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Disables positional attenuation/panning for the current stream.
 */
stock RemoveAudioStreamPosition(playerid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Starts a direct HTTP(S) audio stream on a specific stream slot (0..15).
 */
stock PlayAudioStreamEx(playerid, AudioStream:streamid, const url[], Float:volume = 100.0,
    bool:loop = false, bool:positional = false, Float:x = 0.0, Float:y = 0.0,
    Float:z = 0.0, Float:distance = 50.0) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new urlLength = strlen(url);
    if (urlLength < 1 || urlLength > MAX_CLIENT_AUDIO_STREAM_URL_LENGTH ||
        (strfind(url, "http://", true) != 0 && strfind(url, "https://", true) != 0) ||
        volume < 0.0 || volume > 100.0 || (positional && distance <= 0.0)) return 0;

    new flags = (loop ? CLIENT_AUDIO_STREAM_FLAG_LOOP : 0) |
        (positional ? CLIENT_AUDIO_STREAM_FLAG_POSITIONAL : 0);
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PLAY_CLIENT_AUDIO_STREAM_EX,
        PR_UINT8, _:streamid,
        PR_UINT8, flags,
        PR_FLOAT, volume,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, distance
    );
    _BS_WriteString(bs, url);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Stops and releases a specific client-side audio stream slot (0..15) and clears its queue.
 */
stock StopAudioStreamEx(playerid, AudioStream:streamid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_STOP_CLIENT_AUDIO_STREAM_EX,
        PR_UINT8, _:streamid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Pauses or resumes a specific client-side audio stream slot (0..15).
 */
stock PauseAudioStreamEx(playerid, AudioStream:streamid, bool:pause = true) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_PAUSE_CLIENT_AUDIO_STREAM_EX,
        PR_UINT8, _:streamid,
        PR_UINT8, pause ? 1 : 0
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Changes the volume (0.0..100.0 percent) of a specific stream slot (0..15).
 */
stock SetAudioStreamVolumeEx(playerid, AudioStream:streamid, Float:volume) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid] || volume < 0.0 || volume > 100.0) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_VOLUME_EX,
        PR_UINT8, _:streamid,
        PR_FLOAT, volume
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Updates positional attenuation/panning for a specific stream slot (0..15).
 */
stock SetAudioStreamPositionEx(playerid, AudioStream:streamid, Float:x, Float:y, Float:z, Float:distance) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid] || distance <= 0.0) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SET_CLIENT_AUDIO_STREAM_POSITION_EX,
        PR_UINT8, _:streamid,
        PR_FLOAT, x,
        PR_FLOAT, y,
        PR_FLOAT, z,
        PR_FLOAT, distance
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Disables positional attenuation/panning for a specific stream slot (0..15).
 */
stock RemoveAudioStreamPositionEx(playerid, AudioStream:streamid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_REMOVE_CLIENT_AUDIO_STREAM_POSITION_EX,
        PR_UINT8, _:streamid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Seeks an active stream slot (0..15) to a playback offset in seconds.
 */
stock SeekAudioStream(playerid, AudioStream:streamid, Float:seconds) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid] || seconds < 0.0) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_SEEK_CLIENT_AUDIO_STREAM,
        PR_UINT8, _:streamid,
        PR_FLOAT, seconds
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Appends a direct HTTP(S) audio URL to a stream slot's playback queue (0..15).
 */
stock QueueAudioStream(playerid, AudioStream:streamid, const url[]) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new urlLength = strlen(url);
    if (urlLength < 1 || urlLength > MAX_CLIENT_AUDIO_STREAM_URL_LENGTH ||
        (strfind(url, "http://", true) != 0 && strfind(url, "https://", true) != 0)) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_QUEUE_CLIENT_AUDIO_STREAM,
        PR_UINT8, _:streamid
    );
    _BS_WriteString(bs, url);
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}

/**
 * Clears any queued URLs waiting on a stream slot (0..15).
 */
stock ClearAudioStreamQueue(playerid, AudioStream:streamid) {
    if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) ||
        !EXTGAME::PlayerHasPlugin[playerid]) return 0;
    if (_:streamid < 0 || _:streamid >= MAX_CLIENT_AUDIO_STREAMS) return 0;
    new BitStream:bs = BS_New();
    BS_WriteValue(bs,
        PR_UINT8, EXTENDEDGAME_PACKET_ID,
        PR_UINT16, EXTENDEDGAME_TARGET_LOCAL_PLAYER,
        PR_UINT8, EXTENDEDGAME_ACTION_CLEAR_CLIENT_AUDIO_STREAM_QUEUE,
        PR_UINT8, _:streamid
    );
    PR_SendPacket(bs, playerid, PR_HIGH_PRIORITY, PR_RELIABLE_ORDERED);
    BS_Delete(bs);
    return 1;
}
