#include <stdlib.h>
#include <stdio.h>
#include "ListaSequencial.h"
#define MAX 100

struct lista
{
    int qtd;
    struct aluno dados[MAX];
};

Lista* lista_cria() {
    Lista *li;
    li = (Lista*) malloc(sizeof(struct lista));

    if (li != NULL) 
        li->qtd = 0;
    
    return li;
}

int lista_vazia(Lista* lista) {
    if (lista == NULL) 
        return -1;
    return (lista->qtd == 0);
}

int lista_cheia(Lista* lista) {
    if (lista == NULL) 
        return -1;
    return (lista->qtd == MAX);
}

int tamanho_lista(Lista* lista) {
    if (lista == NULL) 
        return -1;
    return lista->qtd;
}


int lista_insere_final(Lista* li, struct aluno al) {
    if (li == NULL || lista_cheia(li)) 
        return -1;

    li->dados[li->qtd] = al;
    li->qtd++;

    return 1;
}

int lista_insere_inicio(Lista* li, struct aluno al) {    
    if (lista_cheia(li) || li == NULL) 
        return -1;

    for (int i = li->qtd-1; i >=0; i--)  
        li->dados[i] = li->dados[i+1];
    
    li->dados[0] = al;
    li->qtd++;
    return 1;
}


int lista_insere_posicao(Lista* li, int pos, struct aluno valor) {
    if (li == NULL || pos <= 0 || lista_cheia(li) || pos > MAX || pos > li->qtd+1) 
        return -1;

    for (int i = li->qtd; i >= pos; i--) {
        li->dados[i] = li->dados[i-1]; 
    }
    li->dados[pos-1] = valor;
    li->qtd++;

    return 1;
}

int lista_insere_ordernada(Lista* li, struct aluno al) {
    if (li == NULL || lista_cheia(li))
        return -1;

    if (lista_vazia(li)) 
        return lista_insere_inicio(li, al);
    
    int pos = -1;
    for (int i = li->qtd-1; i >= 0; i--) 
        if (al.matricula < li->dados[i].matricula) 
            pos = i+1;
        
    if (pos == -1) 
        return lista_insere_final(li, al);
    // printf("POS: %d\n", pos);
    return lista_insere_posicao(li, pos, al);
}

int lista_consulta_posicao(Lista* lista, int posicao, struct aluno *al) {
    if (lista == NULL)
        return -1;

    if (lista->qtd == 0 || posicao < 0 || posicao >= lista->qtd) 
        return 0;
    
    *al = lista->dados[posicao-1];
    return 1;
}

int lista_consulta_valor(Lista* lista, int matricula) {
    for (int i = 0; i<lista->qtd; i++) {
        if (lista->dados[i].matricula == matricula) return i;
    }
    return -1;
}

void lista_imprime(Lista* lista)  {
    if (lista->qtd == 0) {
        printf("Lista vazia\n");
        return;
    } 
    if (lista == NULL) {
        printf("Lista inválida\n");
        return;
    }
    for (int i = 0; i<lista->qtd; i++) {
        printf("\nIndex: %d\n", i);
        printf("Aluno %d:\n", i+1);
        printf("Nome: %s\n", lista->dados[i].nome);
        printf("Matricula: %d\n", lista->dados[i].matricula);
        printf("Notas: %.1f, %.1f, %.1f\n", lista->dados[i].n1, lista->dados[i].n2, lista->dados[i].n3);
    }
}

int lista_busca(Lista* lista, int matricula) {
    if (lista == NULL) 
        return -1;
    for (int i = 0; i < lista->qtd; i++) {
        if (lista->dados[i].matricula == matricula) 
            return 1;
    }
    return 0;
}

int lista_remove_inicio(Lista* li) {
    if (li == NULL || lista_vazia(li)) 
        return -1;

    for (int i = 0; i < li->qtd-1; i++) {
        li->dados[i] = li->dados[i+1];
    }
    li->qtd--;
    return 1;
}

int lista_remove(Lista* li, int mat) {
    if (li == NULL || lista_vazia(li))
        return -1;

    int index = -1;
    for (int i = 0; i < li->qtd; i++) {
        if (li->dados[i].matricula == mat) {
            index = i;
            break;
        }
    }

    if (index == -1) 
        return -1;
    
    for (int i = index; i < li->qtd-1; i++) {
        li->dados[i] = li->dados[i+1];
    }
    li->qtd--;

    return 1;
}

int lista_remove_ultimo(Lista* li) {
    if (li == NULL || lista_vazia(li))
        return -1;

    li->qtd--;
    return 1;   
}

void lista_libera(Lista* lista) {
    free(lista);
}

