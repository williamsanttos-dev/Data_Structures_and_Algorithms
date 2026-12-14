#ifndef LISTA_H
#define LISTA_H

typedef struct lista Lista;

struct aluno
{
    int matricula;
    char nome[30];
    float n1, n2, n3;
};

// cria uma lista com capacidade definida
Lista* lista_cria();

// Verifica se a lista está vazia
int lista_vazia(Lista* lista);

// Verifica se a lista está cheia
int lista_cheia(Lista* lista);

// retorna tamanho da lista
int tamanho_lista(Lista* lista);

// Insere um elemento no final da lista
int lista_insere_final(Lista* li, struct aluno al);

// Insere um elemento no ínicio da lista
int lista_insere_inicio(Lista* li, struct aluno al);

// Insere um elemento em uma posição específica
int lista_insere_posicao(Lista* li, int pos, struct aluno al);

// Insere um elemento de forma ordenada
int lista_insere_ordernada(Lista* li, struct aluno al);

// Consulta um elemento pela posição
int lista_consulta_posicao(Lista* lista, int posicao, struct aluno *al);

// Consulta um elemento pelo valor e retorna o índicie
int lista_consulta_valor(Lista* lista, int matricula);

// Consulta se um elemento existe pela matricula
int lista_busca(Lista* lista, int matricula);

// Remove um elemento de uma posição qualquer a partir da matricula
int lista_remove(Lista* lista, int mat);

// Remove o último elemento da lista
int lista_remove_ultimo(Lista* lista);

// remove o primeiro elemento da lista
int lista_remove_inicio(Lista* li);

// Percorre e imprime os elementos da lista
void lista_imprime(Lista* lista);

// Libera a memória da lista
void lista_libera(Lista* lista);    


#endif