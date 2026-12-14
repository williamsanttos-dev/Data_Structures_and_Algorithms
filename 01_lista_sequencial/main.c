#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "ListaSequencial.h"

void print_student(struct aluno al) {
    printf("\nMatrícula: %d\n", al.matricula);
    printf("Nome: %s\n", al.nome);
}

float gera_nota() {
    return 2.0f + ((float)rand() / RAND_MAX) * 8.0f;
}

void populate(Lista* li, int qtd) {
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
        struct aluno student;
        student.matricula = (rand() % 9999) + 1; // 1-9999
        strcpy(student.nome, nomes[i]);
        student.n1 = gera_nota();
        student.n2 = gera_nota();
        student.n3 = gera_nota();

        lista_insere_ordernada(li, student);
    }

}

int main() {
    srand(time(NULL));
    Lista *li;
    li = lista_cria();

    populate(li, 10);

    // lista_remove(li, 101);
    // lista_remove_ultimo(li);
    // lista_remove(li, 3);

    // lista_busca(li, 0000);

    struct aluno aluno;
    lista_consulta_posicao(li, 1, &aluno);
    print_student(aluno);

    lista_imprime(li);

    lista_libera(li);
    return 0;
}


