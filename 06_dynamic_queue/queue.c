#include <stdlib.h>
#include <stdio.h>

#include "queue.h"

struct queue {
    int size;
    Person* head;
    Person* tail;
};

Queue* create_queue() {
    Queue* queue = (Queue*) malloc(sizeof(Queue));
    
    if (queue == NULL) 
        return NULL;
        
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;

    return queue;
}

void free_queue(Queue* queue) {
    if (queue == NULL) 
        return;

    if (queue->head == NULL) {
        free(queue);
        return;
    }

    Person* person = queue->head;

    do {
        Person* person_removed = person;
        person = person->next;
        free(person_removed);
    } while (person != NULL);

    return;
}

int is_empty(Queue* queue) {
    if (queue == NULL)
        return 0;

    return (queue->size == 0);
}

int length_queue(Queue* queue) {
    if (queue == NULL)
        return -1;

    return queue->size;
}

int enqueue(Queue* queue, Person* person) {
    if (queue == NULL)
        return 0;

    // person by default, have next = NULL;
    if (queue->size == 0) {
        queue->head = person;
        queue->tail = person;
        queue->size++;
        return 1;
    }
    queue->tail->next = person;
    queue->tail = person;
    queue->size++;
    return 1;
}

int dequeue(Queue* queue) {
    if (queue == NULL || queue->size == 0)
        return 0;

    if (queue->size == 1) {
        free(queue->head);
        queue->head = NULL;
        queue->tail = NULL;
        queue->size--;
        return 1;
    }
    Person* person_removed = queue->head;
    queue->head = queue->head->next;
    free(person_removed);
    queue->size--;
    return 1;
}

int peek(Queue* queue, Person **person) {
    if (queue == NULL || queue->size == 0)
        return 0;

    *person = queue->head;
    return 1;
}

void print_queue(Queue* queue) {
    if (queue == NULL || queue->size == 0)
        return;   

    Person* person = queue->head;

    printf("%-15s %10s %10s\n", "Nome", "Idade", "ID");
    do {
        printf("%-15s %10d %10d\n", person->name, person->age, person->id);
        person = person->next;
    } while (person != NULL);
}


