#pragma once
#include "../Inventory/Inventory.h"
#include "../ABuildingSMActor/Looting.h"
#include "../../Globals.h"
#include "../../Utilities/misc.h"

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

	static bool areyoureal = false;
	if (!areyoureal)
	{
		areyoureal = true;
		Looting::SpawnFloorLoot();
		Looting::SpawnLlamas();
	}

    return ServerReadyToStartMatchOG(PC);
}

inline void (*ServerLoadingScreenDroppedOG)(AFortPlayerControllerAthena* PC);
inline void ServerLoadingScreenDropped(AFortPlayerControllerAthena* PC)
{
	AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;
	AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;
	AFortPlayerPawn* Pawn = (AFortPlayerPawn*)PC->Pawn;

	UFortKismetLibrary::UpdatePlayerCustomCharacterPartsVisualization(PlayerState);
	PlayerState->OnRep_CharacterData();

	for (int i = 0; i < GameMode->StartingItems.Num(); i++)
	{
		auto& Item = GameMode->StartingItems[i].Item;
		Inventory::GiveItem(PC, Item, GameMode->StartingItems[i].Count, 0);
	}

	UAthenaPickaxeItemDefinition* PickaxeItemDef;
	FFortAthenaLoadout& CosmecticLoadoutPC = PC->CosmeticLoadoutPC;

	PickaxeItemDef = CosmecticLoadoutPC.Pickaxe != nullptr ? CosmecticLoadoutPC.Pickaxe : UObject::FindObject<UAthenaPickaxeItemDefinition>("DefaultPickaxe");// just incase the backend yk
	Inventory::GiveItem(PC, PC->CosmeticLoadoutPC.Pickaxe->WeaponDefinition, 1, 0);

	Pawn->CosmeticLoadout = PC->CosmeticLoadoutPC;
	Pawn->OnRep_CosmeticLoadout();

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
    PC->ClientReturnToMainMenu(L"");
}

