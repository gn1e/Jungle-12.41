#pragma once
#include <stdint.h>
#include <vector>

std::uintptr_t imagebase(std::uintptr_t rva) {
	HMODULE hModule = GetModuleHandleW(nullptr);
	if (!hModule) {
		return 0;
	}

	auto base = reinterpret_cast<std::uintptr_t>(hModule);
	return base + rva;
}

namespace Offsetts {
	inline uint64_t ReadyToStartMatch = imagebase(0x18ebda0);
	inline uint64_t SpawnDefaultPawnFor = imagebase(0x18f6250);
	inline uint64_t ServerAcknowledgePossession = imagebase(0x660750);
	inline uint64_t HandleStartingNewPlayer = imagebase(0x1e108a0);
	inline uint64_t ServerExecuteInventoryItem = imagebase(0x660750);
	inline uint64_t ServerAttemptAircraftJump = imagebase(0x660750);
	inline uint64_t CreateNetDriver = imagebase(0x4573990);
	inline uint64_t InitHost = imagebase(0xd446f0);
	inline uint64_t PauseBeaconRequests = imagebase(0x20dfad0);
	inline uint64_t InitListen = imagebase(0xd44c40);
	inline uint64_t SetWorld = imagebase(0x42c2b20);
	inline uint64_t WorldNetMode = imagebase(0x45c9d90);
	inline uint64_t GIsClient = imagebase(0x804b659);
	inline uint64_t TickFlush = imagebase(0x42c3ed0);
	inline uint64_t GetMaxTickRate = imagebase(0x4576310);
	inline uint64_t DispatchRequest = imagebase(0x108d740);
	inline uint64_t StaticFindObject = imagebase(0x2e1c4b0);
	inline uint64_t StaticLoadObject = imagebase(0x2e1d7a0);
	inline uint64_t ApplyCharacterCustomization = imagebase(0x2363ff0);
	inline uint64_t InternalTryActivateAbility = imagebase(0x6b33f0);
	inline uint64_t InternalServerTryActivateAbility = imagebase(0x660750);
	inline uint64_t ServerReplicateActors = imagebase(0x1023f60);
	inline uint64_t Realloc = imagebase(0x2b409c0);
	inline uint64_t ConstructAbilitySpec = imagebase(0x6d6dd0);
	inline uint64_t InternalGiveAbility = imagebase(0x6b19e0);
	inline uint64_t StartNewSafeZonePhase = imagebase(0x18fd350);
	inline uint64_t PickTeam = imagebase(0x18e7220);
	inline uint32_t ReadyToStartMatchVft = 0x101;
	inline uint32_t SpawnDefaultPawnForVft = 0xc8;
	inline uint32_t ServerAcknowledgePossessionVft = 0x10d;
	inline uint32_t HandleStartingNewPlayerVft = 0xce;
	inline uint32_t ServerExecuteInventoryItemVft = 0x20d;
	inline uint32_t ServerAttemptAircraftJumpVft = 0x89;
	inline uint32_t InternalServerTryActivateAbilityVft = 0xfa;
	inline uint64_t GameSessionPatch = imagebase(0x1940c63);
	inline uint64_t EncryptionPatch = imagebase(0x45cc30c);

	inline std::vector<uint64_t> Null = {
		imagebase(0x3ca10c0),
		imagebase(0x2d95e00),
		imagebase(0x3262100),
		imagebase(0x1e23840),
		imagebase(0x2d95dc0),
		imagebase(0x2d95e00)
	};

	inline std::vector<uint64_t> Ret = {
		imagebase(0x4155600)
	};
}
