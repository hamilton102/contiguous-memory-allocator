#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

#define LINE_MAX 128
#define TOKEN_DELIM " =\t\r\n\a"

void parse_config(const char* filename, memory* memory) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening config file");
        exit(EXIT_FAILURE);
    }

    char line[LINE_MAX];
    while (fgets(line, sizeof(line), file)) {
        char* key = strtok(line, TOKEN_DELIM);
        char* value = strtok(NULL, TOKEN_DELIM);

        if (!key || !value) continue;

        if (strcmp(key, "MEMORY_MAX") == 0) {
            memory->max_size = atoi(value);
            memory->mem_end = memory->mem_start + memory->max_size - 1;
        } else if (strcmp(key, "PROC_SIZE_MAX") == 0) {
            memory->max_proc_size = atoi(value);
        } else if (strcmp(key, "MAX_PROC_TIME") == 0) {
            memory->max_proc_lifetime = atoi(value);
        } else if (strcmp(key, "MEM_START") == 0) {
            memory->mem_start = atoi(value);
            memory->mem_end = memory->mem_start + memory->max_size - 1;
        } else if (strcmp(key, "MEM_END") == 0) {
            memory->mem_end = atoi(value);
            memory->max_size = memory->mem_end - memory->mem_start;
        } else if (strcmp(key, "PROC_NUM") == 0) {
            memory->num_proc = atoi(value);
        }
    }


    fclose(file);
}