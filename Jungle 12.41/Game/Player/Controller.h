#pragma once
#include "../Abilities/Abilities.h"

static void* (*ApplyCharacterCustomization)(void*, void*) = decltype(ApplyCharacterCustomization)(ImageBase(0x2363ff0));
void ServerAcknowledgePossesion(AFortPlayerController* Controller, APawn* Pawn)
{
    Controller->AcknowledgedPawn = Pawn;
    ApplyCharacterCustomization(Controller->PlayerState, Pawn);
}

void (*ServerReadyToStartMatchOG)(AFortPlayerControllerAthena* PC);
void ServerReadyToStartMatch(AFortPlayerControllerAthena* PC)
{
    auto PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;
    
    Abilities::GrantAbilities(PC);

    PlayerState->SeasonLevelUIDisplay = PC->XPComponent->CurrentLevel;
    PlayerState->OnRep_SeasonLevelUIDisplay();

    return ServerReadyToStartMatchOG(PC);
}

namespace Controller
{
    void HookAll()
    {
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject), 0x10D, ServerAcknowledgePossesion);
    }
}