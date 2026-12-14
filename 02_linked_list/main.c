#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "linkedList.h"

float gera_nota() {
    return 2.0f + ((float)rand() / RAND_MAX) * 8.0f;
}

void populate(List* li, int qtd) {
    const char *nomes[100] = {
    "Ana", "Bruno", "Carlos", "Daniela", "Eduardo",
    "Fernanda", "Gabriel", "Helena", "Igor", "Juliana",
    "Lucas", "Mariana", "Nicolas", "Olivia", "Pedro",
    "Rafael", "Sofia", "Thiago", "Vanessa", "William",
    "Amanda", "Beatriz", "Caio", "Diego", "Elisa",
    "Felipe", "Giovana", "Henrique", "Isabela", "Joao",
    "Karina", "Leonardo", "Marcela", "Nathan", "Otavio",
    "Paula", "Ricardo", "Samuel", "Tatiana", "Vinicius",
    "Alice", "Bernardo", "Camila", "Davi", "Esther",
    "Fabio", "Gustavo", "Heloisa", "Ian", "Jorge",
    "Larissa", "Matheus", "Nicole", "Pablo", "Renata",
    "Sergio", "Talita", "Valentina", "Wesley", "Yasmin",
    "Adriana", "Breno", "Cecilia", "Douglas", "Emanuel",
    "Flavia", "Heitor", "Iara", "Jonas", "Kelly",
    "Luana", "Miguel", "Noemi", "Priscila", "Roberto",
    "Simone", "Tales", "Vitor", "Aline", "Bianca",
    "Cristiano", "Debora", "Enzo", "Francisco", "Giulia",
    "Hugo", "Ingrid", "Joaquim", "Livia", "Murilo",
    "Raquel", "Sabrina", "Theo", "Ursula", "Yuri",
    "Zelia", "Andre", "Barbara", "Cesar", "Denise"};

    for (int i = 0; i < qtd; i++) {
        Student std;
        std.id = (rand() % 9999) + 1; // 1-9999
        strcpy(std.name, nomes[i]);
        std.grade1 = gera_nota();
        std.grade2 = gera_nota();
        std.grade3 = gera_nota();

        insert_init_list(li, std);
    }

}

void print_student(Student *std) {
    printf("\nID: %d\n", std->id);
    printf("Name: %s\n", std->name);
}

int main() {
    srand(time(NULL));

    List* li;
    li = create_list();

    populate(li, 10);

    print_list(li);

    if (empty_list(li))
        printf("\nLISTA VAZIA\n");
    else 
        printf("LISTA NÃO VAZIA\n");
    
    printf("QUANTIDADE DE ELEMENTOS: %d\n", length_list(li));

    Student ref_std;

    consult_position_list(li, 1, &ref_std);
    print_student(&ref_std);

    free_list(li);

    return 0;
}