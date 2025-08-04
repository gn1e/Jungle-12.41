#pragma once
#include "../../framework.h"
#include "../../Other/hooks.h"
#include "../../Other/logger.h"
#include "Abilities.h"

#define LogInit        LogStartup
#define LogHooks       LogGameplay
#define LogLevelLoad   LogWorld

static void* (*ApplyCharacterCustomization)(void*, void*) = decltype(ApplyCharacterCustomization)(Imagebase(0x175fe30));
static void ServerAcknowledgePossession(AFortPlayerControllerAthena* Controller, APawn* Pawn)
{
	Controller->AcknowledgedPawn = Pawn;
	ApplyCharacterCustomization(Controller->PlayerState, Pawn);
}

void (*ServerReadyToStartMatchOG)(AController*);
void ServerReadyToStartMatch(AFortPlayerControllerAthena* PlayerController)
{
	if (PlayerController)
	{
		auto PlayerState = (AFortPlayerStateAthena*)PlayerController->PlayerState;
		if (PlayerState) {
			Abilities::GrantAbilitySet(PlayerState);
		}
	}
	return ServerReadyToStartMatchOG(PlayerController);
}


namespace Controller {

    void HookAll()
    {
        UClass* Class = AFortPlayerControllerAthena::StaticClass();
        if (!Class || !Class->DefaultObject)
        {
            UE_LOG(LogInit, Error, "[!] AFortPlayerControllerAthena::StaticClass()->DefaultObject is null!!");
            return;
        }

        void** VFT = (void**)GetVFT(Class->DefaultObject);

        if (!VFT)
        {
            UE_LOG(LogInit, Error, "[!] Failed to get VFT");
            return;
        }

        VirtualHook(VFT, Offsetts::ReadyToStartMatchVft, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        VirtualHook(VFT, Offsetts::ServerAcknowledgePossessionVft, ServerAcknowledgePossession);

        UE_LOG(LogInit, Log, "VFT initialized successfully.");
    }

}
