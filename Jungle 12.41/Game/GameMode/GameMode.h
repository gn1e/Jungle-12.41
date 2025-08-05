#pragma once
#include "..\..\framework.h"
#include "..\..\Other\logger.h"
#include "..\..\Other\globals.h"
#include "..\..\Other\hooks.h"
#define LogGameMode "LogGameMode"

UFortEngine* GetEngine()
{
    static UFortEngine* Engine = UObject::FindObject<UFortEngine>("FortEngine_");
    return Engine;
}

UWorld* GetWorld()
{
    UFortEngine* Engine = GetEngine();
    return Engine->GameViewport->World; // kys pls
}

static bool (*ReadyToStartMatchOG)(AFortGameModeAthena* GameMode);
bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
{
    if (SettingsInfo.bReady) {
        static bool Listening = false;
        SetConsoleTitleA("Jungle 12.41 || Getting NetDriver ready...");

        if (!GameMode) {
            UE_LOG(LogGameMode, Error, "GameMode is null.");
            return false;
        }



        if (!Listening)
        {

            // Class
            FName NetDriverName = UKismetStringLibrary::Conv_StringToName(TEXT("GameNetDriver"));
            UNetDriver* (*CreateNetDriver)(UEngine*, UWorld*, FName) = decltype(CreateNetDriver)(Imagebase(0x4573990));
            UNetDriver* Driver = CreateNetDriver(GetEngine(), GetWorld(), NetDriverName);
            Driver->NetDriverName = NetDriverName;

            if (!Driver) {
                UE_LOG(LogGameMode, Error, "Driver is null!");
                return false;
            } // so it wont crash

            UE_LOG(LogGameMode, Log, "Before");
            FURL URL = {};
            UE_LOG(LogGameMode, Log, "After 1");
            URL.Port = 7777;
            UE_LOG(LogGameMode, Log, "After 2");

            FString Error;
            bool (*InitListen)(UNetDriver*, UWorld*, FURL&, bool, FString&) = decltype(InitListen)(Imagebase(0xD44C40));
            InitListen(Driver, GetWorld(), URL, false, Error);

            void (*SetWorld)(UNetDriver*, UWorld*) = decltype(SetWorld)(Imagebase(0x42C2B20));
            SetWorld(Driver, GetWorld());

            GetWorld()->NetDriver = Driver;
            for (int i = 0; i < GetWorld()->LevelCollections.Num(); i++)
            {
                GetWorld()->LevelCollections[i].NetDriver = Driver;
            }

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

            if (Playlist)
            {
                auto GameState = (AFortGameStateAthena*)GetWorld()->GameState; // Define gamstate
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
            SetConsoleTitleA("Jungle 12.41 || Listening");

            Listening = true;
        }
    };

    UE_LOG(LogGameMode, Log, "ReadyToStartMatch is Ready!");

    return ReadyToStartMatchOG(GameMode);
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
