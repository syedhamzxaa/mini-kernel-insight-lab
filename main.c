#include <stdio.h>
#include <stdlib.h>

#include "Memory/memory.h"
#include "filesys/filesys.h"
#include "process/process.h"
#include "thread/thread.h"
#include "cpu_scheduling/scheduler.h"
void memory_manager_menu() {
    int choice;
    int process_id, pages;

    init_memory();  // Initializes and loads from disk

    while (1) {
        printf("\n===== Memory Manager =====\n");
        printf("1. Allocate Memory\n");
        printf("2. Free Memory (and Kill Process + Threads)\n");
        printf("3. Print Memory Status\n");
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Process ID: ");
                scanf("%d", &process_id);
                printf("Enter Number of Pages: ");
                scanf("%d", &pages);
                if (allocate_memory(process_id, pages))
                    printf("Memory Allocated.\n");
                else
                    printf("Memory Allocation Failed.\n");
                break;
            case 2:
                printf("Enter Process ID to Free: ");
                scanf("%d", &process_id);
                free_memory(process_id);
                break;
            case 3:
                print_memory_status();
                break;
            case 4:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void file_system_menu() {
    int choice;
    char filename[32];
    int size;

    init_file_system();  // Load existing files

    while (1) {
        printf("\n===== File System =====\n");
        printf("1. Create File\n");
        printf("2. List Files\n");
        printf("3. Delete File\n");
        printf("4. Back to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter file name: ");
                scanf("%s", filename);
                printf("Enter file size (KB): ");
                scanf("%d", &size);
                if (create_file(filename, size))
                    printf("File '%s' created.\n", filename);
                else
                    printf("File creation failed.\n");
                break;
            case 2:
                list_files();
                break;
            case 3:
                printf("Enter file name to delete: ");
                scanf("%s", filename);
                if (delete_file(filename))
                    printf("File '%s' deleted.\n", filename);
                else
                    printf("File not found.\n");
                break;
            case 4:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

void scheduler_menu() {
    Process p[10];
    int n, tq, i, choice;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter PID, Arrival Time, Burst Time for Process %d: ", i + 1);
        scanf("%d%d%d", &p[i].pid, &p[i].arrival, &p[i].burst);
    }

    printf("\n===== Scheduling Algorithms =====\n");
    printf("1. FCFS\n2. SJF\n3. Round Robin\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 3) {
        printf("Enter Time Quantum: ");
        scanf("%d", &tq);
    }

    switch (choice) {
        case 1: fcfs(p, n); break;
        case 2: sjf(p, n); break;
        case 3: round_robin(p, n, tq); break;
        default: printf("Invalid choice.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Mini Kernel Insight Lab =====\n");
        printf("1. Memory Manager\n");
        printf("2. File System\n");
        printf("3. Scheduler\n");
        printf("4. Process Simulation\n");
        printf("5. Independent Thread Simulation\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                memory_manager_menu();
                break;
            case 2:
                file_system_menu();
                break;
            case 3:
                scheduler_menu();
                break;
            case 4:
                create_process();  // Directly call process creation
                break;
	    case 5:
		create_independent_thread();
		
		break;
            case 6:
                printf("Exiting Mini Kernel...\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

