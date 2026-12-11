#ifndef PROCESS_H
#define PROCESS_H
#define MAX_THREADS 10
#include<pthread.h>

typedef struct {
    int pid;
    int memory_pages;
    int thread_count;
    pthread_t threads[MAX_THREADS];
} SimProcess;
extern SimProcess processes[100];
extern int process_count;

void create_process(); 
void terminate_process_threads(int pid);

#endif

