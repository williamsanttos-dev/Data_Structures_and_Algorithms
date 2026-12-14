#include <stdlib.h>
#include <stdio.h>
#include "DoublyLinkedList.h"

typedef struct node {
    Node *prev;
    Node *next;
    Student student;
} Node;


static Node* create_node(Node* prev, Node* next, Student std) {
    Node* node;
    node = (Node*) malloc(sizeof(struct node));
    
    if (node != NULL) {
        node->prev = prev;
        node->next = next;
        node->student = std;
    }
    return node;
}

List* create_list() {
    List* li;
    li = (List*) malloc(sizeof(struct list));

    if (li != NULL) {
        li->head = NULL;
        li->tail = NULL;
        li->qtd = 0;
    }
    return li;
}

void free_list(List* li) {
    if (li == NULL || li->head == NULL || li->tail == NULL) 
        return free(li);

    Node* node;
    
    while (node != NULL) {
        Node* ref_node = node; 
        free(node);
        node = ref_node->next; 
    }
    return free(li);
}

int empty_list(List* li) {
    if (li == NULL || li->head == NULL && li->tail == NULL || li->qtd == 0) 
        return 1;
    return 0; 
}

int length_list(List* li) {
    if (li == NULL)
        return 0;
    return li->qtd;
}

int insert_init_list(List* li, Student std) {
    if (li == NULL)
        return 0;

    Node* node;

    if (li->head == NULL || li->tail == NULL || li->qtd == 0) {
        node = create_node(NULL, NULL, std);
        if (node != NULL) {
            li->head = node;
            li->tail = node;
            li->qtd++;
            return 1;
        } 
        return 0;
    }

    node = create_node(NULL, li->head, std);
    if (node != NULL) {
        li->head->prev = node;
        li->head = node;
        return 1;
    }
    return 0;    
}

int insert_final_list(List* li, Student std) {
    if (li == NULL) 
        return 0;
    
    Node* node;

    if (li->head == NULL || li->tail == NULL || li->qtd == 0)
        return insert_init_list(li, std);
    
    node = create_node(li->tail, NULL, std);
    if (node != NULL) {
        li->tail->next = node;
        li->tail = node;
        li->qtd++;
        return 1;
    }
    return 0;
}

int insert_ordered_list(List* li, Student std) {
    if (li == NULL) 
        return 0;
    
    Node* ref_node = li->tail;
    Node* no;
    Node* node = create_node(NULL, NULL, std);
    if (node == NULL) 
        return 0;

    while (ref_node != NULL) {
        if (node->student.id < ref_node->student.id) 
            no = ref_node;
        ref_node = ref_node->prev;
    }
    if (no == NULL) 
        return insert_final_list(li, std);

    if (no->prev == NULL) 
        return insert_init_list(li, std);
    
    node->prev = no->prev;
    node->next = no;
    no->prev = node;
    no->prev->next = node;
    li->qtd++;

    return 1;
}

int remove_init_list(List* li) {
    if (li == NULL || li->head == NULL) 
        return 0;

    if (li->qtd == 1) {
        free(li->head);
        li->head = NULL;
        li->tail = NULL;
        li->qtd--;
        return 1;
    }
    li->head->next->prev = NULL;
    Node* no = li->head->next;
    free(li->head);
    li->head = no;
    li->qtd--;
    return 1;
}

int remove_last_list(List* li)  {
    if (li == NULL || li->tail == NULL) 
        return 0;
    
    if (li->qtd == 1) {
        free(li->tail);
        li->head == NULL;
        li->tail == NULL;
        li->qtd--;
        return 1;
    }
    li->tail->prev->next = NULL;
    Node* no = li->tail->next;
    free(li->tail);
    li->tail = no;
    li->qtd--;
    return 1;
}

int remove_position(List* li, int pos) {
    if (li == NULL || pos > li->qtd || pos <= 0 || li->head == NULL) 
        return 0;

    if (pos == 1) 
        return remove_init_list(li);
    if (pos == li->qtd) 
        return remove_last_list(li);

    int count = 1;
    Node* node = li->head;

    while (count != pos) {
        node = node->next;
        count++;
    }
    node->next->prev = node->prev;
    node->prev->next = node->next;
    free(node);
    li->qtd--;
    return 1;
}

int consult_position_list(List* li, int pos, Student *std) {
    if (li == NULL || pos > li->qtd || pos <= 0 || li->head == NULL) 
        return 0;

    if (pos == 1) {
        *std = li->head->student;
        return 1;
    }
    if (pos == li->qtd) {
        *std = li->tail->student;
        return 1;
    }

    Node* ref_node;
    int count;

    if (pos > li->qtd/2) {
        count = li->qtd;
        ref_node = li->tail;
        while(count >= pos) {
            ref_node = ref_node->prev;
            count--;
        }
        *std = ref_node->student;
    } 
    count = 1;
    ref_node = li->head;
    while(count <= pos) {
        ref_node = ref_node->next;
        count++;
    }
    *std = ref_node->student;
    return 1;
}

int consult_id_list(List* li, int id) {
    if (li == NULL || li->head == NULL)
        return 0;

    Node* ref_node = li->head;

    while (ref_node != NULL) {
        if (ref_node->student.id == id)
            return 1;
        ref_node = ref_node->next;
    }
    return 0;
}

void print_list(List* li) {
    if (li == NULL || li->head == NULL) 
        return;

    Node* node = li->head;
    while (node != NULL) {
        printf("\nStudent: %s: \n", node->student.name);
        printf("Student Id : %d: \n", node->student.id);
        printf("Grades: 1º: %.1f | 2º: %.1f | 3º: %.1f\n", node->student.grade1, node->student.grade2, node->student.grade3);
        node = node->next;
    }
}


