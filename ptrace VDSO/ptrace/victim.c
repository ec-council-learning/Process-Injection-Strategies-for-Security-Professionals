/*
 * victim.c
 * A simple target process that runs in an infinite loop
 */

#include <stdio.h>      // Line 1: Include standard I/O library
#include <stdlib.h>     // Line 2: Include standard library
#include <unistd.h>     // Line 3: Include UNIX standard library (for sleep)

int main() {            // Line 5: Main function
  printf("Victim target started. PID: %d\n", getpid());  // Line 6: Print PID
  
  // Infinite loop that prints a message every 5 seconds
  while (1) {           // Line 9: Start infinite loop
    printf("Victim target running. PID: %d\n", getpid());  // Line 10: Print status message
    sleep(5);           // Line 11: Sleep for 5 seconds
  }
  
  return 0;             // Line 14: Return statement (never reached)
}
