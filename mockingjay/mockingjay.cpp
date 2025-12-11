// self_injector.c
#include <Windows.h>
#include <stdio.h>
#include <Dbghelp.h>
#include <Psapi.h>

#pragma comment(lib, "Dbghelp.lib")

#define DLL_PATH L"ver.dll" // Same folder for simplicity

DWORD_PTR FindRWXOffset(HMODULE hModule) {
    IMAGE_NT_HEADERS* ntHeader = ImageNtHeader(hModule);
    if (!ntHeader) {
        printf("[-] Failed to get NT headers\n");
        return 0;
    }
    IMAGE_SECTION_HEADER* sectionHeader = IMAGE_FIRST_SECTION(ntHeader);
    for (WORD i = 0; i < ntHeader->FileHeader.NumberOfSections; i++) {
        if ((sectionHeader->Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
            (sectionHeader->Characteristics & IMAGE_SCN_MEM_WRITE) &&
            (sectionHeader->Characteristics & IMAGE_SCN_MEM_READ)) {
            printf("[+] Found RWX section: %s offset=0x%x size=0x%x\n",
                sectionHeader->Name, sectionHeader->VirtualAddress, sectionHeader->SizeOfRawData);
            return (DWORD_PTR)hModule + sectionHeader->VirtualAddress;
        }
        sectionHeader++;
    }
    printf("[-] No RWX section found\n");
    return 0;
}

int main() {
    printf("[+] Loading vulnerable DLL: %S\n", DLL_PATH);
    HMODULE hDll = LoadLibraryW(DLL_PATH);
    if (!hDll) {
        printf("[-] Failed to load DLL (Error: %lu)\n", GetLastError());
        return -1;
    }

    DWORD_PTR rwxAddr = FindRWXOffset(hDll);
    if (!rwxAddr) {
        printf("[-] Failed to locate RWX section\n");
        return -1;
    }

    printf("[+] RWX section at: 0x%p\n", (void*)rwxAddr);

    const char* message = "Injected by Mockingjay (Self)";
    strcpy_s((char*)rwxAddr, 512, message);
    printf("[+] Wrote message to RWX section: \"%s\"\n", message);

    printf("[!] Now open PE-Bear or memory viewer at address: 0x%p\n", (void*)rwxAddr);

    printf("[+] Press ENTER to exit...\n");
    getchar();

    return 0;
}
