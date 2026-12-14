#include <stdio.h>
#include <stdlib.h>
#define MAX 100

#include "stack.h"

struct stack {
    int size;
    Book* books[MAX];
};

Stack* create_stack() {
    Stack* stack = (Stack*) malloc(sizeof(Stack));

    if (stack == NULL)
        return NULL;

    stack->size = 0;
    return stack;
}

int push(Stack* stack, Book* book) {
    if (stack == NULL)
        return 0;
    if (stack->size == 100) {
        printf("LISTA CHEIA. REMOVA ELEMENTOS!\n");
        return 0;
    }

    stack->books[stack->size] = book;
    stack->size++;
    return 1;
}

int pop(Stack* stack) {
    if (stack == NULL || stack->size == 0) 
        return 0;

    stack->size--;
    return 1;
}

int top(Stack* stack, Book **book) {
    if (stack == NULL || stack->size == 0)
        return 0;

    *book = stack->books[stack->size];
    return 1;
}

int is_empty(Stack* stack) {
    if (stack == NULL)
        return -1;

    return (stack->size == 0);
}

int stack_size(Stack* stack) {
    if (stack == NULL)
        return -1;

    return stack->size;
}

void free_stack(Stack* stack) {
    return free(stack);
}

void print_stack(Stack* stack) {
    if (stack == NULL || stack->size == 0) 
        return;

    printf("%-40s %20s %10s\n", "Nome", "Autor", "ID");
    for (int i = 0; i < stack->size; i++) {
        printf("%-40s %20s %10d\n", stack->books[i]->name, stack->books[i]->author, stack->books[i]->id);
    }
    return;
}