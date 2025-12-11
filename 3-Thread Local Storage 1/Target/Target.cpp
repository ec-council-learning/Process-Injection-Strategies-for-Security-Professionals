#include <windows.h>

// Fix for the WinMain annotation warning
int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nShowCmd)
{
    MessageBoxA(NULL, "Target application is running!", "Target", MB_OK | MB_ICONINFORMATION);
    return 0;
}

// Add standard main entry point for console subsystem (if needed)
int main() {
    return WinMain(GetModuleHandle(NULL), NULL, GetCommandLineA(), SW_SHOWDEFAULT);
}