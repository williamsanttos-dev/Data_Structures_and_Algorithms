#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"


Person* create_person(int number) {
    char *names[100] = {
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

    int id = (rand() % 9999) + 1; // 1-9999
    int age = (rand() % 99) + 18; // 18-99

    Person* person = (Person*) malloc(sizeof(Person));
    
    if (person == NULL)
        return NULL;
    
    strcpy(person->name, names[number]);
    person->id = id;
    person->age = age;

    return person;
}

void populate(Queue* queue, int number) {
    for (int i = 0; i < number; i++) {
        Person* person = create_person(i);
        if (person == NULL) 
            return;
        enqueue(queue, person);
    }
    return;
}


int main() {
    srand(time(NULL));

    Queue* queue = create_queue();
    if (queue == NULL) {
        printf("ERRO NA CRIAÇÃO DA QUEUEU");
        return 0;
    }

    populate(queue, 20);
    print_queue(queue);

    free_queue(queue);

    return 0;
}