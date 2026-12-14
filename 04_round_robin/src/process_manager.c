#include <stdlib.h>
#include <stdio.h>
#include "../include/process_manager.h"

void free_process(Process* process) {
    return free(process);
};

Process* create_process(int burst_time, int remaining_time) {
    Process* process;
    process = (Process*) malloc(sizeof(Process));
    if (process != NULL) {
        process->id = (rand() % 9999) + 1;
        process->burst_time = burst_time;
        process->remaining_time = remaining_time;
        process->next = NULL;
    }
    return process;
}

int remove_process_id(CircularQueue* cq, int id) {
    if (cq == NULL || cq->qtd == 0)
        return 0;

    if (cq->qtd == 1 && cq->head->id == id) {
        free(cq->head);
        cq->head = NULL;
        cq->tail = NULL;
        cq->qtd--;
        return 1;
    }
    if (cq->head->id == id) {
        Process* process_removed = cq->head;
        cq->tail->next = cq->head->next;
        cq->head = cq->head->next;
        cq->qtd--;
        free(process_removed);
        return 1;
    }
    
    Process* process = cq->head;

    do {
        if (process->next == cq->tail && cq->tail->id == id) {
            Process* process_removed = process->next;
            process->next = cq->head;
            cq->tail = process;
            cq->qtd--;
            free(process_removed);
            return 1;
        }
        if (process->next->id == id) {
            Process* process_removed = process->next;
            process->next = process->next->next;
            cq->qtd--;
            free(process_removed);
            return 1;
        }
        process = process->next;
    } while(process != cq->head);

    return 0;
}

int consult_process_id(CircularQueue* cq, int id, Process **process) {
    if (cq == NULL || cq->qtd == 0) 
        return 0;
    
    Process* pr = cq->head;
    do {
        if (pr->id == id) {
            *process = pr;
            return 1;
        }
        pr = pr->next;
    } while (pr->next != cq->head);
    
    return 0;
}

void print_process(Process *process) {
        printf("\n=======================\n");
        printf("ID: %d\n", process->id);
        printf("BURST_TIME: %d\n", process->burst_time);
        printf("REMAINING_TIME: %d\n", process->remaining_time);
        printf("=======================\n");
    return;
}

void print_queue(CircularQueue* cq) {
    if (cq == NULL || cq->qtd == 0)
        return;

    Process* process = cq->head;
    int count = 0;

    do {
        count++;
        printf("=======================\n");
        printf("PROCESS %d:\n\n", count);
        printf("ID: %d\n", process->id);
        printf("BURST_TIME: %d\n", process->burst_time);
        printf("REMAINING_TIME: %d\n", process->remaining_time);
        process = process->next;
    } while (process != cq->head);
        
    return;
}