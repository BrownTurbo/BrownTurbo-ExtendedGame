#include "main.h"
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

#include <RakHook/rakhook.hpp>
#include <Events.h>
#include <MinHook.h>

#include <chrono>
#include <format>
#include <thread>

#include "../pluginconfig.h"

using GameLoop_t = void(__cdecl*)();
static GameLoop_t orig_game_loop = nullptr;

static void hooked_game_loop()
{
	if (orig_game_loop) {
		orig_game_loop();
	}
	ExtendedGamePlugin::Instance().OnGameProcess();
}

namespace {
DWORD WINAPI BootstrapThreadProc(LPVOID parameter)
{
	auto* plugin = static_cast<ExtendedGamePlugin*>(parameter);
	if (!plugin) {
		return 0;
	}

	ClientLog(LogLevel::Info, "Bootstrap thread started; waiting for the game and SA-MP to initialize...");
	while (!plugin->IsStopping() && (!IsSampLoaded() || !IsGameInitialized())) {
		Sleep(100);
	}

	if (plugin->IsStopping()) {
		return 0;
	}

	plugin->Init(plugin->GetPluginModule());
	if (plugin->IsEventHooked() && !plugin->IsStopping()) {
		plugin->InitializeRakHookThread();
	}
	return 0;
}
}

bool ExtendedGamePlugin::StartBootstrap(HMODULE hModule)
{
	m_hModule = hModule;

	// ASI plugins are process-lifetime modules. Pin this DLL so callbacks and the
	// bootstrap worker can never execute code from an unloaded image. This ASI is
	// intentionally not hot-unloadable; it remains resident until process exit.
	HMODULE pinnedModule = nullptr;
	if (!GetModuleHandleExW(
			GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
			reinterpret_cast<LPCWSTR>(&BootstrapThreadProc),
			&pinnedModule)) {
		OutputDebugStringW(L"BrownTurbo-ExtendedGame: failed to pin module; refusing to start.\n");
		return false;
	}

	m_hBootstrapThread = CreateThread(nullptr, 0, BootstrapThreadProc, this, 0, nullptr);
	if (!m_hBootstrapThread) {
		OutputDebugStringW(L"BrownTurbo-ExtendedGame: failed to create bootstrap thread.\n");
		// The module remains pinned by design; loading it without initialization is
		// safer than allowing a worker or hook to outlive an unloadable module.
		return true;
	}
	return true;
}

void ExtendedGamePlugin::Init(HMODULE hModule)
{
	m_hModule = hModule;
	ClientLog(LogLevel::Info, std::format("BrownTurbo-ExtendedGame v{}.{}.{}.{}-{} bootstrap initialization", PLUGIN_VERSION_MAJOR, PLUGIN_VERSION_MINOR, PLUGIN_VERSION_PATCH, PLUGIN_VERSION_BUILD, PLUGIN_PHASE));

	// Do not initialize game subsystems here. This function runs on the bootstrap
	// worker; game-facing subsystem initialization is deferred to the first
	// CGame::Process callback on the game thread.
	const MH_STATUS initializeStatus = MH_Initialize();
	if (initializeStatus != MH_OK && initializeStatus != MH_ERROR_ALREADY_INITIALIZED) {
		ClientLog(LogLevel::Error, std::format("MinHook initialization failed (status={})", static_cast<int>(initializeStatus)));
		return;
	}

	const MH_STATUS createStatus = MH_CreateHook(
		reinterpret_cast<void*>(0x53BEE0),
		reinterpret_cast<void*>(&hooked_game_loop),
		reinterpret_cast<void**>(&orig_game_loop));

	// MH_ERROR_ALREADY_CREATED does not prove that the existing hook belongs to
	// this plugin, nor that orig_game_loop contains our trampoline. Never enable it.
	if (createStatus != MH_OK || !orig_game_loop) {
		ClientLog(LogLevel::Error, std::format("Failed to create CGame::Process hook (status={}, trampoline={})", static_cast<int>(createStatus), orig_game_loop != nullptr));
		return;
	}

	const MH_STATUS enableStatus = MH_EnableHook(reinterpret_cast<void*>(0x53BEE0));
	if (enableStatus != MH_OK) {
		MH_RemoveHook(reinterpret_cast<void*>(0x53BEE0));
		orig_game_loop = nullptr;
		ClientLog(LogLevel::Error, std::format("Failed to enable CGame::Process hook (status={})", static_cast<int>(enableStatus)));
		return;
	}

	m_bEventHooked = true;
	ClientLog(LogLevel::Info, "CGame::Process (0x53BEE0) hooked via MinHook; game subsystems will initialize on the game thread.");
}

