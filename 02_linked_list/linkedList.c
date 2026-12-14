#include <stdlib.h>
#include <stdio.h>
#include "linkedList.h"

typedef struct node Node;

struct node {
    struct node *next;
    struct student student;
};

static Node* create_node(struct node* next, struct student std) {
    Node *node;
    node = (Node*) malloc(sizeof(struct node));

    if (node != NULL) {
        node->next = next;
        node->student = std;
    }
    return node;
}

List* create_list() {
    List *li;
    li = (List*) malloc(sizeof(struct list));

    if (li != NULL) 
        li->qtd = 0;
    
    return li;
}

void free_list(List* li) {
    if (li == NULL) 
        return;
    if (li->head == NULL) {
        free(li);
        return;
    }
    
    Node* actual = li->head;
    Node* next;

    while (actual != NULL) {
        next = actual->next;
        free(actual);
        actual = next;
    }
    free(li);
}

int empty_list(List* li) {
    if (li == NULL)
        return -1;
    return (li->qtd == 0);
}

int length_list(List* li) {
    if (li == NULL)
        return -1;
    return li->qtd; 
}

int insert_init_list(List* li, Student std) {
    if (li == NULL)
        return -1;
    Node* node;

    if (li->qtd == 0) {
        node = create_node(NULL, std);
        if (node == NULL) 
            return -1;
        li->head = node;
        li->tail = node;
        li->qtd++;
        return 1;
    }
    node = create_node(li->head, std);
    if (node == NULL)
        return -1;
    li->head = node;
    li->qtd++;

    return 1;
}

int insert_final_list(List* li, Student std) {
    if (li == NULL) 
        return -1;
    if (li->tail == NULL) 
        return insert_init_list(li, std); 

    Node* node;
    node = create_node(NULL, std);
    if (node == NULL)
        return -1;
    li->tail->next = node;
    li->tail = node;
    li->qtd++;

    return 1;
}

int insert_position(List* li, int pos, Student std) {
    if (li == NULL || pos <= 0 || pos > li->qtd+1) 
        return -1;

    if (pos == 1) return insert_init_list(li, std);
    if (pos == li->qtd+1) return insert_final_list(li, std);

    Node* ref_node;
    Node* prev_node = li->head;
    Node* next_node;
    
    for (int i = 1; i < pos; i++) {
        prev_node = prev_node->next;
    }
    next_node = prev_node->next;

    ref_node = create_node(next_node, std);
    if (ref_node)
    prev_node->next = ref_node;
    li->qtd++;

    return 1;
}

int remove_init_list(List* li) {
    if (li == NULL) 
        return -1;
    if (li->head == NULL)
        return -1;
    
    if (li->qtd == 1) {
        free(li->head);
        li->head = NULL;
        li->tail = NULL;
        li->qtd = 0;
        return 1;
    }

    Node* ref_node;
    ref_node = li->head->next;
    free(li->head);
    li->head = ref_node;
    li->qtd--;
    return 1;
} 

int remove_last_list(List* li) {
    if (li == NULL) 
        return -1;
    if (li->tail == NULL)
        return -1;

    if (li->qtd == 1) return remove_init_list(li);

    Node* ref_node = li->head;
    for (int i = 1; i < li->qtd-1; i++) {
        ref_node = ref_node->next;
    }
    ref_node->next = NULL;
    free(li->tail);
    li->tail = ref_node;
    li->qtd--;
    return 1;
}

int remove_position(List* li, int pos) {
    if (li == NULL)
        return -1;
    if (li->head == NULL || pos <= 0 || pos > li->qtd)
        return -1;

    if (pos == 1) return remove_init_list(li);
    if (pos == li->qtd) return remove_last_list(li);
    
    Node* prev_node = li->head;
    Node* ref_node;
    Node* next_node;

    for (int i = 1; i < pos-1; i++) {
        prev_node = prev_node->next;
    }
    ref_node = prev_node->next;
    next_node = ref_node->next;
    free(ref_node);
    prev_node->next = next_node;
    li->qtd--;
    return 1;
}

int consult_position_list(List* li, int pos, Student *std) {
    if (li == NULL || std == NULL)
        return -1;
    if (li->head == NULL || pos <= 0 || pos > li->qtd)
        return -1;

    if (pos == 1) {
        *std = li->head->student;
        return 1;
    }
    

    Node* ref_node = li->head;

    int i = 1;
    while (i != pos) {
        i++;
        ref_node = ref_node->next;
        
    }
    *std = ref_node->student;
    return 1;
}

int consult_id_list(List* li, int id) {
    if (li == NULL || li->head == NULL)
        return -1;
    if (empty_list(li)) 
        return 0;
    
    Node* ref_node = li->head;
    int i = 0;

    while (i != li->qtd) {
        if (ref_node->student.id == id) 
            return 1;
        ref_node = ref_node->next;
        i++;   
    }
    return 0;
}

void print_list(List* li) {
    if (li == NULL) 
        return;
    if (li->head == NULL)
        return;
    
    Node* actual = li->head;

    while (actual != NULL) {
        printf("\nStudent: %s: \n", actual->student.name);
        printf("Student Id : %d: \n", actual->student.id);
        printf("Grades: 1º: %.1f | 2º: %.1f | 3º: %.1f\n", actual->student.grade1, actual->student.grade2, actual->student.grade3);
        actual = actual->next;
    }
}