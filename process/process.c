#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../Memory/memory.h"
#include "process.h"
SimProcess processes[100];
int process_count = 0;


void simulate_process_logic() {
    printf("[Child %d] Running simulated process logic...\n", getpid());
    sleep(1);  // Simulate work
    printf("[Child %d] Work completed. Exiting.\n", getpid());
}

void create_process() {
    printf("[Process] Creating New Process...\n");

    int pages;
    printf("Enter memory pages to allocate: ");
    scanf("%d", &pages);

    pid_t pid = fork();

    if (pid == 0) {
        // Child Process
        int my_pid = getpid();
        int success = allocate_memory(my_pid, pages);
        if (!success) {
            printf("[Child] Memory allocation failed.\n");
            exit(1);
        }

        simulate_process_logic();  // No threads
      //  free_memory(my_pid);       // Free on exit
        exit(0);
    } else if (pid > 0) {
	wait(NULL);
        printf("[Parent] Created Process with PID %d and allocated %d memory pages.\n", pid, pages);
        // No thread creation prompt
    } else {
        perror("fork failed");
    }
}

