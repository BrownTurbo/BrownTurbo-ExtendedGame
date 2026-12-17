#include "client_audio_streams.h"

#include "utils.h"

#include <game_sa/CCamera.h>
#include <RenderWare.h>
#include <bass.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <deque>
#include <exception>
#include <format>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace ClientAudioStreams {
namespace {
	constexpr float MAX_VOLUME = 100.0f;
	constexpr float MAX_DISTANCE = 10000.0f;
	constexpr size_t MAX_QUEUED_COMMANDS = 64;
	constexpr size_t MAX_QUEUED_TRACKS = 32;

	enum class CommandType : uint8_t {
		Play,
		Stop,
		StopAll,
		Pause,
		SetVolume,
		SetPosition,
		RemovePosition,
		Seek,
		Queue,
		ClearQueue
	};

	struct Command {
		CommandType type = CommandType::Stop;
		uint8_t streamId = 0;
		std::string url;
		float volume = MAX_VOLUME;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 50.0f;
		float seekSeconds = 0.0f;
		bool loop = false;
		bool usePosition = false;
		bool pause = false;
	};

	struct StreamSlot {
		HSTREAM stream = 0;
		bool paused = false;
		bool loop = false;
		bool usePosition = false;
		float volume = MAX_VOLUME;
		float x = 0.0f;
		float y = 0.0f;
		float z = 0.0f;
		float distance = 50.0f;
		std::deque<std::string> queue;
	};

	struct ListenerState {
		BASS_3DVECTOR position {};
		BASS_3DVECTOR right {};
		bool valid = false;
	};

	using BassInit_t = BOOL(WINAPI*)(int, DWORD, DWORD, HWND, const void*);
	using BassFree_t = BOOL(WINAPI*)();
	using BassErrorGetCode_t = int(WINAPI*)();
	using BassGetVersion_t = DWORD(WINAPI*)();
	using BassStreamCreateUrl_t = HSTREAM(WINAPI*)(const char*, DWORD, DWORD, DOWNLOADPROC*, void*);
	using BassStreamFree_t = BOOL(WINAPI*)(HSTREAM);
	using BassChannelPlay_t = BOOL(WINAPI*)(DWORD, BOOL);
	using BassChannelPause_t = BOOL(WINAPI*)(DWORD);
	using BassChannelStop_t = BOOL(WINAPI*)(DWORD);
	using BassChannelIsActive_t = DWORD(WINAPI*)(DWORD);
	using BassChannelSetAttribute_t = BOOL(WINAPI*)(DWORD, DWORD, float);
	using BassChannelSeconds2Bytes_t = QWORD(WINAPI*)(DWORD, double);
	using BassChannelSetPosition_t = BOOL(WINAPI*)(DWORD, QWORD, DWORD);
	using BassPluginLoadFn = DWORD(WINAPI*)(const char* file, DWORD flags);
	using BassPluginFreeFn = BOOL(WINAPI*)(DWORD handle);

	struct BassApi {
		HMODULE module = nullptr;
		BassInit_t init = nullptr;
		BassFree_t free = nullptr;
		BassErrorGetCode_t errorGetCode = nullptr;
		BassGetVersion_t getVersion = nullptr;
		BassStreamCreateUrl_t streamCreateUrl = nullptr;
		BassStreamFree_t streamFree = nullptr;
		BassChannelPlay_t channelPlay = nullptr;
		BassChannelPause_t channelPause = nullptr;
		BassChannelStop_t channelStop = nullptr;
		BassChannelIsActive_t channelIsActive = nullptr;
		BassChannelSetAttribute_t channelSetAttribute = nullptr;
		BassChannelSeconds2Bytes_t channelSeconds2Bytes = nullptr;
		BassChannelSetPosition_t channelSetPosition = nullptr;
		DWORD sslPlugin = 0;
		DWORD(WINAPI* pluginLoad)(const char* file, DWORD flags) = nullptr;
		BOOL(WINAPI* pluginFree)(DWORD handle) = nullptr;
	} g_Bass;

	std::atomic<bool> g_Initialized = false;
	std::mutex g_QueueMutex;
	std::condition_variable g_QueueCondition;
	std::deque<Command> g_Commands;
	bool g_StopRequested = false;
	std::thread g_Worker;
	std::mutex g_ListenerMutex;
	ListenerState g_Listener;

