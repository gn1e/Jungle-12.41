#include "framework.h"
#include "Game/GameMode/GameMode.h"
#include "Game/Player/Controller.h"
#include "Other/logger.h"

#define LogInit        LogStartup
#define LogHooks       LogGameplay
#define LogLevelLoad   LogWorld

DWORD WINAPI MainThread(LPVOID)
{
    debug = true;

    if (AllocConsole()) {
        FILE* File = nullptr;
        freopen_s(&File, "CONOUT$", "w", stdout);
        stopfnlogs();
    }


    SetConsoleTitleA("Jungle 12.41 || Initializing...");
    if (MH_Initialize() != MH_OK) {
        UE_LOG(LogInit, Error, "MinHook initialization failed.");
        return 1;
    }
    UE_LOG(LogInit, Log, "MinHook initialized successfully.");

    Sleep(5000);

    *(bool*)imagebase(0x804b659) = false; // GIsClient

    Controller::HookAll();
    Misc::HookAll();
    GameMode::HookAll();

    UE_LOG(LogHooks, Log, "All hooks installed.");
    UE_LOG(LogLevelLoad, Log, "Level is loading...");
    GetWorld()->OwningGameInstance->LocalPlayers.Remove(0);
    ((UGameplayStatics*)UGameplayStatics::StaticClass()->DefaultObject)->OpenLevel(GetWorld(), ((UKismetStringLibrary*)UKismetStringLibrary::StaticClass()->DefaultObject)->Conv_StringToName(TEXT("Apollo_Terrain")), false, FString());

    while (!GetWorld() || !GetWorld()->PersistentLevel) {
        Sleep(100);
    } // Wait till level loads so rtsm wont crash@

    UE_LOG(LogLevelLoad, Log, "Level has loaded!");
    SettingsInfo.bReady = true;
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
