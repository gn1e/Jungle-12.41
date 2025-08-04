#pragma once

#include "../../framework.h"

inline void (*RPC_ServerPickupItemOG)(
    SDK::AFortPlayerPawn* Pawn,
    SDK::AFortPickup* Pickup,
    SDK::FVector InStartDirection,
    float InFlyTime,
    bool bPlayPickupSound
    );

void RPC_ServerPickupItem(
    SDK::AFortPlayerPawn* Pawn,
    SDK::AFortPickup* Pickup,
    bool bPlayPickupSound,
    float InFlyTime,
    SDK::FVector InStartDirection
);