	template <typename T>
	bool LoadBassFunction(T& function, const char* name)
	{
		function = reinterpret_cast<T>(GetProcAddress(g_Bass.module, name));
		if (!function) {
			ClientLog(LogLevel::Error, std::format("ClientAudioStreams: BASS export {} is missing", name));
			return false;
		}
		return true;
	}

	bool LoadBass(HMODULE pluginModule)
	{
		char pluginPath[MAX_PATH] = {};
		const DWORD pathLength = pluginModule ? GetModuleFileNameA(pluginModule, pluginPath, MAX_PATH) : 0;
		if (pathLength == 0 || pathLength >= MAX_PATH) {
			ClientLog(LogLevel::Error, std::format("ClientAudioStreams: could not resolve the ASI module path (error={})", GetLastError()));
			return false;
		}
		char* directoryEnd = std::strrchr(pluginPath, '\\');
		if (!directoryEnd) {
			directoryEnd = std::strrchr(pluginPath, '/');
		}
		if (!directoryEnd) {
			ClientLog(LogLevel::Error, "ClientAudioStreams: ASI module path has no parent directory");
			return false;
		}
		directoryEnd[1] = '\0';

		std::string bassPath(pluginPath);
		bassPath += "bass.dll";
		g_Bass.module = LoadLibraryA(bassPath.c_str());
		if (!g_Bass.module) {
			ClientLog(LogLevel::Error, std::format("ClientAudioStreams: could not load {} (error={})", bassPath, GetLastError()));
			return false;
		}

		const bool exportsLoaded = LoadBassFunction(g_Bass.init, "BASS_Init")
			&& LoadBassFunction(g_Bass.free, "BASS_Free")
			&& LoadBassFunction(g_Bass.errorGetCode, "BASS_ErrorGetCode")
			&& LoadBassFunction(g_Bass.getVersion, "BASS_GetVersion")
			&& LoadBassFunction(g_Bass.streamCreateUrl, "BASS_StreamCreateURL")
			&& LoadBassFunction(g_Bass.streamFree, "BASS_StreamFree")
			&& LoadBassFunction(g_Bass.channelPlay, "BASS_ChannelPlay")
			&& LoadBassFunction(g_Bass.channelPause, "BASS_ChannelPause")
			&& LoadBassFunction(g_Bass.channelStop, "BASS_ChannelStop")
			&& LoadBassFunction(g_Bass.channelIsActive, "BASS_ChannelIsActive")
			&& LoadBassFunction(g_Bass.channelSetAttribute, "BASS_ChannelSetAttribute")
			&& LoadBassFunction(g_Bass.channelSeconds2Bytes, "BASS_ChannelSeconds2Bytes")
			&& LoadBassFunction(g_Bass.channelSetPosition, "BASS_ChannelSetPosition")
			&& LoadBassFunction(g_Bass.pluginLoad, "BASS_PluginLoad")
			&& LoadBassFunction(g_Bass.pluginFree, "BASS_PluginFree");
		if (!exportsLoaded) {
			FreeLibrary(g_Bass.module);
			g_Bass = {};
			return false;
		}

		const DWORD version = g_Bass.getVersion();
		if ((version >> 16) < BASSVERSION) {
			ClientLog(LogLevel::Error, std::format("ClientAudioStreams: BASS version 2.4 or newer is required (loaded 0x{:08X})", version));
			FreeLibrary(g_Bass.module);
			g_Bass = {};
			return false;
		}

		std::string sslPath(pluginPath);
		sslPath += "bass_ssl.dll";
		g_Bass.sslPlugin = g_Bass.pluginLoad(sslPath.c_str(), 0);
		if (!g_Bass.sslPlugin) {
			ClientLog(LogLevel::Warning, std::format("ClientAudioStreams: BASS_PluginLoad({}) failed (err={})", sslPath, g_Bass.errorGetCode()));
		}

		return true;
	}

	bool IsValidUrl(const std::string& url)
	{
		if (url.empty() || url.size() > 255) {
			return false;
		}

		for (unsigned char ch : url) {
			if (ch < 0x20 || ch == 0x7F) {
				return false;
			}
		}

		auto startsWithIgnoringCase = [&url](const char* prefix) {
			for (size_t i = 0; prefix[i] != '\0'; ++i) {
				if (i >= url.size()) {
					return false;
				}
				const auto ch = static_cast<unsigned char>(url[i]);
				if (std::tolower(ch) != prefix[i]) {
					return false;
				}
			}
			return true;
		};
		return startsWithIgnoringCase("http://") || startsWithIgnoringCase("https://");
	}

