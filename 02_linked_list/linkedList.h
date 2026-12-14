#ifndef LISTA_H
#define LISTA_H

typedef struct student Student;
typedef struct list List;

struct student {
    int id;
    char name[50];
    float grade1, grade2, grade3;  
};

struct list
{
    int qtd;
    struct node* head; // inicio
    struct node* tail; // fim
};

// criação e destruição
List* create_list();
void free_list(List* li);

// Consultas
int empty_list(List* li);
int length_list(List* li); 

// Inserção
int insert_init_list(List* li, Student std);
int insert_final_list(List* li, Student std);
int insert_position_list(List* li, int pos, Student std);

// Remoção
int remove_init_list(List* li);
int remove_last_list(List* li);
int remove_position(List* li, int pos);

// Busca
int consult_position_list(List* li, int pos, Student *std);
int consult_id_list(List* li, int id);

// Impressão
void print_list(List* li);

#endif