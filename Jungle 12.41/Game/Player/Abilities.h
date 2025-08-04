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

    FGameplayAbilitySpec GrantAbility(AFortPlayerStateAthena* PlayerState, UClass* AbilityClass, UObject* SourceObject = nullptr) {
        if (!PlayerState || !AbilityClass || !PlayerState->AbilitySystemComponent)
            return FGameplayAbilitySpec();

        FGameplayAbilitySpec AbilitySpec{};
        ConstructAbilitySpec(&AbilitySpec, AbilityClass->DefaultObject, 1, -1, SourceObject);
        GiveAbility(PlayerState->AbilitySystemComponent, &AbilitySpec.Handle, AbilitySpec);

        return AbilitySpec;
    }

    void GrantAbilitySet(AFortPlayerStateAthena* PlayerState, UFortAbilitySet* Set = nullptr) {
        static auto DefaultAbilitySet = UObject::FindObject<UFortAbilitySet>("GAS_AthenaPlayer.GAS_AthenaPlayer");

        if (!PlayerState)
            return;

        UFortAbilitySet* AbilitySet = Set ? Set : DefaultAbilitySet;
        if (!AbilitySet)
            return;

        for (int i = 0; i < AbilitySet->GameplayAbilities.Num(); ++i) {
            UClass* AbilityClass = AbilitySet->GameplayAbilities[i].Get();
            if (AbilityClass) {
                GrantAbility(PlayerState, AbilityClass);
            }
        }
    }

    FGameplayAbilitySpec* FindAbilitySpecFromHandle(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAbilitySpecHandle Handle) {
        for (int i = 0; i < AbilitySystemComponent->ActivatableAbilities.Items.Num(); ++i) {
            if (AbilitySystemComponent->ActivatableAbilities.Items[i].Handle.Handle == Handle.Handle) {
                return &AbilitySystemComponent->ActivatableAbilities.Items[i];
            }
        }
        return nullptr;
    }

    void InternalServerTryActivateAbility(UAbilitySystemComponent* ASC, FGameplayAbilitySpecHandle Handle, bool InputPressed, const FPredictionKey& PredictionKey, FGameplayEventData* TriggerEventData) {
        FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(ASC, Handle);
        if (!Spec) {
            ASC->ClientActivateAbilityFailed(Handle, PredictionKey.Current);
            return;
        }

        UGameplayAbility* InstancedAbility = nullptr;
        Spec->InputPressed = true;

        if (!InternalTryActivateAbility(ASC, Handle, PredictionKey, &InstancedAbility, nullptr, TriggerEventData)) {
            ASC->ClientActivateAbilityFailed(Handle, PredictionKey.Current);
            Spec->InputPressed = false;
            ASC->ActivatableAbilities.MarkItemDirty(*Spec);
        }
    }

    void HookAll() {
        void** VFT = (void**)GetVFT(UFortAbilitySystemComponentAthena::StaticClass()->DefaultObject);
        VirtualHook(VFT, Offsetts::InternalServerTryActivateAbilityVft, InternalServerTryActivateAbility);
    }
}
