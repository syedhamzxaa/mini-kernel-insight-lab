#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

void* independent_thread(void* arg) {
    pthread_t tid = pthread_self();
    printf("[Thread] Independent thread %lu created.\n", tid);

    for (int i = 1; i <= 5; i++) {
        printf("[Thread %lu] Tick %d\n", tid, i);
        sleep(1);
    }

    printf("[Thread %lu] Exiting after 5 ticks.\n", tid);
    pthread_exit(NULL);
}

void create_independent_thread() {
    pthread_t tid;
    pthread_create(&tid, NULL, independent_thread, NULL);
    // You can optionally detach the thread if you're not joining
    pthread_join(tid,NULL);
}

