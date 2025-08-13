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

    Hooking::Hook(ImageBase(0x4640A30), ReadyToStartMatch, nullptr);

    MH_EnableHook(MH_ALL_HOOKS);
    
    UE_LOG(LogHooks, Log, "All hooks installed.");
    
    return 1;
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

