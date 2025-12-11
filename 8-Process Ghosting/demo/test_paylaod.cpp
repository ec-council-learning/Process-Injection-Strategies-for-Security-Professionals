#include <windows.h>
#include <stdio.h>

int main() {
    printf("Hello From PID: %d\n", GetCurrentProcessId());
    getchar();
    return 0;
}