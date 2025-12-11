#include <sys/prctl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <time.h>

int main(void)
{
    pid_t pid;

    // Allow other processes to trace this one
    if (0 > prctl(PR_SET_PTRACER, PR_SET_PTRACER_ANY)) {
        perror("Failed to disable injection protections");
        return -1;
    }

    pid = getpid();
    printf("Process started with PID: %u\n", pid);
    printf("Continuously calling time() function...\n");

    // Continuously call time() in a loop
    while (1) {
        time_t current_time = time(NULL);
        printf("PID %u: Current time is %lu (timestamp)\n", pid, (unsigned long)current_time);
        sleep(1);  // Sleep for 1 second
    }

    return 0;
}
