#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "cj_manager.h"
#include "packet_handler.h"

class ExtendedGamePlugin {
public:
	static ExtendedGamePlugin& Instance()
	{
		static ExtendedGamePlugin instance;
		return instance;
	}

	bool StartBootstrap(HMODULE hModule);
	void Init(HMODULE hModule);
	void Shutdown();
	void OnGameProcess();
	void InitializeRakHookThread();

	bool IsModel0HookInstalled() const { return m_bModel0HookInstalled; }
	bool IsRakHookReady() const { return m_bRakHookReady.load(std::memory_order_acquire); }
	bool IsStopping() const { return m_bStopRequested.load(std::memory_order_acquire); }
	bool IsEventHooked() const { return m_bEventHooked; }
	HMODULE GetPluginModule() const { return m_hModule; }

private:
	ExtendedGamePlugin() = default;
	~ExtendedGamePlugin() = default;
	ExtendedGamePlugin(const ExtendedGamePlugin&) = delete;
	ExtendedGamePlugin& operator=(const ExtendedGamePlugin&) = delete;

	void InitializeGameSystems();

	HMODULE m_hModule = nullptr;
	HANDLE m_hBootstrapThread = nullptr;
	std::atomic_bool m_bStopRequested { false };
	std::atomic_bool m_bRakHookReady { false };
	bool m_bEventHooked = false;
	bool m_bGameSystemsInitializationAttempted = false;
	bool m_bModel0HookInstalled = false;
	bool m_bCJInitialized = false;
	bool m_bGameExtensionsInitialized = false;
	bool m_bProgressBarsInitialized = false;
	bool m_bTextDrawRotationInitialized = false;
	bool m_bWaterZonesInitialized = false;
	bool m_bRoadsInitialized = false;
	bool m_bGPSInitialized = false;
	std::atomic_bool m_bAudioInitialized { false };
	bool m_bPacketHandlerInitialized = false;
	bool m_bRakHookInitialized = false;
};
