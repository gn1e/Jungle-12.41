#pragma once

// static void* (*ApplyCharacterCustomization)(void*, void*) = decltype(ApplyCharacterCustomization)(ImageBase(0x2363ff0)); this is just bad btw
void ServerAcknowledgePossesion(AFortPlayerController* Controller, APawn* Pawn)
{
    Controller->AcknowledgedPawn = Pawn;
  //  ApplyCharacterCustomization(Controller->PlayerState, Pawn);
}

void (*ServerReadyToStartMatchOG)(AFortPlayerControllerAthena* PC);
void ServerReadyToStartMatch(AFortPlayerControllerAthena* PC)
{
    auto PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;
    AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;
    AFortGameStateAthena* GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;

    GameState->MapInfo->SupplyDropInfoList[0]->SupplyDropClass = StaticLoadObject<UClass>("/Game/Athena/SupplyDrops/AthenaSupplyDrop_Donut.AthenaSupplyDrop_Donut_C");

    GameState->DefaultBattleBus = StaticLoadObject<UAthenaBattleBusItemDefinition>("/Game/Athena/Items/Cosmetics/BattleBuses/BBID_DonutBus.BBID_DonutBus");

    for (size_t i = 0; i < GameMode->BattleBusCosmetics.Num(); i++) // you need to loop for bb or else no workey workey
    {
        GameMode->BattleBusCosmetics[i] = GameState->DefaultBattleBus;
    }

    return ServerReadyToStartMatchOG(PC);
}

inline void (*ServerLoadingScreenDroppedOG)(AFortPlayerControllerAthena* PC);
inline void ServerLoadingScreenDropped(AFortPlayerControllerAthena* PC)
{
	AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;

	UFortKismetLibrary::UpdatePlayerCustomCharacterPartsVisualization(PlayerState);
	PlayerState->OnRep_CharacterData();

    Abilities::GrantAbilities(PC);

    PlayerState->SeasonLevelUIDisplay = PC->XPComponent->CurrentLevel;
    PlayerState->OnRep_SeasonLevelUIDisplay();

	PC->XPComponent->bRegisteredWithQuestManager = true;
	PC->XPComponent->OnRep_bRegisteredWithQuestManager();

	return ServerLoadingScreenDroppedOG(PC);
}

inline void ServerAttemptAircraftJump(UFortControllerComponent_Aircraft* Comp, FRotator Rotation)
{
    auto PC = (AFortPlayerControllerAthena*)Comp->GetOwner();
    UWorld::GetWorld()->AuthorityGameMode->RestartPlayer(PC);

    if (PC->MyFortPawn)
    {
        ((AFortPlayerPawnAthena*)PC->MyFortPawn)->BeginSkydiving(true);
        PC->ClientSetRotation(Rotation, true);
        PC->MyFortPawn->SetHealth(100);
        PC->MyFortPawn->SetShield(0);
    }
}

void ServerReturnToMainMenu(AFortPlayerControllerAthena* PC)
{
    AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;

    PC->ClientReturnToMainMenu(L"");
}

namespace Controller
{
    void HookAll()
    {
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x10D, ServerAcknowledgePossesion);
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x26B, ServerLoadingScreenDropped, reinterpret_cast<void**>(&ServerLoadingScreenDroppedOG));
        Hooking::VFT((void**)GetVFT(UFortControllerComponent_Aircraft::StaticClass()->DefaultObject), 0x89, ServerAttemptAircraftJump);
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x265, ServerReturnToMainMenu);
    }
}