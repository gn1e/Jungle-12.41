#pragma once
#include "../../framework.h"
#include "../../Other/logger.h"
#include "Abilities.h"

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
		void** VFT = (void**)GetVFT(AFortPlayerControllerAthena::StaticClass()->DefaultObject);
		VirtualHook(VFT, 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
		VirtualHook(VFT, 0x10D, ServerAcknowledgePossession);
	}
}