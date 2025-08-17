#pragma once
#include "../Abilities/Abilities.h"

bool ReadyToStartMatch(AFortGameModeAthena* GameMode)
{
    AFortGameStateAthena* GameState = (AFortGameStateAthena*)GameMode->GameState;

    static bool bLoadedPlaylist = false;
    static bool bIsListening = false;

    if (!bLoadedPlaylist)
    {
        static UFortPlaylistAthena* Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultSolo.Playlist_DefaultSolo");

        GameState->CurrentPlaylistInfo.BasePlaylist = Playlist;
        GameState->CurrentPlaylistInfo.OverridePlaylist = Playlist;
        GameState->CurrentPlaylistInfo.PlaylistReplicationKey++;
        GameState->CurrentPlaylistInfo.MarkArrayDirty();
        
        GameState->CurrentPlaylistId = Playlist->PlaylistId;
        GameMode->CurrentPlaylistId = Playlist->PlaylistId;
        GameMode->CurrentPlaylistName = Playlist->PlaylistName;

        float TimeSeconds = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
        float Duration = 120.f;

        GameState->WarmupCountdownEndTime = TimeSeconds + Duration;
        GameMode->WarmupCountdownDuration = Duration;
        GameState->WarmupCountdownStartTime = TimeSeconds;
        GameMode->WarmupEarlyCountdownDuration = Duration;
        bLoadedPlaylist = true;
    }

    if (!GameState->MapInfo) return false;

    if (GameState->Teams.Num() == 0) return false;

    if (!bIsListening)
    {
        UNetDriver* (*CreateNetDriver)(UEngine*, UWorld*, FName) = decltype(CreateNetDriver)(ImageBase(0x4573990));
        bool (*InitListen)(UNetDriver*, UWorld*, FURL&, bool, FString&) = decltype(InitListen)(ImageBase(0xD44C40));
        void (*SetWorld)(UNetDriver*, UWorld*) = decltype(SetWorld)(ImageBase(0x42C2B20));
        
        FName GameNetDriver = UKismetStringLibrary::Conv_StringToName(TEXT("GameNetDriver"));
        UNetDriver* NetDriver = CreateNetDriver(UEngine::GetEngine(), UWorld::GetWorld(), GameNetDriver);
        NetDriver->World = UWorld::GetWorld();
        NetDriver->NetDriverName = GameNetDriver;

        FString Error;
        FURL URL;
        URL.Port = 7777;

        GameState->OnRep_CurrentPlaylistInfo();

        InitListen(NetDriver, UWorld::GetWorld(), URL, false, Error);
        SetWorld(NetDriver, UWorld::GetWorld());

        UWorld::GetWorld()->NetDriver = NetDriver;

        for (int i = 0; i < UWorld::GetWorld()->LevelCollections.Num(); i++)
        {
            UWorld::GetWorld()->LevelCollections[i].NetDriver = NetDriver;
        }

        GameMode->bWorldIsReady = true;

        SetConsoleTitleA("Jungle 12.41 || Listening!");
        GameState->OnRep_CurrentPlaylistId();
        bIsListening = true;
    }

    bool Ret = GameMode->AlivePlayers.Num() > 0;

    if (!Ret)
    {
        float TimeSeconds = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
        float Duration = 180.f;

        GameState->WarmupCountdownEndTime = TimeSeconds + Duration;
        GameMode->WarmupCountdownDuration = Duration;
        GameState->WarmupCountdownStartTime = TimeSeconds;
        GameMode->WarmupEarlyCountdownDuration = Duration;
    }

    return Ret;
}

APawn* SpawnDefaultPawnFor(AGameMode* GameMode, AFortPlayerController* NewPlayer, AActor* SpawnLocation)
{
    if (NewPlayer->Pawn)
        return 0;

    AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)NewPlayer;
    AActor* StartSpot = GameMode->FindPlayerStart(NewPlayer, L""); //this is better than the arg since some gamemodes return the default arg if yk yk
    FTransform Transform = StartSpot->GetTransform();
    return GameMode->SpawnDefaultPawnAtTransform(NewPlayer, Transform);
}

namespace GameMode
{
    void HookAll()
    {
        Hooking::Hook(ImageBase(0x4640A30), ReadyToStartMatch, nullptr);
        Hooking::Hook(ImageBase(0x18F6250), SpawnDefaultPawnFor, nullptr);
    }
}
