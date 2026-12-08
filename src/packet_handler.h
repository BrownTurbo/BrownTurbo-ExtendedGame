#pragma once

#include <windows.h>
#include <cstdint>
#include "defs.h"

#include <RakHook/rakhook.hpp>
#include <RakNet/BitStream.h>
#include <RakNet/NetworkTypes.h>
#include <RakNet/PacketEnumerations.h>

struct Packet;

namespace PacketHandler {

bool Initialize();
void Shutdown();
void Process();

// Send sync request to server for a target player
void RequestPlayerSync(uint16_t targetPlayerId);

// Send handshake response to server proving plugin is installed
void SendHandshakePong(uint32_t challenge = 0);

// Send pause menu event to server
bool SendPauseMenuEvent(uint8_t eventType, uint8_t fromPage, uint8_t toPage);

// Send road status event to server
bool SendRoadStatusEvent(uint8_t status, int32_t closestNodeId, float distanceToRoad, float roadAngle, float vehicleAngle);

// Send GPS navigation event to server
bool SendGPSEvent(uint8_t eventType, float remainingDistance);

// Send traffic query response to server
bool SendTrafficQueryResponse(uint8_t status, int8_t side, uint8_t laneIndex, uint8_t totalLanes,
	float lateralDeviation, float targetX, float targetY, float targetZ, float inclineDeg,
	bool isCustomRoad, uint32_t customObjectId,
	uint8_t trafficLightDir = TRAFFIC_LIGHT_DIR_ALL,
	uint8_t trafficLightState = TRAFFIC_LIGHT_UNKNOWN,
	uint8_t movementAllowed = 0,
	uint8_t hasTrafficLight = 0);

// Send explicit traffic light state response to server
bool SendTrafficLightStateResponse(uint16_t requestId, uint8_t direction, uint8_t state,
	uint8_t movementAllowed, uint8_t isOverridden, uint8_t valid);

// Callbacks for Rakhook
bool OnReceivePacket(Packet* p);
bool OnReceiveRpc(unsigned char& id, RakNet::BitStream* bs);
bool OnSendRpc(int& id, RakNet::BitStream* bs, PacketPriority& priority, PacketReliability& reliability, char& ord_channel, bool& sh_timestamp);

}
