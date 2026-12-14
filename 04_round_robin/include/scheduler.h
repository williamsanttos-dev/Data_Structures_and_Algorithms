#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "circular_queue.h"
#include "../src/report/report.h"

typedef struct {
    int quantum;
    CircularQueue* queue;
} Scheduler;

// Lifecycle
Scheduler* create_scheduler(CircularQueue* cq, int quantum);
void free_scheduler(Scheduler* scheduler);

// Configuration
int set_quantum(Scheduler* scheduler, int quantum);

// Execution
void run_scheduler(Scheduler* scheduler, Report* report);

#endif