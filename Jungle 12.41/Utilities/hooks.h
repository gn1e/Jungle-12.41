#pragma once

bool ReturnTrue() { return true; }
void* ReturnNull() { return nullptr; } 

std::uintptr_t ImageBase(std::uintptr_t rva) {
    HMODULE hModule = GetModuleHandleW(nullptr);
    if (!hModule) {
        return 0;
    }

    auto base = reinterpret_cast<std::uintptr_t>(hModule);
    return base + rva;
}

namespace Hooking
{
    inline void Hook(uintptr_t Address, void* Hook, void** OG)
    {
        MH_CreateHook(LPVOID(Address), Hook, OG);
    }

    inline void Null(uintptr_t Address)
    {
        MH_CreateHook(LPVOID(Address), ReturnNull, nullptr);
    }

    inline void ReturnTrue(uintptr_t Address)
    {
        MH_CreateHook(LPVOID(Address), ReturnTrue, nullptr);
    }

    inline void VFT(void** VFT, int Index, LPVOID Hook, void** OG = nullptr)
    {
        if (OG)
            *OG = VFT[Index];

        DWORD Protect;
        VirtualProtect(&VFT[Index], sizeof(void*), PAGE_EXECUTE_READWRITE, &Protect);
        VFT[Index] = Hook;
        VirtualProtect(&VFT[Index], sizeof(void*), Protect, &Protect);
    }
}