	bool Enqueue(Command command)
	{
		if (!g_Initialized.load(std::memory_order_acquire)) {
			ClientLog(LogLevel::Warning, "ClientAudioStreams: command ignored because the audio manager is not initialized");
			return false;
		}

		{
			const std::lock_guard<std::mutex> lock(g_QueueMutex);
			if (g_StopRequested || g_Commands.size() >= MAX_QUEUED_COMMANDS) {
				ClientLog(LogLevel::Warning, "ClientAudioStreams: command queue is unavailable or full");
				return false;
			}
			g_Commands.push_back(std::move(command));
		}
		g_QueueCondition.notify_one();
		return true;
	}

	bool EnsureAudioDevice(bool& ownsDevice)
	{
		const HWND window = RsGlobal.ps ? RsGlobal.ps->window : nullptr;
		if (g_Bass.init(-1, 44100, 0, window, nullptr)) {
			ownsDevice = true;
			return true;
		}

		const int error = g_Bass.errorGetCode();
		if (error == BASS_ERROR_ALREADY) {
			ownsDevice = false;
			return true;
		}

		ClientLog(LogLevel::Error, std::format("ClientAudioStreams: BASS_Init failed (error={})", error));
		return false;
	}

	void ReleaseSlotStream(StreamSlot& slot)
	{
		if (slot.stream) {
			g_Bass.channelStop(slot.stream);
			g_Bass.streamFree(slot.stream);
			slot.stream = 0;
		}
		slot.paused = false;
	}

	void ApplyVolumeAndPan(HSTREAM stream, float baseVolume, bool usePosition,
		float sourceX, float sourceY, float sourceZ, float maxDistance,
		const ListenerState& listener)
	{
		float volume = baseVolume / MAX_VOLUME;
		float pan = 0.0f;
		if (usePosition) {
			if (!listener.valid) {
				volume = 0.0f;
			} else {
				const float dx = sourceX - listener.position.x;
				const float dy = sourceY - listener.position.y;
				const float dz = sourceZ - listener.position.z;
				const float distance = std::hypot(dx, dy, dz);
				if (!std::isfinite(distance) || distance >= maxDistance) {
					volume = 0.0f;
				} else {
					volume *= std::clamp(1.0f - distance / maxDistance, 0.0f, 1.0f);
					const float rightLength = std::sqrt(
						listener.right.x * listener.right.x
						+ listener.right.y * listener.right.y
						+ listener.right.z * listener.right.z);
					if (distance > 0.001f && rightLength > 0.001f) {
						pan = std::clamp(
							((dx / distance) * listener.right.x
								+ (dy / distance) * listener.right.y
								+ (dz / distance) * listener.right.z)
								/ rightLength,
							-1.0f, 1.0f);
					}
				}
			}
		}

		g_Bass.channelSetAttribute(stream, BASS_ATTRIB_VOL, volume);
		g_Bass.channelSetAttribute(stream, BASS_ATTRIB_PAN, pan);
	}

	bool OpenAndPlayUrl(uint8_t streamId, StreamSlot& slot, const std::string& url, bool& ownsDevice, bool& audioReady)
	{
		ReleaseSlotStream(slot);
		if (!audioReady) {
			audioReady = EnsureAudioDevice(ownsDevice);
			if (!audioReady) {
				return false;
			}
		}

		DWORD flags = 0;
		if (slot.loop) {
			flags |= BASS_SAMPLE_LOOP;
		}
		const HSTREAM stream = g_Bass.streamCreateUrl(url.c_str(), 0, flags, nullptr, nullptr);
		if (!stream) {
			ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: BASS_StreamCreateURL failed (error={})", streamId, g_Bass.errorGetCode()));
			return false;
		}

		slot.stream = stream;

		ListenerState listener;
		{
			const std::lock_guard<std::mutex> lock(g_ListenerMutex);
			listener = g_Listener;
		}
		ApplyVolumeAndPan(slot.stream, slot.volume, slot.usePosition, slot.x, slot.y, slot.z, slot.distance, listener);

		if (!g_Bass.channelPlay(slot.stream, TRUE)) {
			ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: BASS_ChannelPlay failed (error={})", streamId, g_Bass.errorGetCode()));
			ReleaseSlotStream(slot);
			return false;
		}

		ClientLog(LogLevel::Info, std::format("ClientAudioStreams[{}]: started direct audio stream (volume={}%, loop={}, positional={})", streamId, slot.volume, slot.loop, slot.usePosition));
		return true;
	}

