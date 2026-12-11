#include <stdio.h>
#include "memory.h"
#include <string.h>
#include "../process/process.h"

Page page_table[TOTAL_PAGES];
const char* MEMORY_DB = "memory.db";

void init_memory() {
    for (int i = 0; i < TOTAL_PAGES; i++) {
        page_table[i].allocated = 0;
        page_table[i].process_id = -1;
    }
    load_memory();  // Load from disk if exists
}

int allocate_memory(int process_id, int num_pages) {
    int allocated = 0;
    for (int i = 0; i < TOTAL_PAGES && allocated < num_pages; i++) {
        if (!page_table[i].allocated) {
            page_table[i].allocated = 1;
            page_table[i].process_id = process_id;
            allocated++;
        }
    }

    if (allocated == num_pages) {
        save_memory();  // Save after success
        return 1;
    } else {
        // Rollback partial allocation
        for (int i = 0; i < TOTAL_PAGES; i++) {
            if (page_table[i].allocated && page_table[i].process_id == process_id) {
                page_table[i].allocated = 0;
                page_table[i].process_id = -1;
            }
        }
        return 0;
    }
}

void free_memory(int pid) {
    int freed = 0;
    for (int i = 0; i < TOTAL_PAGES; i++) {
        if (page_table[i].allocated && page_table[i].process_id == pid) {
            page_table[i].allocated = 0;
            page_table[i].process_id = -1;
            freed = 1;
        }
    }

    if (freed) {
        
        printf("[Memory] Freed memory for PID %d\n", pid);
        save_memory();
    } else {
        printf("[Memory] Error: No memory found for PID %d\n", pid);
    }
}

void print_memory_status() {
    for (int i = 0; i < TOTAL_PAGES; i++) {
        printf("Page %d: %s (PID: %d)\n", i,
            page_table[i].allocated ? "Allocated" : "Free",
            page_table[i].allocated ? page_table[i].process_id : -1);
    }
}

void save_memory() {
    FILE *fp = fopen(MEMORY_DB, "wb");
    if (!fp) {
        printf("Error: Could not save memory state.\n");
        return;
    }
    fwrite(page_table, sizeof(Page), TOTAL_PAGES, fp);
    fclose(fp);
}

void load_memory() {
    FILE *fp = fopen(MEMORY_DB, "rb");
    if (!fp) {
        return; // File doesn't exist yet
    }
    fread(page_table, sizeof(Page), TOTAL_PAGES, fp);
    fclose(fp);
}


