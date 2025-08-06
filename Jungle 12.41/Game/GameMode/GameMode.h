#pragma once
#include "..\..\framework.h"
#include "..\..\Other\logger.h"
#include "..\..\Other\globals.h"
#include "..\..\Other\hooks.h"

#define LogGameMode "LogGameMode"
#define LogLevelLoad   LogWorld

inline auto CreateNetDriver = (SDK::UNetDriver * (*)(SDK::UEngine*, SDK::UWorld*, SDK::FName))(Imagebase(0x4573990));
inline auto InitListen = (bool (*)(SDK::UNetDriver*, SDK::UWorld*, SDK::FURL&, bool, SDK::FString&))(Imagebase(0xD44C40));
inline auto SetWorld = (void (*)(SDK::UNetDriver*, SDK::UWorld*))(Imagebase(0x42C2B20));

inline UFortEngine* GEngine = *(UFortEngine**)(Imagebase(0x8155E78));

inline UWorld* GetWorld()
{
    return *reinterpret_cast<UWorld**>(Imagebase(0x8158708));
}

static bool (*ReadyToStartMatchOG)(AFortGameModeAthena* GameMode);
bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
{
    UWorld* World = GetWorld();

    if (!GameMode)
    {
        UE_LOG(LogGameMode, Error, "GameMode is null.");
        return false;
    }

    if (GameMode)
    {
        static bool bListening = false;

        if (!bListening)
        {
            SetConsoleTitleA("Jungle 12.41 || Getting NetDriver ready...");



            FName NetDriverName = UKismetStringLibrary::Conv_StringToName(TEXT("GameNetDriver"));
            UNetDriver* Driver = CreateNetDriver(GEngine, GetWorld(), NetDriverName);

            // Act a fool.
            if (!Driver)
            {
                UE_LOG(LogGameMode, Error, "NetDriver creation failed.");
                return false;
            }

            Driver->World = GetWorld();
            Driver->NetDriverName = NetDriverName;

            FURL URL{};
            URL.Port = 7777;
            FString Error;

            if (!InitListen(Driver, GetWorld(), URL, false, Error))
            {
                UE_LOG(LogGameMode, Error, "InitListen failed: {}", Error.ToString());
                return false;
            }

            SetWorld(Driver, World);

            World->NetDriver = Driver;
            for (int i = 0; i < GetWorld()->LevelCollections.Num(); i++)
                World->LevelCollections[i].NetDriver = Driver;

            UFortPlaylistAthena* Playlist = nullptr;

            if (PlaylistInfo.bSolos)
                Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultSolo.Playlist_DefaultSolo");
            else if (PlaylistInfo.bDuos)
                Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultDuo.Playlist_DefaultDuo");
            else if (PlaylistInfo.Arena.bSolos)
                Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_ShowdownAlt_Solo.Playlist_ShowdownAlt_Solo");

            if (Playlist)
            {
                auto GameState = (AFortGameStateAthena*)World->GameState;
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
            }

            GameMode->bWorldIsReady = true;
            bListening = true;

            UE_LOG(LogLevelLoad, Log, "GS Listening on 7777");
            SetConsoleTitleA("Jungle 12.41 || Listening");
        }
    }
    int AliveCount = GameMode->AlivePlayers.Num();


    return AliveCount > 0;
}


APawn* SpawnDefaultPawnFor(AGameModeBase* GameMode, AController* NewPlayer, AActor* StartSpot)
{
	if (NewPlayer && StartSpot)
	{
		auto GetTransform = StartSpot->GetTransform();

		return GameMode->SpawnDefaultPawnAtTransform(NewPlayer, GetTransform);
	}
	return nullptr;
}

namespace GameMode {
    void HookAll() {
        MH_CreateHook((LPVOID)Offsetts::ReadyToStartMatch, ReadyToStartMatch, (void**)&ReadyToStartMatchOG);
        MH_EnableHook((LPVOID)Offsetts::ReadyToStartMatch);
        MH_CreateHook((LPVOID)Offsetts::SpawnDefaultPawnFor, SpawnDefaultPawnFor, nullptr);
        MH_EnableHook((LPVOID)Offsetts::SpawnDefaultPawnFor);
    }
}