	void StartStream(const Command& command, StreamSlot& slot, bool& ownsDevice, bool& audioReady)
	{
		slot.queue.clear();
		slot.volume = command.volume;
		slot.loop = command.loop;
		slot.usePosition = command.usePosition;
		slot.x = command.x;
		slot.y = command.y;
		slot.z = command.z;
		slot.distance = command.distance;
		OpenAndPlayUrl(command.streamId, slot, command.url, ownsDevice, audioReady);
	}

	void ProcessCommand(const Command& command, std::array<StreamSlot, MAX_STREAMS>& slots, bool& ownsDevice, bool& audioReady)
	{
		if (command.type == CommandType::StopAll) {
			for (StreamSlot& slot : slots) {
				ReleaseSlotStream(slot);
				slot.queue.clear();
			}
			return;
		}

		if (command.streamId >= slots.size()) {
			return;
		}

		StreamSlot& slot = slots[command.streamId];
		switch (command.type) {
		case CommandType::Play:
			StartStream(command, slot, ownsDevice, audioReady);
			break;
		case CommandType::Stop:
			ReleaseSlotStream(slot);
			slot.queue.clear();
			break;
		case CommandType::Pause:
			if (!slot.stream) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: pause/resume requested without an active stream", command.streamId));
				break;
			}
			if (command.pause) {
				if (!g_Bass.channelPause(slot.stream)) {
					ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: BASS_ChannelPause failed (error={})", command.streamId, g_Bass.errorGetCode()));
				} else {
					slot.paused = true;
				}
			} else if (!g_Bass.channelPlay(slot.stream, FALSE)) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: BASS_ChannelPlay resume failed (error={})", command.streamId, g_Bass.errorGetCode()));
			} else {
				slot.paused = false;
			}
			break;
		case CommandType::SetVolume:
			if (!slot.stream) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: volume update requested without an active stream", command.streamId));
				break;
			}
			slot.volume = command.volume;
			break;
		case CommandType::SetPosition:
			if (!slot.stream) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: position update requested without an active stream", command.streamId));
				break;
			}
			slot.usePosition = true;
			slot.x = command.x;
			slot.y = command.y;
			slot.z = command.z;
			slot.distance = command.distance;
			break;
		case CommandType::RemovePosition:
			if (!slot.stream) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: position reset requested without an active stream", command.streamId));
				break;
			}
			slot.usePosition = false;
			break;
		case CommandType::Seek: {
			if (!slot.stream) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: seek requested without an active stream", command.streamId));
				break;
			}
			const QWORD byteOffset = g_Bass.channelSeconds2Bytes(slot.stream, static_cast<double>(command.seekSeconds));
			if (byteOffset == static_cast<QWORD>(-1) || !g_Bass.channelSetPosition(slot.stream, byteOffset, BASS_POS_BYTE)) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: BASS_ChannelSetPosition failed (error={})", command.streamId, g_Bass.errorGetCode()));
			}
			break;
		}
		case CommandType::Queue:
			if (slot.queue.size() >= MAX_QUEUED_TRACKS) {
				ClientLog(LogLevel::Warning, std::format("ClientAudioStreams[{}]: track queue full", command.streamId));
				break;
			}
			if (!slot.stream) {
				OpenAndPlayUrl(command.streamId, slot, command.url, ownsDevice, audioReady);
			} else {
				slot.queue.push_back(command.url);
			}
			break;
		case CommandType::ClearQueue:
			slot.queue.clear();
			break;
		case CommandType::StopAll:
			break;
		}
	}

	void AudioWorker()
	{
		std::array<StreamSlot, MAX_STREAMS> slots {};
		bool ownsDevice = false;
		bool audioReady = false;
		while (true) {
			std::deque<Command> commands;
			{
				std::unique_lock<std::mutex> lock(g_QueueMutex);
				g_QueueCondition.wait_for(lock, std::chrono::milliseconds(16), [] {
					return g_StopRequested || !g_Commands.empty();
				});
				if (g_StopRequested) {
					break;
				}
				commands.swap(g_Commands);
			}

			// Coalesce superseded Play commands in the same batch so slow URLs do not stall newer requests.
			std::vector<bool> skipCommand(commands.size(), false);
			std::array<bool, MAX_STREAMS> supersededPlay {};
			for (size_t i = commands.size(); i > 0; --i) {
				const Command& cmd = commands[i - 1];
				if (cmd.type == CommandType::StopAll) {
					supersededPlay.fill(true);
				} else if (cmd.streamId < MAX_STREAMS) {
					if (cmd.type == CommandType::Play) {
						if (supersededPlay[cmd.streamId]) {
							skipCommand[i - 1] = true;
						} else {
							supersededPlay[cmd.streamId] = true;
						}
					} else if (cmd.type == CommandType::Stop) {
						supersededPlay[cmd.streamId] = true;
					}
				}
			}

			for (size_t i = 0; i < commands.size(); ++i) {
				if (!skipCommand[i]) {
					ProcessCommand(commands[i], slots, ownsDevice, audioReady);
				}
			}

			if (audioReady) {
				ListenerState listener;
				{
					const std::lock_guard<std::mutex> lock(g_ListenerMutex);
					listener = g_Listener;
				}

				for (uint8_t streamId = 0; streamId < MAX_STREAMS; ++streamId) {
					StreamSlot& slot = slots[streamId];
					if (!slot.stream) {
						continue;
					}
					ApplyVolumeAndPan(slot.stream, slot.volume, slot.usePosition,
						slot.x, slot.y, slot.z, slot.distance, listener);

					if (!slot.paused && g_Bass.channelIsActive(slot.stream) == BASS_ACTIVE_STOPPED) {
						ReleaseSlotStream(slot);
						if (!slot.queue.empty()) {
							std::string nextUrl = std::move(slot.queue.front());
							slot.queue.pop_front();
							OpenAndPlayUrl(streamId, slot, nextUrl, ownsDevice, audioReady);
						} else {
							ClientLog(LogLevel::Info, std::format("ClientAudioStreams[{}]: stream ended", streamId));
						}
					}
				}
			}
		}

		for (StreamSlot& slot : slots) {
			ReleaseSlotStream(slot);
			slot.queue.clear();
		}
		if (ownsDevice && audioReady) {
			g_Bass.free();
		}
	}

	bool IsValidSettings(float volume, float x, float y, float z, float distance, bool usePosition)
	{
		if (!std::isfinite(volume) || volume < 0.0f || volume > MAX_VOLUME
			|| !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)
			|| !std::isfinite(distance)) {
			return false;
		}
		return !usePosition || (distance > 0.0f && distance <= MAX_DISTANCE);
	}

}

