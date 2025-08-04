#include "framework.h"
#include "Game/GameMode/GameMode.h"
#include "Game/Player/Controller.h"
#include "Other/logger.h"

#define LogInit        LogStartup
#define LogHooks       LogGameplay
#define LogLevelLoad   LogWorld

DWORD WINAPI MainThread(LPVOID)
{
    debug = false;

    if (AllocConsole()) {
        SetConsoleTitleA("Jungle 12.41 || Initializing...");
        FILE* File = nullptr;
        freopen_s(&File, "CONOUT$", "w", stdout);
        stopfnlogs();
    }

    if (MH_Initialize() != MH_OK) {
        UE_LOG(LogInit, Error, "MinHook initialization failed.");
        return 1;
    }
    UE_LOG(LogInit, Log, "MinHook initialized successfully.");

    GameMode::HookAll();
    Controller::HookAll();
    Misc::HookAll();

    UE_LOG(LogHooks, Log, "All hooks installed.");

    while (!UWorld::GetWorld()) {
        UE_LOG(LogLevelLoad, Error, "UWorld Doesnt Exist!");
        Sleep(100); // wait
    }

    auto kismetDefault = UKismetSystemLibrary::StaticClass()->DefaultObject;
    if (!kismetDefault) {
        UE_LOG(LogLevelLoad, Error, "UKismetSystemLibrary DefaultObject is null!!");
        return 1;
    }


    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Apollo_Terrain", nullptr);
    UE_LOG(LogLevelLoad, Log, "Level is loading...");

    return 1;
}


BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
