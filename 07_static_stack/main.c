#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "stack.h"

void print_book(Book* book) {
    printf("======================================================================\n");
    printf("%-40s %20s %10d\n", book->name, book->author, book->id);
    return;
}

Book* create_book(int i) {

    char* names[50] = {
    "J.R.R. Tolkien",
    "J.R.R. Tolkien",
    "J.K. Rowling",
    "C.S. Lewis",
    "Robert Jordan",
    "George R.R. Martin",
    "Patrick Rothfuss",
    "Brandon Sanderson",
    "Frank Herbert",
    "Isaac Asimov",
    "William Gibson",
    "George Orwell",
    "Aldous Huxley",
    "Ray Bradbury",
    "Douglas Adams",
    "Mary Shelley",
    "Bram Stoker",
    "H.G. Wells",
    "Jules Verne",
    "Michael Crichton",
    "Liu Cixin",
    "Ursula K. Le Guin",
    "Dan Simmons",
    "Ernest Cline",
    "José Saramago",
    "Machado de Assis",
    "João Guimarães Rosa",
    "Aluísio Azevedo",
    "Jorge Amado",
    "Graciliano Ramos",
    "Clarice Lispector",
    "Franz Kafka",
    "Fyodor Dostoevsky",
    "Victor Hugo",
    "Alexandre Dumas",
    "Oscar Wilde",
    "Lewis Carroll",
    "Antoine de Saint-Exupéry",
    "Neil Gaiman",
    "Terry Pratchett",
    "Andrzej Sapkowski",
    "Stephen King",
    "Philip Pullman",
    "Rick Riordan",
    "Christopher Paolini",
    "Erin Morgenstern",
    "Susanna Clarke",
    "Emily Brontë",
    "Jane Austen",
    "Homer"
};

char* books[50] = {
    "O Senhor dos Aneis",
    "O Hobbit",
    "Harry Potter e a Pedra Filosofal",
    "O Leao, a Feiticeira e o Guarda-Roupa",
    "O Olho do Mundo",
    "A Guerra dos Tronos",
    "O Nome do Vento",
    "O Imperio Final",
    "Duna",
    "Fundacao",
    "Neuromancer",
    "1984",
    "Admiravel Mundo Novo",
    "Fahrenheit 451",
    "O Guia do Mochileiro das Galaxias",
    "Frankenstein",
    "Dracula",
    "A Maquina do Tempo",
    "Viagem ao Centro da Terra",
    "Jurassic Park",
    "O Problema dos Tres Corpos",
    "A Mao Esquerda da Escuridao",
    "Hyperion",
    "Jogador Numero Um",
    "Ensaio Sobre a Cegueira",
    "Dom Casmurro",
    "Grande Sertao: Veredas",
    "O Cortico",
    "Capitaes da Areia",
    "Vidas Secas",
    "A Hora da Estrela",
    "A Metamorfose",
    "Crime e Castigo",
    "Os Miseraveis",
    "O Conde de Monte Cristo",
    "O Retrato de Dorian Gray",
    "Alice no Pais das Maravilhas",
    "O Pequeno Principe",
    "Deuses Americanos",
    "Belas Maldicoes",
    "O Ultimo Desejo",
    "It: A Coisa",
    "A Bussola de Ouro",
    "Percy Jackson e o Ladrao de Raios",
    "Eragon",
    "O Circo da Noite",
    "Jonathan Strange e o Senhor Norrell",
    "O Morro dos Ventos Uivantes",
    "Orgulho e Preconceito",
    "Odisseia"
};

    Book* book = (Book*) malloc(sizeof(Book));

    if (book == NULL)
        return NULL;

    book->id = (rand() % 9999) + 1; // 1-9999
    strcpy(book->author, names[i]);
    strcpy(book->name, books[i]);

    return book;
}

void populate(Stack* stack, int number) {
    for (int i = 0; i < number; i++) {
        Book* book = create_book(i);
        if (book == NULL) {
            printf("ERROR_CREATING_BOOK");
            return;
        }
        if (!push(stack, book)) {
            printf("ERROR_INSERTING_BOOK_STACK");
            return;
        }
    }
    return;
}

int main() {
    srand(time(NULL));

    Stack* stack = create_stack();

    if (stack == NULL) {
        printf("ERROR_CREATING_STACK");
        return 0;
    }
    populate(stack, 25);
    print_stack(stack);

    if (!pop(stack)) {
        printf("ERROR_REMOVING_BOOK_STACK");
        return 0;
    }

    Book* book;
    if (!top(stack, &book)) {
        printf("ERROR_RETURNING_BOOK_STACK");
        return 0;
    }
    print_book(book);


    free_stack(stack);
    
    return 0;
}