#include <stdlib.h>
#include <stdio.h>

#include "../include/scheduler.h"
#include "../include/process_manager.h"
#include "./report/report.h"
#include "./report/execution_record.h"

int min(int a, int b) {
    return (a < b) ? a : b;
}

Scheduler* create_scheduler(CircularQueue* queue, int quantum) {
    if (queue == NULL || quantum <= 0) 
        return NULL;
    Scheduler* scheduler;
    scheduler = (Scheduler*) malloc(sizeof(Scheduler));
    if (scheduler != NULL) {
        scheduler->quantum = quantum;
        scheduler->queue = queue;
    }
    return scheduler;
}

void free_scheduler(Scheduler* scheduler) {
    if (scheduler == NULL) 
        return;
    free_queue(scheduler->queue);
    free(scheduler);
    return;
}

int set_quantum(Scheduler* scheduler, int quantum) {
    if (scheduler == NULL || quantum <= 0)
        return 0;
    
    scheduler->quantum = quantum;
    return 1;
}

void run_scheduler(Scheduler* scheduler, Report* report) {
    if (scheduler == NULL || scheduler->queue == NULL)
        return;

    CircularQueue* queue = scheduler->queue;
    Process* process;

    int current_time = 0;

    while (queue->qtd != 0) {
        if (!peek(queue, &process)) 
            return;

        dequeue(queue);

        // alocação dos dados para execution_record
        int duration = min(scheduler->quantum, process->remaining_time);
        int start_time = current_time;
        current_time += duration;
        // criação de record
        ExecutionRecord* record = create_record(process->id, start_time, current_time, duration);
        if (record == NULL)
            return;

        process->remaining_time -= duration;

        if (!add_execution_record(report, record))
            return free_record(record);

        if (process->remaining_time <= 0) {
            add_process_completed(report);
            free_process(process);
        } else {
            enqueue(queue, process); 
        }
    }
    return;
}