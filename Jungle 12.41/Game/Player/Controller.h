#pragma once
#include "../../framework.h"
#include "../../Other/hooks.h"
#include "../../Other/logger.h"
#include "Abilities.h"

#define LogInit        LogStartup
#define LogHooks       LogGameplay
#define LogLevelLoad   LogWorld

static void* (*ApplyCharacterCustomization)(void*, void*) = decltype(ApplyCharacterCustomization)(Imagebase(0x2363ff0)); // Fix offset
static void ServerAcknowledgePossession(AFortPlayerControllerAthena* Controller, APawn* Pawn)
{
	Controller->AcknowledgedPawn = Pawn;
	ApplyCharacterCustomization(Controller->PlayerState, Pawn); // Nade says its fine but uhh i dont need we need to return the PS
}

void (*ServerReadyToStartMatchOG)(AController*);
void ServerReadyToStartMatch(AController* InController)
{
    // So Kicking is possible, and also checking if its even accesible :sob:
    auto PC = Cast<AFortPlayerControllerAthena>(InController);
    if (!PC)
        return;

    // Casting the playercontroller then checking if its even there
    auto PlayerController = Cast<AFortPlayerControllerAthena>(InController);
    if (!PlayerController)
        return;

    // Casting the playerstate then checking if its even there
    auto PlayerState = Cast<AFortPlayerStateAthena>(PlayerController->PlayerState);
    if (!PlayerState)
        return;

    if (GetGameState()->GamePhase >= EAthenaGamePhase::Aircraft)
    {
        // Made this so if the matchmaker handle fails its still gonna kick a player.
        PlayerController->ClientReturnToMainMenu(L"A match already started, please wait till it finishes and check the server-status channel in our discord!");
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
