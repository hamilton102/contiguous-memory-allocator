#ifndef MEMORY_H
#define MEMORY_H

#include <stdbool.h>

/* defaults for the memory */
#define DEFAULT_MEMORY_MAX 1024 // in kb
#define DEFAULT_PROC_SIZE_MAX 256 // in kb
#define DEFAULT_NUM_PROC 10
#define DEFAULT_MAX_PROC_TIME 10000 // in ms
#define DEFAULT_MEMORY_START 0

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
  struct process* next;
} process;

typedef struct {
  process* front;
  process* end;
} process_queue;

/*
* partition struct
* @value start: start of the partition
* @value end: end of the partition
* @vlaue size: total size of the partition
* @value is_free: if the partition is being used or not
* @value process: the process currently using the memory partition 
*/
typedef struct partition {
  int start;
  int end;
  int size;
  bool is_free;
  struct process* process;
  struct partition* next;
} partition;

/*
* Memory linked list
* @value next: the next mem_list struct
* @value size: the total size of the memory partition
* @value process: the process associated with the memory block
*/
typedef struct memory {
  int max_size;
  int max_proc_size;
  int max_proc_lifetime;
  int num_proc;
  int mem_start;
  int mem_end;
  partition* head;
} memory;

#endif