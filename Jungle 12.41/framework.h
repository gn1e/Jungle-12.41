#pragma once
#include <windows.h>
#include <iostream>
#include <vector>
#include <memory>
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

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(__int64(Imagebase(0x1023F60)));

//

AFortGameModeAthena* GetGameMode()
{
	return (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;
}

AFortGameStateAthena* GetGameState()
{
	return (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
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
	VirtualProtect(VFT[Index], sizeof(uintptr_t), PAGE_EXECUTE_READWRITE, &Protect);
	VFT[Index] = Hook;
	VirtualProtect(VFT[Index], sizeof(uintptr_t), Protect, &Protect);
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
		MH_CreateHook((LPVOID)Imagebase(0x42C3ED0), TickFlush, (void**)&TickFlushOG);
		MH_EnableHook((LPVOID)Imagebase(0x42C3ED0));
		MH_CreateHook((LPVOID)Imagebase(0x108d740), DispatchReqHook, (void**)&DispatchReqOG);
		MH_EnableHook((LPVOID)Imagebase(0x108d740));
		MH_CreateHook((LPVOID)Imagebase(0x1e23840), ChangeGameSessionId, nullptr);
		MH_EnableHook((LPVOID)Imagebase(0x1e23840));
		for (auto& Retone : RetOneFuncs) {
			MH_CreateHook((LPVOID)Imagebase(Retone), ReturnOne, nullptr);
			MH_EnableHook((LPVOID)Imagebase(Retone));
		}

		for (auto& NullFuncs : NullFuncs) {
			MH_CreateHook((LPVOID)Imagebase(NullFuncs), ReturnNull, nullptr);
			MH_EnableHook((LPVOID)Imagebase(NullFuncs));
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