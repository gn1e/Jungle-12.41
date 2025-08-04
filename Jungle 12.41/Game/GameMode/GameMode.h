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
		bIsListening = true;
		FName GameNetDriver = UKismetStringLibrary::Conv_StringToName(TEXT("GameNetDriver"));
		UNetDriver* NetDriver = CreateNetDriver(UEngine::GetEngine(), UWorld::GetWorld(), GameNetDriver);

		UWorld::GetWorld()->NetDriver = NetDriver;

		if (UWorld::GetWorld()->NetDriver) {
			UWorld::GetWorld()->NetDriver->NetDriverName = GameNetDriver;
			UWorld::GetWorld()->NetDriver->World = UWorld::GetWorld();

			FURL URL{};
			URL.Port = SettingsInfo.Port;
			InitListen(UWorld::GetWorld()->NetDriver, UWorld::GetWorld(), URL, false, {});

			SetWorld(UWorld::GetWorld()->NetDriver, UWorld::GetWorld());

			for (int i = 0; i < UWorld::GetWorld()->LevelCollections.Num(); i++)
			{
				UWorld::GetWorld()->LevelCollections[i].NetDriver = NetDriver;
			}

			SetConsoleTitleA("Jungle 12.41 || Listening!");
			UE_LOG(LogGameMode, Log, "Listening on port 7777!");

			GameMode->bWorldIsReady = true;
		}
		GameMode->bWorldIsReady = true;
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
