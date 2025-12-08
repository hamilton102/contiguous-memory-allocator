#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include "parse.c"
#include "memory.h"

/* helper functions */
void allocate_partition(partition* partition, process* process);
void free_partition(partition* partition);
void print_memory(partition* head);
process* generate_processes(int max_procs, int max_proc_size, int max_proc_lifetime);
void merge_holes(partition* head);

/* algorithms */
partition* best_fit(partition* head, process* process);
partition* worst_fit(partition* head, process* process);
partition* next_fit(partition* head, process* process);

/* simulation function */
void simulate(partition* head, process_queue* q, int max_ticks, int algorithm);

/* queue stuff*/
void enqueue(process_queue* q, process* p);
process* deque(process_queue* q);
int queue_length(process_queue* q);
bool validate_partitions(partition* head);

void enqueue(process_queue* q, process* p) {
    p->next = NULL;
    if (!q->end) {
        q->front = q->end = p;
    } else {
        q->end->next = p;
        q->end = p;
    }
}

process* deque(process_queue* q) {
    if (!q->front) return NULL;
    process* p = q->front;
    q->front = q->front->next;
    if (!q->front) q->end = NULL;
    return p;
}

int queue_length(process_queue* q) {
    int count = 0;
    process* current = q->front;
    while (current) {
        count++;
        current = current->next;
    }
    return count;
}


void allocate_partition(partition* current_partition, process* process) {
    if (!current_partition || !process) return;
    /* partition is the same size as process */
    if (current_partition-> size == process->size) {
        current_partition->is_free = false;
        current_partition->process = process;
        current_partition->end = current_partition->start + current_partition->size - 1;
    } else {
        /* make new current_partition */
        partition* new_part = malloc(sizeof(partition));
        if (!new_part) { perror("malloc"); exit(EXIT_FAILURE);}
        new_part->start = current_partition->start + process->size;
        new_part->end = current_partition->end;
        new_part->size = current_partition->size - process->size;
        new_part->is_free = true;
        new_part->process = NULL;
        new_part->next = current_partition->next;


        /* update current current_partition */
        current_partition->end = current_partition->start + process->size - 1;
        current_partition->size = process->size;
        current_partition->is_free = false;
        current_partition->process = process;
        current_partition->next = new_part;
        printf("Allocated process %d (%d KB) at [%d - %d]\n", process->pid, process->size, current_partition->start, current_partition->end);

    }


}

void free_partition(partition* partition) {
    if (!partition || partition->is_free) return;

    printf("Process %d finished, freeing {%d -> %d}\n", partition->process->pid, partition->start, partition->end);

    partition->is_free = true;
    partition->process = NULL;
}

void print_memory(partition* head) {
    int total_holes = 0; int average_hole_size = 0; int total_hole_size = 0;
    int total_taken = 0; int total_taken_size = 0; int percent_free = 0; int max_size;
    partition* current = head;
    while (current) {
        if (current->is_free) {
            total_holes++;
            average_hole_size += current->size;
            total_hole_size += current->size;
            printf("| Block (%d -> %d) Free (%d KB) |", current->start, current->end, current->size);
        } else {
            total_taken++;
            total_taken_size += current->size;
            printf("| Block (%d -> %d) Partitioned by P%d (%d KB) | Time Remaining: %d ticks", current->start, current->end, current->process->pid, current->size, current->process->lifetime);
        }
        current = current->next;
        printf("\n");
    }
    average_hole_size = (total_hole_size / total_holes);
    percent_free = (int)(total_hole_size * 100.0 / (total_taken_size + total_hole_size));
    printf("Total Holes Number: %d | Average Hole Size: %d KB | Total Hole Size: %d KB | Percentage Free: %d%% |\n", total_holes, average_hole_size, total_hole_size, percent_free);
}

process* generate_processes(int max_procs, int max_proc_size, int max_proc_lifetime) {
    process* proc_array = malloc(sizeof(process) * max_procs);
    if (!proc_array) { perror("malloc"); exit(EXIT_FAILURE);}

    srand((unsigned)time(NULL));

    for (int i = 0; i < max_procs; ++i) {
        proc_array[i].pid = i + 1;
        proc_array[i].size = (rand() % max_proc_size) + 1;
        proc_array[i].lifetime = (rand() % max_proc_lifetime) + 1;
        proc_array[i].next = NULL;
    }

    return proc_array;
}

