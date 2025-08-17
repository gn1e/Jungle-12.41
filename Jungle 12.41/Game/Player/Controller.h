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

namespace Controller
{
    void HookAll()
    {
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x10D, ServerAcknowledgePossesion);
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x26B, ServerLoadingScreenDropped, reinterpret_cast<void**>(&ServerLoadingScreenDroppedOG));
    }
}