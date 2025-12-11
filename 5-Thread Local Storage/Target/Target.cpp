#include <iostream>
#include <windows.h>

int main() {
    std::cout << "Target application running!" << std::endl;
    MessageBoxA(NULL, "Target application is running!", "Target", MB_OK | MB_ICONINFORMATION);
    std::cout << "Press Enter to exit..." << std::endl;

    // Fix for C6031 - store return value from getchar()
    int c = getchar();

    return 0;
}