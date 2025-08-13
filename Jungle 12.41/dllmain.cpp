#include "includes.h"

DWORD WINAPI MainThread(LPVOID)
{
    if (AllocConsole()) {
        FILE* File = nullptr;
        freopen_s(&File, "CONOUT$", "w", stdout);
        StopFortniteLogs();
    }

    SetConsoleTitleA("Jungle 12.41 || Initializing...");

    if (MH_Initialize() != MH_OK) {
        UE_LOG(LogInit, Error, "MinHook initialization failed.");
        return 1;
    }
    UE_LOG(LogInit, Log, "MinHook initialized successfully.");

    Sleep(5000);

    UWorld::GetWorld()->OwningGameInstance->LocalPlayers.Remove(0);
    UE_LOG(LogLevelLoad, Log, "Level is loading...");
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Apollo_Terrain", nullptr);
    UE_LOG(LogLevelLoad, Log, "Level has loaded!");

    // Hooking
    Hooking::Hook(ImageBase(0x4640A30), ReadyToStartMatch, nullptr);
    
    Hooking::Hook(ImageBase(0x45c9d90), GetNetMode, nullptr);
    Hooking::Hook(ImageBase(0x3eb6780), GetNetMode, nullptr);
    Hooking::Hook(ImageBase(0x1e23840), ChangeGameSessionId, nullptr);
    Hooking::ReturnTrue(ImageBase(0x4155600));
    Hooking::Hook(ImageBase(0x18F6250), SpawnDefaultPawnFor, nullptr);
    Hooking::Hook(ImageBase(0x42C3ED0), TickFlush, (void**)&TickFlushOG);
    Hooking::Hook(ImageBase(0x108d740), DispatchRequest, (void**)&DispatchRequestOG);
    Hooking::Hook(ImageBase(0x2e13bf0), PE, (void**)&PE_OG);

    Hooking::Null(ImageBase(0x3ca10c0));
    Hooking::Null(ImageBase(0x2d95e00));
    Hooking::Null(ImageBase(0x3262100));
    Hooking::Null(ImageBase(0x2d95dc0));
    Hooking::ReturnTrue(ImageBase(0x2DBCBA0));

    MH_EnableHook(MH_ALL_HOOKS);
    
    *(bool*)(ImageBase(0x804b659)) = false; // GIsClient
    *(bool*)(ImageBase(0x804B65A)) = true; // GIsServer

    DWORD OGProt;
    VirtualProtect(AFortPlayerControllerAthena::GetDefaultObj()->VTable[0x10D], 8, PAGE_EXECUTE_READWRITE, &OGProt);
    AFortPlayerControllerAthena::GetDefaultObj()->VTable[0x10D] = ServerAcknowledgePossesion;
    DWORD TempProt;
    VirtualProtect(AFortPlayerControllerAthena::GetDefaultObj()->VTable[0x10D], 8, OGProt, &TempProt);
    
    UE_LOG(LogHooks, Log, "All hooks installed.");
    
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, MainThread, 0, 0, 0);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
	
    return TRUE;
}

