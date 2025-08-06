#pragma once
#include "../../framework.h"
#include "../../Other/hooks.h"
#include "../../Other/logger.h"
#include "Abilities.h"

#define LogInit        LogStartup
#define LogHooks       LogGameplay
#define LogLevelLoad   LogWorld

static void* (*ApplyCharacterCustomization)(void*, void*) = decltype(ApplyCharacterCustomization)(Imagebase(0x2363ff0)); // Fix offset
static void ServerAcknowledgePossession(AFortPlayerControllerAthena* Controller, APawn* Pawn, AController* InController)
{
	Controller->AcknowledgedPawn = Pawn;
    auto PC = Cast<AFortPlayerControllerAthena>(InController);
    if (!PC) {
        UE_LOG(LogInit, Error, "PC Returned false");
        return;
    }
	ApplyCharacterCustomization(PC, Pawn); // Im always right.
}

void (*ServerReadyToStartMatchOG)(AController*);
void ServerReadyToStartMatch(AController* InController)
{
    // So Kicking is possible, and also checking if its even accesible :sob:
    auto PC = Cast<AFortPlayerControllerAthena>(InController);
    if (!PC) {
        UE_LOG(LogInit, Error,("PC Returned false"));
        return;
    }

    // Casting the playerstate then checking if its even there
    auto PlayerState = Cast<AFortPlayerStateAthena>(PC->PlayerState);
    if (!PlayerState) {
        UE_LOG(LogInit, Error, ("PS Returned false"));
        return;
    }

    if (GetGameState()->GamePhase >= EAthenaGamePhase::Aircraft)
    {
        // Made this so if the matchmaker handle fails its still gonna kick a player.
        PC->ClientReturnToMainMenu(L"A match already started, please wait till it finishes and check the server-status channel in our discord!");
        return;
    }

    // Not sure? Do we have to set it raw with manually writing memory? Ill just keep it like this for now.
    PlayerState->OnRep_SquadId();
    PlayerState->OnRep_TeamIndex(0);
    PlayerState->OnRep_PlayerTeam();
    PlayerState->OnRep_PlayerTeamPrivate();

    // Off github, didnt know this one.
    FGameMemberInfo Player{};
    Player.TeamIndex = *(uint8*)(__int64(PlayerState) + 0xE60);
    Player.SquadId = *(uint8*)(__int64(PlayerState) + 0xFDC);
    Player.MemberUniqueId = *(FUniqueNetIdRepl*)(__int64(PlayerState) + 0x248);

    // Adding the player to the array.
    GetGameState()->GameMemberInfoArray.Members.Add(Player);
    GetGameState()->GameMemberInfoArray.MarkItemDirty(Player);

    return ServerReadyToStartMatchOG(PC); // Return the orig with controller
}

namespace Controller {

    void HookAll()
    {
		void** VFT = (void**)GetVFT(AAthena_PlayerController_C::StaticClass()->DefaultObject);
        VirtualHook(VFT, 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        VirtualHook(VFT, Offsetts::ServerAcknowledgePossessionVft, ServerAcknowledgePossession);

        UE_LOG(LogInit, Log, "[Player - Controller] VFT initialized successfully.");
    }

}
