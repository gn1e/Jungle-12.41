#pragma once
#include "../../framework.h"
#include "../../Other/hooks.h"
#include "../../Other/logger.h"

using FGameplayAbilitySpecCtor = __int64(*)(void*, void*, char, int, void*);
using GiveAbilityFunc = __int64* (*)(void*, void*, FGameplayAbilitySpec);
using TryActivateAbilityFunc = char(*)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle, FPredictionKey, UGameplayAbility**, void*, FGameplayEventData*);

static FGameplayAbilitySpecCtor ConstructAbilitySpec = reinterpret_cast<FGameplayAbilitySpecCtor>(Imagebase(0x868290));
static GiveAbilityFunc GiveAbility = reinterpret_cast<GiveAbilityFunc>(Imagebase(0x843DF0));
static TryActivateAbilityFunc InternalTryActivateAbility = reinterpret_cast<TryActivateAbilityFunc>(Imagebase(0x8455D0));

namespace Abilities {



   // void HookAll() {
        //void** VFT = (void**)GetVFT(UFortAbilitySystemComponentAthena::StaticClass()->DefaultObject);
        //VirtualHook(VFT, Offsetts::InternalServerTryActivateAbilityVft, InternalServerTryActivateAbility);
    //}
}
