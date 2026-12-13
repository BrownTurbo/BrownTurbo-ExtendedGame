#pragma once

#include <string>

namespace ClientAudioStreams {

constexpr uint8_t MAX_STREAMS = 16;

bool Initialize(HMODULE pluginModule);
void Shutdown();
void Process();

bool Play(uint8_t streamId, const std::string& url, float volume, bool loop, bool usePosition,
	float x, float y, float z, float distance);
bool Play(const std::string& url, float volume, bool loop, bool usePosition,
	float x, float y, float z, float distance);
bool Stop(uint8_t streamId);
bool Stop();
bool StopAll();
bool Pause(uint8_t streamId, bool pause);
bool Pause(bool pause);
bool SetVolume(uint8_t streamId, float volume);
bool SetVolume(float volume);
bool SetPosition(uint8_t streamId, float x, float y, float z, float distance);
bool SetPosition(float x, float y, float z, float distance);
bool RemovePosition(uint8_t streamId);
bool RemovePosition();
bool Seek(uint8_t streamId, float seconds);
bool Queue(uint8_t streamId, const std::string& url);
bool ClearQueue(uint8_t streamId);

}