int main(void) {
    memory main_memory = {
        .max_size = DEFAULT_MEMORY_MAX,
        .max_proc_size = DEFAULT_PROC_SIZE_MAX,
        .num_proc = DEFAULT_NUM_PROC,
        .max_proc_lifetime = DEFAULT_MAX_PROC_TIME,
        .mem_start = DEFAULT_MEMORY_START,
        .mem_end = DEFAULT_MEMORY_START + DEFAULT_MEMORY_MAX - 1
    };

    partition* head = malloc(sizeof(partition));
    process_queue q = {NULL, NULL};
    parse_config("config.txt", &main_memory);
    if (!head) { perror("malloc"); exit(EXIT_FAILURE);}

    process* proc_array = generate_processes(main_memory.num_proc, main_memory.max_proc_size, main_memory.max_proc_lifetime);

    for (int i = 0; i < main_memory.num_proc; ++i) {
        process* p = &proc_array[i];
        printf("Added process %d to array with size: %d KB and lifetime %d\n", p->pid, p->size, p->lifetime);
        enqueue(&q, p);
    }

    head->start = main_memory.mem_start;
    head->end = main_memory.mem_end;
    head->size = main_memory.max_size;
    head->is_free = true;
    head->process = NULL;
    head->next = NULL;

    int algorithm = 0;
    printf("Which algorithm to choose? Best-Fit(0), Worst-Fit(1), Next-Fit(2): ");
    scanf("%d", &algorithm);
    printf("\n");

    simulate(head, &q, main_memory.max_proc_lifetime, algorithm);
    return 0;
}

void simulate(partition* head, process_queue* q, int max_ticks, int algorithm) {
    int tick = 0;

    while (tick < max_ticks) {
    bool changed = false;

        // any partitions that have processes decrease lifetime 
        for (partition* current = head; current; current = current->next) {
            if (!current->is_free && current->process) {
                current->process->lifetime--;
                if (current->process->lifetime <= 0) {
                    /* hacky way to get around goofy output */
                    changed = true;
                    printf("------------------Tick %d----------------\n", tick);
                    free_partition(current);
                    merge_holes(head);
                }
            }
        }


        // go through remaning processes and attempt to allocate them
        int count = queue_length(q);
        for (int i = 0; i < count; ++i) {
            process* p = deque(q);
            if (!p) continue;

            partition* attempt_partition = NULL;

            if (algorithm == 0) { attempt_partition = best_fit(head, p); }
            else if (algorithm == 1) { attempt_partition = worst_fit(head, p); }
            else if (algorithm == 2) { attempt_partition = next_fit(head, p); }
            else if (algorithm < 0 || algorithm > 2) { exit(EXIT_FAILURE); }

            if (attempt_partition) {
                allocate_partition(attempt_partition, p);
                changed = true;
            } else {
                enqueue(q, p);
            }
        }

        if (changed) {
            print_memory(head);
            printf("\n");
            getchar();
        }
        ++tick;
    }
}

partition* best_fit(partition* head, process* process) {
    partition* best = NULL;
    for (partition* current = head; current; current = current->next) {
        if (current->is_free && current->size >= process->size) {
            if (!best || current->size < best->size) {
                best = current;
            }
        }
    }
    return best;
}

partition* worst_fit(partition* head, process* process) {
    // just the opposite of best-fit
    partition* worst = NULL;
    for (partition* current = head; current; current = current->next) {
        if (current->is_free && current->size >= process->size) {
            if (!worst || current->size > worst->size)
                worst = current;
        }
    }

    if (worst) allocate_partition(worst, process);
    return worst;
}

partition* next_fit(partition* head, process* process) {
    static partition* most_recent = NULL;
    if (!head) return NULL;

    // start search from last allocated
    partition* start = most_recent ? most_recent->next : head;
    // otherwise wrap around
    partition* current = start;

    do {
        if (current->is_free && current->size >= process->size) {
            most_recent = NULL;
            allocate_partition(current, process);
            most_recent = current;
            return current;
        }
        current = current->next ? current->next : head;
    } while (current != start);

    /* debug for next_fit */
    // printf("LAST ALLOCATED: (%d -> %d)\n", most_recent->start, most_recent->end);

    // found nothing
    return NULL;
}

void merge_holes(partition* head) {
    partition* current = head;
    while (current && current->next) {
        // if there is an ajacent node, it is free and current is free merge
        partition* next = current->next;
        if (current->is_free && next->is_free) {
            current->end = next->end;
            current->size = current->size + next->size;
            current->next = next->next;
            free(next);
            printf("Merged hole in block (%d -> %d)\n", current->start, current->end);
        } else {
        current = current->next;
        }
    }
}