bool Initialize(HMODULE pluginModule)
{
	if (g_Initialized.load(std::memory_order_acquire)) {
		return true;
	}
	if (!LoadBass(pluginModule)) {
		return false;
	}

	{
		const std::lock_guard<std::mutex> lock(g_QueueMutex);
		g_StopRequested = false;
		g_Commands.clear();
	}

	try {
		g_Worker = std::thread(AudioWorker);
	} catch (const std::exception& e) {
		ClientLog(LogLevel::Error, std::format("ClientAudioStreams: failed to start worker thread: {}", e.what()));
		FreeLibrary(g_Bass.module);
		g_Bass = {};
		return false;
	}
	g_Initialized.store(true, std::memory_order_release);
	ClientLog(LogLevel::Info, "ClientAudioStreams: initialized; audio device opens when the first stream is requested");
	return true;
}

void Shutdown()
{
	if (!g_Initialized.exchange(false, std::memory_order_acq_rel)) {
		return;
	}

	{
		const std::lock_guard<std::mutex> lock(g_QueueMutex);
		g_StopRequested = true;
		g_Commands.clear();
	}
	g_QueueCondition.notify_one();
	if (g_Worker.joinable()) {
		g_Worker.join();
	}

	if (g_Bass.sslPlugin && g_Bass.pluginFree) {
		g_Bass.pluginFree(g_Bass.sslPlugin);
		g_Bass.sslPlugin = 0;
	}
	if (g_Bass.free) {
		g_Bass.free();
	}
	FreeLibrary(g_Bass.module);
	g_Bass = {};
}

void Process()
{
	const CMatrix& camera = TheCamera.m_mCameraMatrix;
	const CVector& position = camera.pos;
	const CVector& right = camera.right;
	const bool valid = std::isfinite(position.x) && std::isfinite(position.y) && std::isfinite(position.z)
		&& std::isfinite(right.x) && std::isfinite(right.y) && std::isfinite(right.z)
		&& (right.x * right.x + right.y * right.y + right.z * right.z) > 0.001f;

	const std::lock_guard<std::mutex> lock(g_ListenerMutex);
	g_Listener.position = { position.x, position.y, position.z };
	g_Listener.right = { right.x, right.y, right.z };
	g_Listener.valid = valid;
}

