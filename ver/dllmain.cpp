#include "pch.h" // Include precompiled header (remove if not using precompiled headers)

#include <Windows.h>
#include <stdio.h>

// Define custom RWX section
#pragma section(".myrwx", read, write, execute)
__declspec(allocate(".myrwx")) char my_rwx_data[512];

// Export function (optional for debugging)
__declspec(dllexport) void* GetRWXSection() {
    return my_rwx_data;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        printf("[*] vulnerable_dll loaded → RWX section at %p\n", my_rwx_data);
        break;
    }
    return TRUE;
}
