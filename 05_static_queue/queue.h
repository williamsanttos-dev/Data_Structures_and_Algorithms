// STATIC QUEUE

#ifndef QUEUE_H 
#define QUEUE_H

typedef struct {
    int id;
    char name[50];
    int age; 
} Person;

typedef struct queue Queue;

// criação e destruição
Queue* create_queue();
void free_queue(Queue* queue);

// consulta
int is_empty(Queue* queue);
int length_queue(Queue* queue);

// insere um elemento no final da fila
int enqueue(Queue* queue, Person* person);

// remove o primeiro elemento da fila
int dequeue(Queue* queue);

// retorna o primeiro elemento da fila
int peek(Queue* queue, Person **person);

void print_queue(Queue* queue);

#endif