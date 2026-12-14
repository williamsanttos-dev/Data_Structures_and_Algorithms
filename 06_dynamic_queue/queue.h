#ifndef QUEUE_H
#define QUEUE_H

typedef struct queue Queue;

typedef struct person {
    int id;
    char name[50];
    int age; 
    struct person* next;
} Person;

// lifecycle
Queue* create_queue();
void free_queue(Queue* queue);

// search
int is_empty(Queue* queue);
int length_queue(Queue* queue);

// insert a element at the end of the list
int enqueue(Queue* queue, Person* person);

// remove the first element of the list
int dequeue(Queue* queue);

// return the first element of the queue
int peek(Queue* queue, Person **person);

// print the queue
void print_queue(Queue* queue);

#endif