// STATIC QUEUE

#include <stdio.h>
#include <stdlib.h>
#define MAX 25

#include "queue.h"

struct queue {
    Person* persons[MAX];
    int size; 
};

Queue* create_queue() {
    Queue* queue = (Queue*) malloc(sizeof(Queue));

    if (queue == NULL)
        return NULL;

    queue->size = 0;

    return queue;
}

void free_queue(Queue* queue) {
    if (queue == NULL) 
        return;

    return free(queue);
}

int is_empty(Queue* queue) {
    if (queue == NULL)
        return 0;

    return (queue->size == 0);
}

int length_queue(Queue* queue) {
    if (queue == NULL)
        return 0;

    return queue->size;
}

int enqueue(Queue* queue, Person* pr) {
    if (queue == NULL)
        return 0;

    queue->persons[queue->size] = pr; 
    queue->size++;

    return 1;
} 

int dequeue(Queue* queue) {
    if (queue == NULL || queue->size == 0) 
        return 0;

    if (queue->size == 1) {
        queue->size--;
        return 1; 
    }
    for (int i = 0; i < queue->size-1; i++) {
        queue->persons[i] = queue->persons[i+1];
    } 
    queue->size--;
    return 1;
}

int peek(Queue* queue, Person **person) {
    if (queue == NULL || queue->size == 0) 
        return 0;

    *person = queue->persons[0];
    return 1;
}

void print_queue(Queue* queue) {
    if (queue == NULL || queue->size == 0)
        return;
    
    printf("%-15s %10s %10s\n", "Nome", "Idade", "ID");
    for (int i = 0; i < queue->size; i++) {
        printf("%-15s %10d %10d\n", queue->persons[i]->name, queue->persons[i]->age, queue->persons[i]->id);
    }
    printf("=============================================\n");
    return;
}



