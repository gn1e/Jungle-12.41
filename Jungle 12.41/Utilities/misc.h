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

inline void* GetVFT(UObject* Object) {
    return *(void**)Object;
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