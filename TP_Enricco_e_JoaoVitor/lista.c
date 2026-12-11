// TAD Lista

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdlib.h>
#include "lista.h"

typedef struct no {
    void *conteudo;
    struct no *proximo;
    struct no *anterior;
} No;

struct lista {
    int tamanho;
    No *inicio;
    No *fim;
};

/* ---------- funções internas ---------- */

/* acha o nó da posição andando pelo lado mais perto (início ou fim) */
static No *encontraNo(Lista *lista, int posicao) {
    if (posicao < 0 || posicao >= lista->tamanho)
        return NULL;

    No *atual;
    if (posicao < lista->tamanho / 2) {
        atual = lista->inicio;
        for (int i = 0; i < posicao; i++)
            atual = atual->proximo;
    } else {
        atual = lista->fim;
        for (int i = lista->tamanho - 1; i > posicao; i--)
            atual = atual->anterior;
    }
    return atual;
}

/* ---------- funções da TAD ---------- */

Lista *Lcria(void) {
    Lista *lista = malloc(sizeof(Lista));
    if (lista == NULL)
        return NULL;

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
    return lista;
}

void Ldestroi(Lista **lista) {
    while (!Lvazia(*lista))
        Lremove(*lista, 0);

    free(*lista);
    *lista = NULL;
}

int Lvazia(Lista *lista) {
    return lista->tamanho == 0;
}

int Lcheia(void) {
    return 0;
}

int Ltamanho(Lista *lista) {
    return lista->tamanho;
}

void *Lexamina(Lista *lista, int posicao) {
    No *no = encontraNo(lista, posicao);
    return no == NULL ? NULL : no->conteudo;
}

int Llocaliza(Lista *lista, void *elemento, int (*compara)(void *a, void *b)) {
    int posicao = 0;
    for (No *p = lista->inicio; p != NULL; p = p->proximo) {
        if (compara(p->conteudo, elemento) == 1)
            return posicao;
        posicao++;
    }
    return -1;
}

int Linsere(Lista *lista, void *conteudo, int posicao) {
    if (posicao < 0 || posicao > lista->tamanho)
        return 0;

    No *novo = malloc(sizeof(No));
    novo->conteudo = conteudo;

    if (posicao == lista->tamanho) {
        /* no fim (também cobre a lista vazia) */
        novo->proximo = NULL;
        novo->anterior = lista->fim;
        if (lista->fim != NULL)
            lista->fim->proximo = novo;
        else
            lista->inicio = novo;
        lista->fim = novo;
    } else {
        /* antes do nó que hoje ocupa a posição */
        No *atual = encontraNo(lista, posicao);
        novo->proximo = atual;
        novo->anterior = atual->anterior;
        if (atual->anterior != NULL)
            atual->anterior->proximo = novo;
        else
            lista->inicio = novo;   /* inseriu na posição 0 */
        atual->anterior = novo;
    }

    lista->tamanho++;
    return 1;
}

void *Lremove(Lista *lista, int posicao) {
    No *removido = encontraNo(lista, posicao);
    if (removido == NULL)
        return NULL;

    /* liga o anterior com o próximo, "pulando" o nó removido */
    if (removido->anterior != NULL)
        removido->anterior->proximo = removido->proximo;
    else
        lista->inicio = removido->proximo;

    if (removido->proximo != NULL)
        removido->proximo->anterior = removido->anterior;
    else
        lista->fim = removido->anterior;

    void *conteudo = removido->conteudo;
    free(removido);
    lista->tamanho--;
    return conteudo;
}
