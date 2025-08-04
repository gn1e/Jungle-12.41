#pragma once
#include <stdint.h>
#include <vector>
#include "../framework.h"

namespace Offsets {
	inline uint64_t ReadyToStartMatch = Imagebase(0x18ebda0);
	inline uint64_t SpawnDefaultPawnFor = Imagebase(0x18f6250);
	inline uint64_t ServerAcknowledgePossession = Imagebase(0x660750);
	inline uint64_t HandleStartingNewPlayer = Imagebase(0x1e108a0);
	inline uint64_t ServerExecuteInventoryItem = Imagebase(0x660750);
	inline uint64_t ServerAttemptAircraftJump = Imagebase(0x660750);
	inline uint64_t CreateNetDriver = Imagebase(0x4573990);
	inline uint64_t InitHost = Imagebase(0xd446f0);
	inline uint64_t PauseBeaconRequests = Imagebase(0x20dfad0);
	inline uint64_t InitListen = Imagebase(0xd44c40);
	inline uint64_t SetWorld = Imagebase(0x42c2b20);
	inline uint64_t WorldNetMode = Imagebase(0x45c9d90);
	inline uint64_t GIsClient = Imagebase(0x804b659);
	inline uint64_t TickFlush = Imagebase(0x42c3ed0);
	inline uint64_t GetMaxTickRate = Imagebase(0x4576310);
	inline uint64_t DispatchRequest = Imagebase(0x108d740);
	inline uint64_t StaticFindObject = Imagebase(0x2e1c4b0);
	inline uint64_t StaticLoadObject = Imagebase(0x2e1d7a0);
	inline uint64_t ApplyCharacterCustomization = Imagebase(0x2363ff0);
	inline uint64_t InternalTryActivateAbility = Imagebase(0x6b33f0);
	inline uint64_t InternalServerTryActivateAbility = Imagebase(0x660750);
	inline uint64_t ServerReplicateActors = Imagebase(0x1023f60);
	inline uint64_t Realloc = Imagebase(0x2b409c0);
	inline uint64_t ConstructAbilitySpec = Imagebase(0x6d6dd0);
	inline uint64_t InternalGiveAbility = Imagebase(0x6b19e0);
	inline uint64_t StartNewSafeZonePhase = Imagebase(0x18fd350);
	inline uint64_t PickTeam = Imagebase(0x18e7220);
	inline uint32_t ReadyToStartMatchVft = 0x101;
	inline uint32_t SpawnDefaultPawnForVft = 0xc8;
	inline uint32_t ServerAcknowledgePossessionVft = 0x10d;
	inline uint32_t HandleStartingNewPlayerVft = 0xce;
	inline uint32_t ServerExecuteInventoryItemVft = 0x20d;
	inline uint32_t ServerAttemptAircraftJumpVft = 0x89;
	inline uint32_t InternalServerTryActivateAbilityVft = 0xfa;
	inline uint64_t GameSessionPatch = Imagebase(0x1940c63);
	inline uint64_t EncryptionPatch = Imagebase(0x45cc30c);

	inline std::vector<uint64_t> Null = {
		Imagebase(0x3ca10c0),
		Imagebase(0x2d95e00),
		Imagebase(0x3262100),
		Imagebase(0x1e23840),
		Imagebase(0x2d95dc0)
	};

	inline std::vector<uint64_t> Ret = {
		Imagebase(0x4155600)
	};
}
