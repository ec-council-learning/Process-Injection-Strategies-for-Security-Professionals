#include "pch.h"
#include <windows.h>
#include <stdio.h>

// Function to create a message box when DLL is loaded
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    // Declare variables at the beginning of the function, before any switch statements
    FILE* f = NULL;
    errno_t err;

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        // Create a message box that will display in the target process
        MessageBoxA(NULL, "DLL has been injected successfully!", "DLL Injection Demo", MB_ICONINFORMATION | MB_OK);

        // Create a file to demonstrate successful injection - using fopen_s instead of fopen
        err = fopen_s(&f, "C:\\injection_successful.txt", "w");
        if (err == 0 && f != NULL) {
            fprintf(f, "DLL injection was successful!\n");
            fclose(f);
        }
        break;

    case DLL_THREAD_ATTACH:
        break;
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

// This exported function could be called after injection
extern "C" __declspec(dllexport) void ExecutePayload()
{
    // Additional payload functionality
    MessageBoxA(NULL, "Executing additional payload functionality!", "Advanced Payload", MB_ICONWARNING | MB_OK);
}