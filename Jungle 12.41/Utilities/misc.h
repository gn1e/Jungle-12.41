#pragma once

using namespace SDK;

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(ImageBase(0x1023F60));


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
    return DispatchRequestOG(One, Two, Three);
}

void (*PE_OG)(UObject*, UFunction* Function, void* Params);
void PE(UObject* Object, UFunction* Function, void* Params)
{
    return PE_OG(Object, Function, Params);
}