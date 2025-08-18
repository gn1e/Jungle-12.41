#pragma once

using namespace SDK;

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(ImageBase(0x1023F60));
static void* (*StaticFindObjectOG)(UClass* Class, UObject* Package, const wchar_t* OrigInName, bool ExactClass) = decltype(StaticFindObjectOG)(ImageBase(0x2E1C4B0));
static void* (*StaticLoadObjectOG)(UClass* Class, UObject* InOuter, const TCHAR* Name, const TCHAR* Filename, uint32_t LoadFlags, UObject* Sandbox, bool bAllowObjectReconciliation, void*) = decltype(StaticLoadObjectOG)(ImageBase(0x2E1D7A0));
static FVector* (*PickSupplyDropLocationOG)(AFortAthenaMapInfo* MapInfo, FVector* outLocation, __int64 Center, float Radius) = decltype(PickSupplyDropLocationOG)(__int64(GetModuleHandleA(0)) + 0x18848f0);
TArray<FVector> PickedllamaLocations;
TArray<APlayerController*> GivenLootPlayers;

// NetDriver Hooks
void (*TickFlushOG)(UNetDriver* Driver);
void TickFlush(UNetDriver* Driver)
{
    if (Driver && Driver->ReplicationDriver && Driver->ClientConnections.Num() > 0) {
        ServerReplicateActors(Driver->ReplicationDriver);
    }
    
    return TickFlushOG(Driver);
}

// Misc Hooks
FORCEINLINE int GetNetMode()
{
    return 1;
}

inline BYTE* __fastcall ChangeGameSessionId()
{
    return nullptr;
}

void* (*DispatchRequestOG)(UObject*, __int64, __int64);
void* DispatchRequest(UMcpProfileGroup* One, __int64 Two, __int64 Three)
{
    return DispatchRequestOG(One, Two, 3);
}

void (*PE_OG)(UObject*, UFunction* Function, void* Params);
void PE(UObject* Object, UFunction* Function, void* Params)
{
    return PE_OG(Object, Function, Params);
}

inline void* GetVFT(UObject* Object) {
    return *(void**)Object;
}

template <typename T>
static inline T* StaticFindObject(std::wstring ObjectName)
{
    if constexpr (std::is_same_v<T, UObject>)
    {
        return (T*)StaticFindObjectOG(nullptr, nullptr, ObjectName.c_str(), false);
    }
    else
    {
        return (T*)StaticFindObjectOG(T::StaticClass(), nullptr, ObjectName.c_str(), false);
    }
}

template<typename T = UObject>
static inline T* StaticLoadObject(const std::string& Name)
{
    auto ConvName = std::wstring(Name.begin(), Name.end());

    T* Object = StaticFindObject<T>(ConvName);

    if (!Object)
    {
        Object = (T*)StaticLoadObjectOG(T::StaticClass(), nullptr, ConvName.c_str(), nullptr, 0, nullptr, false, nullptr);
    }

    return Object;
}

template<typename T>
inline T* Cast(UObject* Object)
{
    if (!Object || !Object->IsA(T::StaticClass()))
        return nullptr;
    return (T*)Object;
}

inline FQuat RotatorToQuat(FRotator Rotation)
{
    FQuat Quat;
    const float DEG_TO_RAD = 3.14159f / 180.0f;
    const float DIVIDE_BY_2 = DEG_TO_RAD / 2.0f;

    float SP = sin(Rotation.Pitch * DIVIDE_BY_2);
    float CP = cos(Rotation.Pitch * DIVIDE_BY_2);
    float SY = sin(Rotation.Yaw * DIVIDE_BY_2);
    float CY = cos(Rotation.Yaw * DIVIDE_BY_2);
    float SR = sin(Rotation.Roll * DIVIDE_BY_2);
    float CR = cos(Rotation.Roll * DIVIDE_BY_2);

    Quat.X = CR * SP * SY - SR * CP * CY;
    Quat.Y = -CR * SP * CY - SR * CP * SY;
    Quat.Z = CR * CP * SY - SR * SP * CY;
    Quat.W = CR * CP * CY + SR * SP * SY;

    return Quat;
}

template <typename _It>
static _It* GetInterface(UObject* Object)
{
    return ((_It * (*)(UObject*, UClass*)) (ImageBase(0x2E0D910)))(Object, _It::StaticClass());
}

