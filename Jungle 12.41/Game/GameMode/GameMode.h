#pragma once
#include "..\..\framework.h"
#include "..\..\Other\logger.h"
#include "..\..\Other\globals.h"
#include "..\..\Other\hooks.h"
#define LogGameMode "LogGameMode"

inline auto CreateNetDriver = (SDK::UNetDriver * (*)(SDK::UEngine*, SDK::UWorld*, SDK::FName)) (Imagebase(0x4573990));
inline auto InitListen = (bool (*)(SDK::UNetDriver*, SDK::UWorld*, SDK::FURL&, bool, UC::FString)) (Imagebase(0xD44C40));
inline auto SetWorld = (void (*)(SDK::UNetDriver*, SDK::UWorld*)) (Imagebase(0x42C2B20));

static bool (*ReadyToStartMatchOG)(AFortGameModeAthena*); 
bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
{
	AFortGameStateAthena* GameState = (AFortGameStateAthena*)GameMode->GameState;

	static bool bLoadedPlaylist = false;
	static bool bIsListening = false;

	if (!bLoadedPlaylist) {
		UE_LOG(LogGameMode, Log, "bLoadedPlaylist");
		bLoadedPlaylist = true;
		UFortPlaylistAthena* Playlist = nullptr;

		if (PlaylistInfo.bSolos) {
			Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultSolo.Playlist_DefaultSolo");
		}
		else if (PlaylistInfo.bDuos) {
			Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultDuo.Playlist_DefaultDuo");
		}
		else if (PlaylistInfo.Arena.bSolos) {
			Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_ShowdownAlt_Solo.Playlist_ShowdownAlt_Solo");
		}

		float TimeSeconds = GetDefObj<UGameplayStatics>()->GetTimeSeconds(UWorld::GetWorld());

		GameState->CurrentPlaylistInfo.BasePlaylist = Playlist;
		GameState->CurrentPlaylistInfo.OverridePlaylist = Playlist;
		GameState->CurrentPlaylistInfo.PlaylistReplicationKey++;
		GameState->CurrentPlaylistInfo.MarkArrayDirty();
		GameState->CurrentPlaylistId = Playlist->PlaylistId;
		GameMode->CurrentPlaylistId = Playlist->PlaylistId;
		GameMode->CurrentPlaylistName = Playlist->PlaylistName;

		GameState->AirCraftBehavior = Playlist->AirCraftBehavior;
		GameState->CachedSafeZoneStartUp = Playlist->SafeZoneStartUp;

		GameState->bGameModeWillSkipAircraft = Playlist->bSkipAircraft;
		GameMode->bSpawnAllStuff = true;

		GameState->WarmupCountdownEndTime = TimeSeconds + 100.f;
		GameState->WarmupCountdownStartTime = TimeSeconds;
		GameMode->WarmupEarlyCountdownDuration = 100.f;
		GameMode->WarmupCountdownDuration = 100.f;
		GameMode->WarmupRequiredPlayerCount = 1;
	}

	if (!GameState->MapInfo)
		return false;

	if (!bIsListening) {
		UE_LOG(LogGameMode, Log, "bIsListening");
		bIsListening = true;
		FName GameNetDriver = UKismetStringLibrary::Conv_StringToName(TEXT("GameNetDriver"));
		UNetDriver* NetDriver = CreateNetDriver(UEngine::GetEngine(), UWorld::GetWorld(), GameNetDriver);
		NetDriver->World = UWorld::GetWorld();
		NetDriver->NetDriverName = GameNetDriver;

		FString Error;
		FURL InURL = FURL();
		InURL.Port = 7777;

		InitListen(NetDriver, UWorld::GetWorld(), InURL, false, Error);
		SetWorld(NetDriver, UWorld::GetWorld());

		UWorld::GetWorld()->NetDriver = NetDriver;
		UWorld::GetWorld()->LevelCollections[0].NetDriver = NetDriver;
		UWorld::GetWorld()->LevelCollections[1].NetDriver = NetDriver;

		SetConsoleTitleA("Jungle 12.41 || Listening!");
		GameMode->bWorldIsReady = true;

		GameState->OnRep_CurrentPlaylistId();
		GameState->OnRep_CurrentPlaylistInfo();
	}

	bool Ret = false;
	Ret = ReadyToStartMatchOG(GameMode);
	return Ret;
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
