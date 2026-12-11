#include <stdio.h>
#include <string.h>
#include "filesys.h"

File file_table[MAX_FILES];
const char* FILESYSTEM_DB = "filesystem.db";

void init_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_table[i].used = 0;
    }
    load_file_system();  // Automatically load files if available
}

int create_file(const char* name, int size) {
    if (strstr(name, ".txt") != NULL) {
        // Prevent infinite loop or recursive extension issues
        if (strlen(name) >= MAX_FILENAME) {
            printf("Error: File name too long.\n");
            return 0;
        }
    }

    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].used) {
            strncpy(file_table[i].name, name, MAX_FILENAME);
            file_table[i].name[MAX_FILENAME - 1] = '\0';  // Ensure null-termination
            file_table[i].size = size;
            file_table[i].used = 1;
            save_file_system();  // Save after creation
            return 1; // success
        }
    }
    return 0; // no space
}

int delete_file(const char* name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) {
            file_table[i].used = 0;
            save_file_system();  // Save after deletion
            return 1; // success
        }
    }
    return 0; // not found
}

void list_files() {
    printf("File List:\n");
    int found = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used) {
            printf(" - %s (%d KB)\n", file_table[i].name, file_table[i].size);
            found = 1;
        }
    }
    if (!found) {
        printf(" (No files found)\n");
    }
}

void save_file_system() {
    FILE* fp = fopen(FILESYSTEM_DB, "wb");
    if (!fp) {
        printf("Error saving file system.\n");
        return;
    }
    fwrite(file_table, sizeof(File), MAX_FILES, fp);
    fclose(fp);
}

void load_file_system() {
    FILE* fp = fopen(FILESYSTEM_DB, "rb");
    if (!fp) {
        // No saved data yet
        return;
    }
    fread(file_table, sizeof(File), MAX_FILES, fp);
    fclose(fp);
}

