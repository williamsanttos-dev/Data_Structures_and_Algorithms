#include <stdio.h>
#include <stdlib.h>
#include "../include/circular_queue.h"


CircularQueue* create_queue() {
    CircularQueue* cq;
    cq = (CircularQueue*) malloc(sizeof(CircularQueue));

    if (cq != NULL) {
        cq->head = NULL;
        cq->tail = NULL;
        cq->qtd = 0;
    }
    return cq;
}

void free_queue(CircularQueue* cq) {
    if (cq == NULL) 
        return;

    Process* pr = cq->head;

    while(cq->qtd != 0) {
        Process* process_removed = pr;
        free(process_removed);
        pr = pr->next;
        cq->qtd--; 
    }
    return;
}

int is_empty(CircularQueue* cq) {
    if (cq == NULL) 
        return -1;
    
    return (cq->qtd == 0);
}

int enqueue(CircularQueue* cq, Process* pr) {
    if (cq == NULL)
        return 0;

    if (cq->qtd == 0) {
        pr->next = pr;
        cq->head = pr;
        cq->tail = pr;
        cq->qtd++;
        return 1;
    }

    cq->tail->next = pr;
    cq->tail = pr;
    cq->tail->next = cq->head;
    cq->qtd++;
    return 1;
}

int dequeue(CircularQueue* cq) {
    if (cq == NULL || cq->qtd == 0) 
        return 0;

    if (cq->qtd > 1) {
        cq->head = cq->head->next;
        cq->tail->next = cq->head;
        cq->qtd--;
        return 1;
    }
    cq->head = NULL;
    cq->tail = NULL;
    cq->qtd = 0;
    return 1;
}

int peek(CircularQueue* cq, Process **pr) {
    if (cq == NULL || cq->qtd == 0)
        return 0;
    
    *pr = cq->head; 
    return 1;
}
