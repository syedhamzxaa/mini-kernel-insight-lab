// scheduler.h

#ifndef SCHEDULER_H
#define SCHEDULER_H

// Define structure for a process
typedef struct {
    int pid;          // Process ID
    int arrival;      // Arrival time
    int burst;        // Burst time
    int remaining;    // For Round Robin
} Process;

// Function declarations
void fcfs(Process p[], int n);
void sjf(Process p[], int n);
void round_robin(Process p[], int n, int tq);

#endif

