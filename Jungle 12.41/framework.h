#pragma once
#include <windows.h>
#include <iostream>
#include <vector>
#include <memory>
#include "./Other/hooks.h"
#include <thread>
#include <intrin.h>
#include <stdint.h>
#include <array>
#include "SDK/SDK.hpp"
#include "Dependencies/MinHook.h"
#include "Other/logger.h"
using namespace std;
using namespace SDK;



#define LogHooks       LogGameplay

inline std::array<uint64_t, 5> NullFuncs = { 0x3ca10c0, 0x2d95e00, 0x3262100, 0x1e23840, 0x2d95dc0 };
inline std::array<uint64_t, 2> RetOneFuncs = { 0x4155600, 0x2DBCBA0 };

std::uintptr_t Imagebase(std::uintptr_t rva) {
	HMODULE hModule = GetModuleHandleW(nullptr);
	if (!hModule) {
		return 0;
	}

	auto base = reinterpret_cast<std::uintptr_t>(hModule);
	return base + rva;
}

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(__int64(Offsetts::ServerReplicateActors));

//

AFortGameModeAthena* GetGameMode()
{
	UWorld* World = UWorld::GetWorld();
	return World ? (AFortGameModeAthena*)World->AuthorityGameMode : nullptr;
}

AFortGameStateAthena* GetGameState()
{
	UWorld* World = UWorld::GetWorld();
	return (AFortGameStateAthena*)World->GameState;
}

//

inline void* GetVFT(UObject* Object) {
	return *(void**)Object;
}

inline void VirtualHook(void** VFT, int Index, LPVOID Hook, void** OG = nullptr)
{
	if (OG)
		*OG = VFT[Index];

	DWORD Protect;
	VirtualProtect(&VFT[Index], sizeof(void*), PAGE_EXECUTE_READWRITE, &Protect);
	VFT[Index] = Hook;
	VirtualProtect(&VFT[Index], sizeof(void*), Protect, &Protect);
}

//

void ReturnNull() {
	return;
}

int ReturnOne() {
	return 1;
}

int ReturnTrue() {
	return true;
}

void (*TickFlushOG)(UNetDriver*);
void TickFlush(UNetDriver* GameMode)
{
	if (!GameMode) return;
	if (GameMode->ClientConnections.Num() > 0 && GameMode->ReplicationDriver && !GameMode->ClientConnections[0]->InternalAck)
		ServerReplicateActors(GameMode->ReplicationDriver);
	return TickFlushOG(GameMode);
}

void (*DispatchReqOG)(__int64 reqContext, __int64* reqData, int reqType);
void DispatchReqHook(__int64 reqContext, __int64* reqData, int reqType)
{
	return DispatchReqOG(reqContext, reqData, true ? 3 : reqType);
}

BYTE* __fastcall ChangeGameSessionId()
{
	static BYTE* sessionId = nullptr;
	return sessionId;
}

//

namespace Misc {
	void HookAll() {
		MH_CreateHook((LPVOID)Offsetts::TickFlush, TickFlush, (void**)&TickFlushOG);
		MH_EnableHook((LPVOID)Offsetts::TickFlush);
		MH_CreateHook((LPVOID)Offsetts::DispatchRequest, DispatchReqHook, (void**)&DispatchReqOG);
		MH_EnableHook((LPVOID)Offsetts::DispatchRequest);
		uint64_t SessionIdOffset = Offsetts::Null[3];
		MH_CreateHook((LPVOID)SessionIdOffset, ChangeGameSessionId, nullptr);
		MH_EnableHook((LPVOID)SessionIdOffset);
		for (auto& addr : Offsetts::Ret) {
			MH_CreateHook((LPVOID)addr, ReturnNull, nullptr);
			MH_EnableHook((LPVOID)addr);
		}

		for (auto& addr : Offsetts::Null) {
			MH_CreateHook((LPVOID)addr, ReturnNull, nullptr);
			MH_EnableHook((LPVOID)addr);
		}
	}
}

template<typename T>
T* Cast(UObject* Object, bool bForceCheck = true)
{
	if (Object)
	{
		if (bForceCheck)
		{
			return Object->IsA(T::StaticClass()) ? (T*)Object : nullptr;
		}
		else
		{
			return (T*)Object;
		}
	}
	return nullptr;
}

template<typename T>
T* GetDefObj()
{
	return (T*)T::StaticClass()->DefaultObject;
}