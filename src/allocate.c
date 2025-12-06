#include <stdio.h>
#include <stdlib.h>

/* defaults for the processes */
#define DEFAULT_MEMORY_MAX 1024 // in kb
#define DEFAULT_PROC_SIZE_MAX 256 // in kb
#define DEFAULT_NUM_PROC 10
#define DEFAULT_MAX_PROC_TIME 10000 // in ms

/*
* process struct
* @value pid: pid of process
* @value size: process size
* @value lifetime: the total lifetime of the process (in ms)
*/
typedef struct process {
  int pid;
  int size;
  int lifetime;
} process;

/*
* memory struct
* @value max_size: The maximum size of the contiguous memory
* @value max_proc_size: the maximum size of a given process
* @value max_proc_lifetime: the maximum lifettime of a given process
*/
typedef struct memory {
  int max_size;
  int max_proc_size;
  int max_proc_lifetime;
} memory;

/*
* Memory linked list
* @value next: the next mem_list struct
* @value size: the total size of the memory partition
* @value process: the process associated with the memory block
*/
struct mem_list {
  struct mem_list* next;
  int size;
  process* process;
};

void next_fit();
void worst_fit();
void allocate_partitions(struct mem_list* mem_list, int max_size);

int main(void) {
  
  /* TESTING STRUCTS */
  process* process = malloc(sizeof(process));
  memory* main_memory = malloc(sizeof(memory));

  process -> pid = 5;
  process -> size = 128;
  process -> lifetime = 500;

  main_memory -> max_size = 1024;
  main_memory -> max_proc_size = 256;
  main_memory -> max_proc_lifetime = 10000;

  struct mem_list* head = malloc(sizeof(struct mem_list));
  head -> size = NULL;
  head -> process = NULL;

  free(process);
  free(main_memory);
  free(mem_list);

  /* ENDOF TESTING STRUCTS */
}
