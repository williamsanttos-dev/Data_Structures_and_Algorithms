#ifndef QUEUE_H
#define QUEUE_H

typedef struct process {
    int id;
    int burst_time;
    int remaining_time;
    struct process *next;
} Process;

typedef struct {
    Process *head;
    Process *tail;
    int qtd;
} CircularQueue;

// criação e destruição
CircularQueue* create_queue();
void free_queue(CircularQueue* cq);

// consulta
int is_empty(CircularQueue* cq);

// insere um elemento no final da fila
int enqueue(CircularQueue* cq, Process* pr);

// remove o primeiro elemento da fila
int dequeue(CircularQueue* cq);

// retorna o primeiro elemento da fila
int peek(CircularQueue* cq, Process **pr);


#endif