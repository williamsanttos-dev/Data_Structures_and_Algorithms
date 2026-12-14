#ifndef STACK_H
#define STACK_H

typedef struct book {
    char name[50];
    char author[50];
    int id;
} Book;

typedef struct stack Stack;

// cria uma pilha
Stack* create_stack();

// insere um elemento no topo da pilha
int push(Stack* stack, Book* book);

// remove o elemento do topo da pilha
int pop(Stack* stack);

// consulta o elemento que está no topo, sem removê-lo
int top(Stack* stack, Book **book);

// verifica se a lista está vazia
int is_empty(Stack* stack);

// retorna a quantidade de elementos
int stack_size(Stack* stack);


// libera toda a memória alocada pela pilha
void free_stack(Stack* stack);

// imprime a pilha
void print_stack(Stack* stack);

#endif