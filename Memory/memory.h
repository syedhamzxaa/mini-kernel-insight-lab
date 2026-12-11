#ifndef MEMORY_H
#define MEMORY_H

#define TOTAL_MEMORY 10240
#define PAGE_SIZE 1024
#define TOTAL_PAGES (TOTAL_MEMORY / PAGE_SIZE)

typedef struct {
    int allocated;
    int process_id;
} Page;

void init_memory();
int allocate_memory(int process_id, int num_pages);
void free_memory(int process_id);
void print_memory_status();
void save_memory();   // NEW
void load_memory();   // NEW

#endif

