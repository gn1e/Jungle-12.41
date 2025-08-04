#pragma once
#include <stdint.h>
#include <vector>

std::uintptr_t Imagebases(std::uintptr_t rva) {
	HMODULE hModule = GetModuleHandleW(nullptr);
	if (!hModule) {
		return 0;
	}

	auto base = reinterpret_cast<std::uintptr_t>(hModule);
	return base + rva;
}

namespace Offsetts {
	inline uint64_t ReadyToStartMatch = Imagebases(0x18ebda0);
	inline uint64_t SpawnDefaultPawnFor = Imagebases(0x18f6250);
	inline uint64_t ServerAcknowledgePossession = Imagebases(0x660750);
	inline uint64_t HandleStartingNewPlayer = Imagebases(0x1e108a0);
	inline uint64_t ServerExecuteInventoryItem = Imagebases(0x660750);
	inline uint64_t ServerAttemptAircraftJump = Imagebases(0x660750);
	inline uint64_t CreateNetDriver = Imagebases(0x4573990);
	inline uint64_t InitHost = Imagebases(0xd446f0);
	inline uint64_t PauseBeaconRequests = Imagebases(0x20dfad0);
	inline uint64_t InitListen = Imagebases(0xd44c40);
	inline uint64_t SetWorld = Imagebases(0x42c2b20);
	inline uint64_t WorldNetMode = Imagebases(0x45c9d90);
	inline uint64_t GIsClient = Imagebases(0x804b659);
	inline uint64_t TickFlush = Imagebases(0x42c3ed0);
	inline uint64_t GetMaxTickRate = Imagebases(0x4576310);
	inline uint64_t DispatchRequest = Imagebases(0x108d740);
	inline uint64_t StaticFindObject = Imagebases(0x2e1c4b0);
	inline uint64_t StaticLoadObject = Imagebases(0x2e1d7a0);
	inline uint64_t ApplyCharacterCustomization = Imagebases(0x2363ff0);
	inline uint64_t InternalTryActivateAbility = Imagebases(0x6b33f0);
	inline uint64_t InternalServerTryActivateAbility = Imagebases(0x660750);
	inline uint64_t ServerReplicateActors = Imagebases(0x1023f60);
	inline uint64_t Realloc = Imagebases(0x2b409c0);
	inline uint64_t ConstructAbilitySpec = Imagebases(0x6d6dd0);
	inline uint64_t InternalGiveAbility = Imagebases(0x6b19e0);
	inline uint64_t StartNewSafeZonePhase = Imagebases(0x18fd350);
	inline uint64_t PickTeam = Imagebases(0x18e7220);
	inline uint32_t ReadyToStartMatchVft = 0x101;
	inline uint32_t SpawnDefaultPawnForVft = 0xc8;
	inline uint32_t ServerAcknowledgePossessionVft = 0x10d;
	inline uint32_t HandleStartingNewPlayerVft = 0xce;
	inline uint32_t ServerExecuteInventoryItemVft = 0x20d;
	inline uint32_t ServerAttemptAircraftJumpVft = 0x89;
	inline uint32_t InternalServerTryActivateAbilityVft = 0xfa;
	inline uint64_t GameSessionPatch = Imagebases(0x1940c63);
	inline uint64_t EncryptionPatch = Imagebases(0x45cc30c);

	inline std::vector<uint64_t> Null = {
		Imagebases(0x3ca10c0),
		Imagebases(0x2d95e00),
		Imagebases(0x3262100),
		Imagebases(0x1e23840),
		Imagebases(0x2d95dc0)
	};

	inline std::vector<uint64_t> Ret = {
		Imagebases(0x4155600)
	};
}