template<typename T>
inline T* SpawnActor(FVector Loc, FRotator Rot = FRotator(), AActor* Owner = nullptr, SDK::UClass* Class = T::StaticClass(), ESpawnActorCollisionHandlingMethod Handle = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn)
{
    FTransform Transform{};
    Transform.Scale3D = FVector{ 1,1,1 };
    Transform.Translation = Loc;
    Transform.Rotation = RotatorToQuat(Rot);

    return (T*)UGameplayStatics::FinishSpawningActor(UGameplayStatics::BeginDeferredActorSpawnFromClass(UWorld::GetWorld(), Class, Transform, Handle, Owner), Transform);
}

AFortPickupAthena* SpawnPickup(UFortItemDefinition* ItemDef, int OverrideCount, int LoadedAmmo, FVector Loc, EFortPickupSourceTypeFlag SourceType, EFortPickupSpawnSource Source, AFortPawn* Pawn = nullptr)
{
    auto SpawnedPickup = SpawnActor<AFortPickupAthena>(Loc, FRotator{}, nullptr, AFortPickupAthena::StaticClass());
    SpawnedPickup->bRandomRotation = true;

    auto& PickupEntry = SpawnedPickup->PrimaryPickupItemEntry;
    PickupEntry.ItemDefinition = ItemDef;
    PickupEntry.Count = OverrideCount;
    PickupEntry.LoadedAmmo = LoadedAmmo;
    PickupEntry.ReplicationKey++;
    SpawnedPickup->OnRep_PrimaryPickupItemEntry();
    SpawnedPickup->PawnWhoDroppedPickup = Pawn;

    SpawnedPickup->TossPickup(Loc, Pawn, -1, true, false, SourceType, Source);

    SpawnedPickup->SetReplicateMovement(true);
    SpawnedPickup->MovementComponent = (UProjectileMovementComponent*)UGameplayStatics::GetDefaultObj()->SpawnObject(UProjectileMovementComponent::StaticClass(), SpawnedPickup);

    if (SourceType == EFortPickupSourceTypeFlag::Container)
    {
        SpawnedPickup->bTossedFromContainer = true;
        SpawnedPickup->OnRep_TossedFromContainer();
    }

    return SpawnedPickup;
}

FVector PickSupplyDropLocation(AFortAthenaMapInfo* MapInfo, FVector Center, float Radius)
{
    if (!PickSupplyDropLocationOG)//if this happens then ggs
        return FVector(0, 0, 0);

    const float MinDistance = 10000.0f; //idk whats the best distance

    for (int i = 0; i < 20; i++)
    {
        FVector loc = FVector(0, 0, 0);
        PickSupplyDropLocationOG(MapInfo, &loc, (__int64)&Center, Radius);

        bool bTooClose = false;
        for (const auto& other : PickedllamaLocations)
        {
            float dx = loc.X - other.X;
            float dy = loc.Y - other.Y;
            float dz = loc.Z - other.Z;

            float distSquared = dx * dx + dy * dy + dz * dz;

            if (distSquared < MinDistance * MinDistance)
            {
                bTooClose = true;
                break;
            }
        }

        if (!bTooClose)
        {
            PickedllamaLocations.Add(loc);
            return loc;
        }
    }

    return FVector(0, 0, 0);
}

void LateGameAircraftThread(FVector BattleBusLocation)
{
    auto GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
    auto GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;

    Sleep(70);// we gotta test this vps side to get the right timing

    GameState->bAircraftIsLocked = false;

    GameMode->OnAircraftExitedDropZone(GameState->GetAircraft(0));

    GameState->GamePhase = EAthenaGamePhase::SafeZones;

    GameState->SafeZonesStartTime = 1;

}

template<typename T>
T* GetDefaultObject()
{
    return (T*)T::StaticClass()->DefaultObject;
}

namespace Misc
{
    void HookAll()
    {
        Hooking::Hook(ImageBase(0x45c9d90), GetNetMode, nullptr);
        Hooking::Hook(ImageBase(0x3eb6780), GetNetMode, nullptr);
        Hooking::Hook(ImageBase(0x1e23840), ChangeGameSessionId, nullptr);
        Hooking::ReturnTrue(ImageBase(0x4155600));
        Hooking::Hook(ImageBase(0x42C3ED0), TickFlush, (void**)&TickFlushOG);
        Hooking::Hook(ImageBase(0x108d740), DispatchRequest, (void**)&DispatchRequestOG);
        Hooking::Hook(ImageBase(0x2e13bf0), PE, (void**)&PE_OG);

        Hooking::Null(ImageBase(0x3ca10c0));
        Hooking::Null(ImageBase(0x2d95e00));
        Hooking::Null(ImageBase(0x3262100));
        Hooking::Null(ImageBase(0x2d95dc0));
        Hooking::ReturnTrue(ImageBase(0x2DBCBA0));
    }
}