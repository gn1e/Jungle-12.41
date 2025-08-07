#pragma once
#include "../../framework.h"
#include "../../Other/hooks.h"
#include "../../Other/logger.h"

static inline void (*GiveAbilityAndActivateOnce)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle*, FGameplayAbilitySpec) = reinterpret_cast<decltype(GiveAbilityAndActivateOnce)>(Imagebase(0x6B19E0));
static inline __int64 (*CombineStruct)(void*, UGameplayAbility*, char, int, void*) = reinterpret_cast<decltype(CombineStruct)>(Imagebase(0x6D6DD0));
static inline bool (*InternalTryActivateAbility)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle, FPredictionKey, UGameplayAbility**, void*, const FGameplayEventData*) = reinterpret_cast<decltype(InternalTryActivateAbility)>(Imagebase(0x6B33F0));

namespace Abilities {
	FGameplayAbilitySpec* GiveAbility(AFortPlayerControllerAthena* PC, UClass* GameplayAbilityClass, UObject* CertainDef = nullptr)
	{
		if (!PC || !GameplayAbilityClass || !PC->MyFortPawn) {
			return nullptr; 
		}

		auto AbilitySystemComponent = PC->MyFortPawn->AbilitySystemComponent; 

		FGameplayAbilitySpec Spec{};
		CombineStruct(&Spec, (UGameplayAbility*)GameplayAbilityClass->DefaultObject, 1, -1, CertainDef);
		GiveAbilityAndActivateOnce(AbilitySystemComponent, &Spec.Handle, Spec);

		return &Spec;
	}


	FGameplayAbilitySpec* FindAbilitySpecFromHandle(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAbilitySpecHandle Handle) {
		for (int i = 0; i < AbilitySystemComponent->ActivatableAbilities.Items.Num(); i++) {
			auto& Spec = AbilitySystemComponent->ActivatableAbilities.Items[i];
			if (Spec.Handle.Handle == Handle.Handle){
				if (!Spec.PendingRemove) {
					return &Spec;
				}
			}
		}
		return nullptr;
	}

	void GrantAbilities(AFortPlayerControllerAthena* PC)
	{
		if (!PC) return;
		static UFortAbilitySet* AbilitySet = UObject::FindObject<UFortAbilitySet>("GAS_AthenaPlayer.GAS_AthenaPlayer");
		if (AbilitySet) {
			for (int i = 0; i < AbilitySet->GameplayAbilities.Num(); i++)
			{
				UClass* AbilityClass = AbilitySet->GameplayAbilities[i].Get();
				if (AbilityClass) {
					GiveAbility(PC, AbilityClass);
				}
			}
		}
	}

	void InternalServerTryActivateAbility(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAbilitySpecHandle Handle, bool InputPressed, const struct FPredictionKey& InPredictionKey, FGameplayEventData* TriggerEventData)
	{
		FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(AbilitySystemComponent, Handle);
		if (!Spec) {
			return AbilitySystemComponent->ClientActivateAbilityFailed(Handle, InPredictionKey.Current);

		}
		UGameplayAbility* AbilityToActivate = Spec->Ability;

		if (!AbilityToActivate)
		{
			return AbilitySystemComponent->ClientActivateAbilityFailed(Handle, InPredictionKey.Current);
		}

		UGameplayAbility* InstancedAbility = nullptr;
		Spec->InputPressed = true;

		if (!InternalTryActivateAbility(AbilitySystemComponent, Handle, InPredictionKey, &InstancedAbility, nullptr, TriggerEventData)) {
			AbilitySystemComponent->ClientActivateAbilityFailed(Handle, InPredictionKey.Current);
			Spec->InputPressed = false;

			AbilitySystemComponent->ActivatableAbilities.MarkItemDirty(*Spec);
		}
	}


    void HookAll() {
        void** VFT = (void**)GetVFT(UFortAbilitySystemComponentAthena::StaticClass()->DefaultObject);
		void** VFT1 = (void**)GetVFT(UFortAbilitySystemComponent::StaticClass()->DefaultObject);
		void** VFT2 = (void**)GetVFT(UAbilitySystemComponent::StaticClass()->DefaultObject);
        VirtualHook(VFT, 0xFA, InternalServerTryActivateAbility);
		VirtualHook(VFT1, 0xFA, InternalServerTryActivateAbility);
		VirtualHook(VFT2, 0xFA, InternalServerTryActivateAbility);
    }
}