inline void (*ServerHandlePickupOG)(AFortPlayerPawn* Pawn, AFortPickup* Pickup, float InFlyTime, FVector InStartDirection, bool bPlayPickupSound);
inline void ServerHandlePickup(AFortPlayerPawnAthena* Pawn, AFortPickup* Pickup, float InFlyTime, const FVector& InStartDirection, bool bPlayPickupSound)
{

	if (!Pickup || !Pawn || !Pawn->Controller || Pickup->bPickedUp)
		return;

	AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)Pawn->Controller;
	FFortItemEntry& PickupEntry = Pickup->PrimaryPickupItemEntry;
	UFortItemDefinition* PickupItemDef = Pickup->PrimaryPickupItemEntry.ItemDefinition;
	float MaxStackSize = Inventory::GetMaxStack(PickupItemDef);
	int Items = 0;
	FFortItemEntry* FoundEntry = nullptr;
	bool Found = false;

	for (size_t i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
	{
		FFortItemEntry& Entry = PC->WorldInventory->Inventory.ReplicatedEntries[i];

		if (Inventory::IsPrimaryQuickbar(PickupItemDef) && Inventory::IsPrimaryQuickbar(Entry.ItemDefinition))
		{
			if (Entry.ItemDefinition->GetName() == "AGID_Lotus_Mustache") {
				Items += 2;
			}
			else {
				Items++;
			}
			if (Items > 5)
			{
				for (size_t i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
				{
					if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemGuid == Entry.ItemGuid)
					{
						PC->WorldInventory->Inventory.ReplicatedEntries.RemoveSingle(i);
						break;
					}
				}

				for (size_t i = 0; i < PC->WorldInventory->Inventory.ItemInstances.Num(); i++)
				{
					if (PC->WorldInventory->Inventory.ItemInstances[i]->ItemEntry.ItemGuid == Entry.ItemGuid)
					{
						PC->WorldInventory->Inventory.ItemInstances.RemoveSingle(i);
						break;
					}
				}
			}
		}

		if (Entry.ItemDefinition == PickupItemDef && (Entry.Count < MaxStackSize))
		{
			FoundEntry = &PC->WorldInventory->Inventory.ReplicatedEntries[i];
		}
	}

	if (Items == 5 && Inventory::IsPrimaryQuickbar(Pawn->CurrentWeapon->WeaponData))
	{
		FFortItemEntry* SwapEntry = nullptr;
		for (size_t i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
		{
			if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition == Pawn->CurrentWeapon->WeaponData)
			{
				SwapEntry = &PC->WorldInventory->Inventory.ReplicatedEntries[i];
				break;
			}
		}

		if (!SwapEntry || !SwapEntry->ItemDefinition)
			return;

		float SwapMaxStackSize = Inventory::GetMaxStack(SwapEntry->ItemDefinition);

		if (!FoundEntry && !Pawn->CurrentWeapon->WeaponData->IsStackable() || SwapEntry->ItemDefinition != PickupItemDef || SwapEntry->Count >= SwapMaxStackSize)
		{
			FFortItemEntry* ItemEntry = nullptr;
			for (auto& Entry : PC->WorldInventory->Inventory.ReplicatedEntries)
			{
				if (Entry.ItemGuid == PC->MyFortPawn->CurrentWeapon->ItemEntryGuid)
				{
					ItemEntry = &Entry;
					break;
				}
			}

			PC->ServerAttemptInventoryDrop(ItemEntry->ItemGuid, ItemEntry->Count, false);
		}
	}

	if (PickupEntry.ItemDefinition->IsStackable())
	{
		for (size_t i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
		{
			auto& Entry = PC->WorldInventory->Inventory.ReplicatedEntries[i];

			if (Entry.ItemDefinition == PickupItemDef)
			{
				Found = true;
				if ((MaxStackSize - Entry.Count) > 0)
				{
					Entry.Count += PickupEntry.Count;

					if (Entry.Count > MaxStackSize)
					{
						SpawnPickup(PickupItemDef, Entry.Count - MaxStackSize, Entry.LoadedAmmo, Pawn->K2_GetActorLocation(), EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, (AFortPawn*)PC->Pawn);
						Entry.Count = MaxStackSize;
					}

					PC->WorldInventory->Inventory.MarkItemDirty(Entry);
				}
				else
				{
					if (Inventory::IsPrimaryQuickbar(PickupItemDef))
					{
						Inventory::GiveItem(PC, PickupEntry.ItemDefinition, PickupEntry.Count, PickupEntry.LoadedAmmo);
					}
				}
				break;
			}
		}
		if (!Found)
		{
			Inventory::GiveItem(PC, PickupEntry.ItemDefinition, PickupEntry.Count, PickupEntry.LoadedAmmo);
		}
	}
	else
	{
		Inventory::GiveItem(PC, PickupEntry.ItemDefinition, PickupEntry.Count, PickupEntry.LoadedAmmo);
		PC->WorldInventory->HandleInventoryLocalUpdate();
		PC->WorldInventory->Inventory.MarkArrayDirty();

	}

	Pickup->PickupLocationData.bPlayPickupSound = true;
	Pickup->PickupLocationData.FlyTime = 0.3f;
	Pickup->PickupLocationData.ItemOwner = Pawn;
	Pickup->PickupLocationData.PickupGuid = Pickup->PrimaryPickupItemEntry.ItemGuid;
	Pickup->PickupLocationData.PickupTarget = Pawn;
	Pickup->OnRep_PickupLocationData();

	Pickup->bPickedUp = true;
	Pickup->OnRep_bPickedUp();
}

inline void ServerAttemptInventoryDrop(AFortPlayerControllerAthena* PC, FGuid ItemGuid, int Count, bool bTrash)
{

	if (!PC || !PC->WorldInventory || !PC->Pawn)
		return;

	FFortItemEntry* Entry = nullptr;

	for (auto& InvEntry : PC->WorldInventory->Inventory.ReplicatedEntries)
	{
		if (InvEntry.ItemGuid == ItemGuid)
		{
			Entry = &InvEntry;
			break;
		}
	}

	if (!Entry)
		return;

	AFortPlayerPawn* Pawn = (AFortPlayerPawn*)PC->Pawn;
	SpawnPickup(Entry->ItemDefinition, Count, Entry->LoadedAmmo, PC->Pawn->K2_GetActorLocation(), EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);

	Inventory::RemoveItem(PC, Entry->ItemDefinition, Count);
}


static inline void(*ServerSetInAircraftOG)(AFortPlayerStateAthena* PlayerState, bool bNewInAircraft);
void ServerSetInAircraft(AFortPlayerStateAthena* PlayerState, bool bNewInAircraft)
{

	AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)PlayerState->Owner;

	if (PC && PC->WorldInventory)
	{
		for (int i = PC->WorldInventory->Inventory.ReplicatedEntries.Num() - 1; i >= 0; i--)
		{
			if (((UFortWorldItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition)->bCanBeDropped && !GivenLootPlayers.Contains(PC) && LateGame)
			{
				int Count = PC->WorldInventory->Inventory.ReplicatedEntries[i].Count;
				for (auto& Entry : PC->WorldInventory->Inventory.ReplicatedEntries)
				{
					if (Entry.ItemGuid == PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemGuid)
					{
						for (auto& Entry : PC->WorldInventory->Inventory.ReplicatedEntries)
						{
							if (Entry.ItemGuid == Entry.ItemGuid)
							{
								Inventory::RemoveItem(PC, Entry.ItemDefinition, Count);
								break;
							}
						}

						break;
					}
				}
			}
			else if (((UFortWorldItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition)->bCanBeDropped && !LateGame)
			{
				int Count = PC->WorldInventory->Inventory.ReplicatedEntries[i].Count;
				for (auto& Entry : PC->WorldInventory->Inventory.ReplicatedEntries)
				{
					if (Entry.ItemGuid == PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemGuid)
					{
						for (auto& Entry : PC->WorldInventory->Inventory.ReplicatedEntries)
						{
							if (Entry.ItemGuid == Entry.ItemGuid)
							{
								Inventory::RemoveItem(PC, Entry.ItemDefinition, Count);
								break;
							}
						}
						break;
					}
				}
			}
		}
	}

	if (LateGame)
	{
		auto GameState = (AFortGameStateAthena*)UEngine::GetEngine()->GameViewport->World->GameState;
		auto GameMode = (AFortGameModeAthena*)UEngine::GetEngine()->GameViewport->World->AuthorityGameMode;
		auto Aircraft = GameState->GetAircraft(0);
		FVector Location = GameMode->SafeZoneLocations[4];


		if (Aircraft)
		{
			Location.Z = 19000;
			FAircraftFlightInfo& Flight = Aircraft->FlightInfo;
			Flight.FlightSpeed = 0.01f;
			Flight.FlightStartLocation = (FVector_NetQuantize100)Location;
			Flight.TimeTillFlightEnd = 10.f;
			Flight.TimeTillDropEnd = 10.f;
			Flight.TimeTillDropStart = 1.f;
			const float CurrentTime = GetDefaultObject<UGameplayStatics>()->GetTimeSeconds(UWorld::GetWorld());
			Aircraft->DropStartTime = CurrentTime + 5.f;
			Aircraft->DropEndTime = CurrentTime + 7.f;
			GameState->bAircraftIsLocked = true;
		}

		if (!GivenLootPlayers.Contains(PC))
		{
			Looting::GiveLoadout(PC);
			GivenLootPlayers.Add(PC);
		}

		std::thread(LateGameAircraftThread, Location).detach();

	}

	return ServerSetInAircraftOG(PlayerState, bNewInAircraft);
}

inline void ServerExecuteInventoryItem(AFortPlayerControllerAthena* PC, FGuid Guid)
{
	if (!PC->MyFortPawn || !PC->Pawn)
		return;

	for (int32 i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
	{
		if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemGuid == Guid)
		{
			UFortWeaponItemDefinition* DefToEquip = (UFortWeaponItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition;
			if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition->IsA(UFortGadgetItemDefinition::StaticClass()))
			{
				DefToEquip = ((UFortGadgetItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition)->GetWeaponItemDefinition();
			}
			else if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition->IsA(UFortDecoItemDefinition::StaticClass())) {
				auto DecoItemDefinition = (UFortDecoItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition;
				PC->MyFortPawn->PickUpActor(nullptr, DecoItemDefinition);
				PC->MyFortPawn->CurrentWeapon->ItemEntryGuid = Guid;
				static auto FortDecoTool_ContextTrapStaticClass = StaticLoadObject<UClass>("/Script/FortniteGame.FortDecoTool_ContextTrap");
				if (PC->MyFortPawn->CurrentWeapon->IsA(FortDecoTool_ContextTrapStaticClass))
				{
					reinterpret_cast<AFortDecoTool_ContextTrap*>(PC->MyFortPawn->CurrentWeapon)->ContextTrapItemDefinition = (UFortContextTrapItemDefinition*)PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition;
				}
				return;
			}
			PC->MyFortPawn->EquipWeaponDefinition(DefToEquip, Guid);
			break;
		}
	}
}

namespace Controller
{
    void HookAll()
    {
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::GetDefaultObj()), 0x269, ServerReadyToStartMatch, reinterpret_cast<void**>(&ServerReadyToStartMatchOG));
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::GetDefaultObj()), 0x10D, ServerAcknowledgePossesion);
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::GetDefaultObj()), 0x26B, ServerLoadingScreenDropped, reinterpret_cast<void**>(&ServerLoadingScreenDroppedOG));
        Hooking::VFT((void**)GetVFT(UFortControllerComponent_Aircraft::GetDefaultObj()), 0x89, ServerAttemptAircraftJump);
        Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::GetDefaultObj()), 0x265, ServerReturnToMainMenu);
		Hooking::VFT((void**)GetVFT(APlayerPawn_Athena_C::GetDefaultObj()), 0x1EA, ServerHandlePickup);
		Hooking::VFT((void**)GetVFT(AAthena_PlayerController_C::GetDefaultObj()), 0x21D, ServerAttemptInventoryDrop);
		Hooking::VFT((void**)GetVFT(AFortPlayerStateAthena::GetDefaultObj()), 0xFF, ServerSetInAircraft, reinterpret_cast<void**>(&ServerSetInAircraftOG));
		Hooking::VFT((void**)GetVFT(AFortPlayerControllerAthena::GetDefaultObj()), 0x20D, ServerExecuteInventoryItem);
    }
}