bool Play(uint8_t streamId, const std::string& url, float volume, bool loop, bool usePosition,
	float x, float y, float z, float distance)
{
	if (streamId >= MAX_STREAMS) {
		ClientLog(LogLevel::Warning, std::format("ClientAudioStreams: rejected invalid streamId {}", streamId));
		return false;
	}

	if (!IsValidUrl(url) || !IsValidSettings(volume, x, y, z, distance, usePosition)) {
		ClientLog(LogLevel::Warning, "ClientAudioStreams: rejected invalid URL or playback options");
		return false;
	}

	Command command;
	command.type = CommandType::Play;
	command.streamId = streamId;
	command.url = url;
	command.volume = volume;
	command.loop = loop;
	command.usePosition = usePosition;
	command.x = x;
	command.y = y;
	command.z = z;
	command.distance = distance;
	return Enqueue(std::move(command));
}

bool Play(const std::string& url, float volume, bool loop, bool usePosition,
	float x, float y, float z, float distance)
{
	return Play(0, url, volume, loop, usePosition, x, y, z, distance);
}

bool Stop(uint8_t streamId)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	Command command;
	command.type = CommandType::Stop;
	command.streamId = streamId;
	return Enqueue(std::move(command));
}

bool Stop()
{
	return Stop(0);
}

bool StopAll()
{
	Command command;
	command.type = CommandType::StopAll;
	return Enqueue(std::move(command));
}

bool Pause(uint8_t streamId, bool pause)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	Command command;
	command.type = CommandType::Pause;
	command.streamId = streamId;
	command.pause = pause;
	return Enqueue(std::move(command));
}

bool Pause(bool pause)
{
	return Pause(0, pause);
}

bool SetVolume(uint8_t streamId, float volume)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	if (!std::isfinite(volume) || volume < 0.0f || volume > MAX_VOLUME) {
		ClientLog(LogLevel::Warning, std::format("ClientAudioStreams: rejected invalid volume {:.2f}", volume));
		return false;
	}

	Command command;
	command.type = CommandType::SetVolume;
	command.streamId = streamId;
	command.volume = volume;
	return Enqueue(std::move(command));
}

bool SetVolume(float volume)
{
	return SetVolume(0, volume);
}

bool SetPosition(uint8_t streamId, float x, float y, float z, float distance)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	if (!IsValidSettings(MAX_VOLUME, x, y, z, distance, true)) {
		ClientLog(LogLevel::Warning, "ClientAudioStreams: rejected invalid 3D position or distance");
		return false;
	}

	Command command;
	command.type = CommandType::SetPosition;
	command.streamId = streamId;
	command.x = x;
	command.y = y;
	command.z = z;
	command.distance = distance;
	return Enqueue(std::move(command));
}

bool SetPosition(float x, float y, float z, float distance)
{
	return SetPosition(0, x, y, z, distance);
}

bool RemovePosition(uint8_t streamId)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	Command command;
	command.type = CommandType::RemovePosition;
	command.streamId = streamId;
	return Enqueue(std::move(command));
}

bool RemovePosition()
{
	return RemovePosition(0);
}

bool Seek(uint8_t streamId, float seconds)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	if (!std::isfinite(seconds) || seconds < 0.0f) {
		ClientLog(LogLevel::Warning, std::format("ClientAudioStreams: rejected invalid seek offset {:.2f}", seconds));
		return false;
	}

	Command command;
	command.type = CommandType::Seek;
	command.streamId = streamId;
	command.seekSeconds = seconds;
	return Enqueue(std::move(command));
}

bool Queue(uint8_t streamId, const std::string& url)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	if (!IsValidUrl(url)) {
		ClientLog(LogLevel::Warning, "ClientAudioStreams: rejected invalid queue URL");
		return false;
	}

	Command command;
	command.type = CommandType::Queue;
	command.streamId = streamId;
	command.url = url;
	return Enqueue(std::move(command));
}

bool ClearQueue(uint8_t streamId)
{
	if (streamId >= MAX_STREAMS) {
		return false;
	}

	Command command;
	command.type = CommandType::ClearQueue;
	command.streamId = streamId;
	return Enqueue(std::move(command));
}

}
