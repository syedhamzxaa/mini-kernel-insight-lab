// scheduler.c

#include <stdio.h>
#include "scheduler.h"

// FCFS (First Come First Serve)
void fcfs(Process p[], int n) {
    int time = 0;
    printf("\nFCFS:\nPID\tWaiting\tTurnaround\n");

    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival)
            time = p[i].arrival;

        int wait = time - p[i].arrival;
        int tat = wait + p[i].burst;

        printf("%d\t%d\t%d\n", p[i].pid, wait, tat);

        time += p[i].burst;
    }
}

// SJF (Shortest Job First)
void sjf(Process p[], int n) {
    int done[100] = {0};
    int time = 0, count = 0;

    printf("\nSJF:\nPID\tWaiting\tTurnaround\n");

    while (count < n) {
        int min = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time) {
                if (min == -1 || p[i].burst < p[min].burst)
                    min = i;
            }
        }

        if (min == -1) {
            time++;
            continue;
        }

        int wait = time - p[min].arrival;
        int tat = wait + p[min].burst;

        printf("%d\t%d\t%d\n", p[min].pid, wait, tat);

        time += p[min].burst;
        done[min] = 1;
        count++;
    }
}

// Round Robin
void round_robin(Process p[], int n, int tq) {
    int time = 0;
    int remaining = n;
    int done[100] = {0};

    for (int i = 0; i < n; i++)
        p[i].remaining = p[i].burst;

    int wait[100] = {0}, tat[100];

    printf("\nRound Robin (TQ = %d):\n", tq);

    while (remaining > 0) {
        int did_work = 0;

        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                int run = (p[i].remaining < tq) ? p[i].remaining : tq;
                time += run;
                p[i].remaining -= run;
                did_work = 1;

                if (p[i].remaining == 0 && !done[i]) {
                    tat[i] = time - p[i].arrival;
                    wait[i] = tat[i] - p[i].burst;
                    done[i] = 1;
                    remaining--;
                }
            }
        }

        if (!did_work)
            time++;
    }

    printf("PID\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\n", p[i].pid, wait[i], tat[i]);
    }
}


