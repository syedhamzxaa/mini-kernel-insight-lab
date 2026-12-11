#ifndef FILESYS_H
#define FILESYS_H

#define MAX_FILES 100
#define MAX_FILENAME 32

typedef struct {
    char name[MAX_FILENAME];
    int size;       // in KB
    int used;       // 1 = used, 0 = free
} File;

void init_file_system();
int create_file(const char* name, int size);
int delete_file(const char* name);
void list_files();
void save_file_system();      // NEW
void load_file_system();      // NEW

#endif

