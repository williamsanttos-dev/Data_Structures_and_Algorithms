#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H
#include "circular_queue.h"


// cria um process
Process* create_process(int burst_time, int remaining_time);

// libera um process
void free_process(Process* process);

// remove um processo pelo id
int remove_process_id(CircularQueue* cq, int id);

// caso o processo exista, passa o valor do processo para o parâmetro
int consult_process_id(CircularQueue* cq, int id, Process **process);

// imprime um único processo
void print_process(Process *process);

// impressão de todos os processos cadastrados;
void print_queue(CircularQueue* cq);

#endif