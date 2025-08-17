#pragma once

using namespace SDK;

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(ImageBase(0x1023F60));
static void* (*StaticFindObjectOG)(UClass* Class, UObject* Package, const wchar_t* OrigInName, bool ExactClass) = decltype(StaticFindObjectOG)(ImageBase(0x2E1C4B0));
static void* (*StaticLoadObjectOG)(UClass* Class, UObject* InOuter, const TCHAR* Name, const TCHAR* Filename, uint32_t LoadFlags, UObject* Sandbox, bool bAllowObjectReconciliation, void*) = decltype(StaticLoadObjectOG)(ImageBase(0x2E1D7A0));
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