void ExtendedGamePlugin::InitializeRakHookThread()
{
	ClientLog(LogLevel::Info, "InitializeRakHookThread started, waiting for RakHook readiness...");

	while (!m_bStopRequested.load(std::memory_order_acquire) && !m_bRakHookReady.load(std::memory_order_acquire)) {
		if (IsSampLoaded() && IsGameInitialized()) {
			if (rakhook::initialize()) {
				m_bRakHookInitialized = true;
				if (PacketHandler::Initialize()) {
					m_bPacketHandlerInitialized = true;
					m_bAudioInitialized.store(ClientAudioStreams::Initialize(m_hModule), std::memory_order_release);
					m_bRakHookReady.store(true, std::memory_order_release);
					ClientLog(LogLevel::Info, std::format("rakhook initialized successfully (samp_version={})", static_cast<int>(rakhook::samp_version())));
					SendMsg(0x00FF00AA, "{00FF00}[BrownTurbo-ExtendedGame]{FFFFFF} ASI Plugin initialized.");
					return;
				}

				ClientLog(LogLevel::Error, "PacketHandler initialization failed; destroying RakHook and retrying.");
				rakhook::destroy();
				m_bRakHookInitialized = false;
			}
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
}

void ExtendedGamePlugin::InitializeGameSystems()
{
	if (m_bGameSystemsInitializationAttempted) {
		return;
	}
	m_bGameSystemsInitializationAttempted = true;

	// This method is called from hooked_game_loop, therefore all game-facing
	// initialization below runs on GTA:SA's game thread rather than under DllMain
	// or on the bootstrap worker.
	m_bCJInitialized = CJManager::Initialize();
	m_bGameExtensionsInitialized = GameExtensions::Initialize();
	m_bProgressBarsInitialized = ClientProgressBars::Initialize();
	m_bTextDrawRotationInitialized = TextDrawRotation::Initialize();
	m_bWaterZonesInitialized = WaterZones::Initialize();
	m_bRoadsInitialized = RoadsManager::Instance().Initialize();
	m_bGPSInitialized = GPSManager::Instance().Initialize();

	m_bModel0HookInstalled = m_bCJInitialized && m_bGameExtensionsInitialized && m_bProgressBarsInitialized && m_bTextDrawRotationInitialized && m_bWaterZonesInitialized && m_bRoadsInitialized && m_bGPSInitialized;

	if (m_bModel0HookInstalled) {
		ClientLog(LogLevel::Info, "Game-thread initialization completed for CJ, gameplay extensions, progress bars, textdraw rotation, water zones, roads, and GPS.");
	} else {
		ClientLog(LogLevel::Error, std::format("Partial game subsystem initialization: CJ={}, GameExtensions={}, ProgressBars={}, TextDrawRotation={}, WaterZones={}, Roads={}, GPS={}", m_bCJInitialized, m_bGameExtensionsInitialized, m_bProgressBarsInitialized, m_bTextDrawRotationInitialized, m_bWaterZonesInitialized, m_bRoadsInitialized, m_bGPSInitialized));
	}
}

void ExtendedGamePlugin::OnGameProcess()
{
	InitializeGameSystems();

	static bool s_bClothesInit = false;
	if (m_bCJInitialized && !s_bClothesInit) {
		s_bClothesInit = true;
		CJManager::EnsureClothesSystemInitialized();
	}

	if (m_bGameExtensionsInitialized)
		GameExtensions::Process();
	if (m_bAudioInitialized.load(std::memory_order_acquire))
		ClientAudioStreams::Process();
	if (m_bTextDrawRotationInitialized)
		TextDrawRotation::Process();
	if (m_bWaterZonesInitialized)
		WaterZones::Process();
	if (m_bRoadsInitialized)
		RoadsManager::Instance().Process();
	if (m_bGPSInitialized)
		GPSManager::Instance().Process();

	if (m_bRakHookReady.load(std::memory_order_acquire)) {
		PacketHandler::Process();
		if (m_bCJInitialized)
			CJManager::Process();
	}
}

void ExtendedGamePlugin::Shutdown()
{
	m_bStopRequested.store(true, std::memory_order_release);

	// Shutdown is an explicit, out-of-DllMain operation. Wait for bootstrap to
	// finish before dismantling any subsystem it may still be initializing.
	if (m_hBootstrapThread && GetThreadId(m_hBootstrapThread) != GetCurrentThreadId()) {
		WaitForSingleObject(m_hBootstrapThread, INFINITE);
	}
	if (m_hBootstrapThread) {
		CloseHandle(m_hBootstrapThread);
		m_hBootstrapThread = nullptr;
	}

	if (m_bPacketHandlerInitialized) {
		PacketHandler::Shutdown();
		m_bPacketHandlerInitialized = false;
	}
	if (m_bRakHookInitialized) {
		rakhook::destroy();
		m_bRakHookInitialized = false;
	}
	m_bRakHookReady.store(false, std::memory_order_release);

	if (m_bEventHooked) {
		MH_DisableHook(reinterpret_cast<void*>(0x53BEE0));
		MH_RemoveHook(reinterpret_cast<void*>(0x53BEE0));
		m_bEventHooked = false;
		orig_game_loop = nullptr;
	}

	if (m_bAudioInitialized.exchange(false, std::memory_order_acq_rel)) {
		ClientAudioStreams::Shutdown();
	}
	if (m_bGPSInitialized) {
		GPSManager::Instance().Shutdown();
		m_bGPSInitialized = false;
	}
	if (m_bRoadsInitialized) {
		RoadsManager::Instance().Shutdown();
		m_bRoadsInitialized = false;
	}
	if (m_bWaterZonesInitialized) {
		WaterZones::Shutdown();
		m_bWaterZonesInitialized = false;
	}
	if (m_bProgressBarsInitialized) {
		ClientProgressBars::Shutdown();
		m_bProgressBarsInitialized = false;
	}
	if (m_bTextDrawRotationInitialized) {
		TextDrawRotation::Shutdown();
		m_bTextDrawRotationInitialized = false;
	}
	if (m_bGameExtensionsInitialized) {
		GameExtensions::Shutdown();
		m_bGameExtensionsInitialized = false;
	}
	if (m_bCJInitialized) {
		CJManager::Shutdown();
		m_bCJInitialized = false;
	}
	m_bModel0HookInstalled = false;
	ClientLog(LogLevel::Info, "BrownTurbo-ExtendedGame shutdown completed.");
}

BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason) {
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hModule);
		return ExtendedGamePlugin::Instance().StartBootstrap(hModule) ? TRUE : FALSE;

	case DLL_PROCESS_DETACH:
		// Do not wait, join threads, remove hooks, log, or destroy C++ objects here:
		// DllMain runs under the loader lock. The module is pinned for ASI lifetime,
		// and Windows tears down process-owned resources at process termination.
		(void)lpReserved;
		break;
	}
	return TRUE;
}
