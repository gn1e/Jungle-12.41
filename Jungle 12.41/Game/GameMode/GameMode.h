#pragma once
#include "..\..\framework.h"
#include "..\..\Other\logger.h"
#include "..\..\Other\globals.h"
#include "..\..\Other\hooks.h"
#define LogGameMode "LogGameMode"

inline auto CreateNetDriver = (SDK::UNetDriver * (*)(SDK::UEngine*, SDK::UWorld*, SDK::FName))(Imagebase(0x4573990));
inline auto InitListen = (bool (*)(SDK::UNetDriver*, SDK::UWorld*, SDK::FURL&, bool, SDK::FString&))(Imagebase(0xD44C40));
inline auto SetWorld = (void (*)(SDK::UNetDriver*, SDK::UWorld*))(Imagebase(0x42C2B20));

static bool (*ReadyToStartMatchOG)(AFortGameModeAthena* GameMode);

bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
{
    UE_LOG(LogGameMode, Log, "ReadyToStartMatch called");

    if (!GameMode) {
        UE_LOG(LogGameMode, Error, "GameMode is null.");
        return false;
    }

    int AliveCount = GameMode->AlivePlayers.Num();
    UE_LOG(LogGameMode, Log, "ReadyToStartMatch is Ready!");

    return AliveCount > 0;
}


APawn* SpawnDefaultPawnFor(AGameModeBase* GameMode, AController* NewPlayer, AActor* StartSpot)
{
	if (NewPlayer && StartSpot)
	{
		auto GetTransform = StartSpot->GetTransform();

		return GameMode->SpawnDefaultPawnAtTransform(NewPlayer, GetTransform);
	}
	return 0;
}

namespace GameMode {
    void HookAll() {
        MH_CreateHook((LPVOID)Offsetts::ReadyToStartMatch, ReadyToStartMatch, (void**)&ReadyToStartMatchOG);
        MH_EnableHook((LPVOID)Offsetts::ReadyToStartMatch);
        MH_CreateHook((LPVOID)Offsetts::SpawnDefaultPawnFor, SpawnDefaultPawnFor, nullptr);
        MH_EnableHook((LPVOID)Offsetts::SpawnDefaultPawnFor);
    }
}
