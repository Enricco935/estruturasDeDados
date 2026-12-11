// TAD Fila

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdlib.h>
#include "fila.h"

typedef struct no {
    void *conteudo;
    struct no *proximo;   /* nó que entrou depois deste */
} No;

struct fila {
    No *in;     /* último que entrou */
    No *out;    /* próximo a sair */
    int tamanho;
};

Fila *Fcria(void) {
    Fila *fila = malloc(sizeof(Fila));
    if (fila == NULL)
        return NULL;

    fila->in = NULL;
    fila->out = NULL;
    fila->tamanho = 0;
    return fila;
}

void Fdestroi(Fila **fila) {
    while (!Fvazia(*fila))
        Fremove(*fila);

    free(*fila);
    *fila = NULL;
}

int Fvazia(Fila *fila) {
    return fila->out == NULL;
}

int Fcheia(void) {
    return 0;
}

int Ftamanho(Fila *fila) {
    return fila->tamanho;
}

void *Fexamina(Fila *fila) {
    if (Fvazia(fila))
        return NULL;
    return fila->out->conteudo;
}

void Finsere(Fila *fila, void *conteudo) {
    No *novo = malloc(sizeof(No));
    novo->conteudo = conteudo;
    novo->proximo = NULL;

    /* entra no fim da fila */
    if (Fvazia(fila))
        fila->out = novo;          /* fila vazia: é também o primeiro */
    else
        fila->in->proximo = novo;

    fila->in = novo;
    fila->tamanho++;
}

void *Fremove(Fila *fila) {
    if (Fvazia(fila))
        return NULL;

    No *removido = fila->out;
    void *conteudo = removido->conteudo;

    /* sai do começo da fila */
    fila->out = removido->proximo;
    if (fila->out == NULL)
        fila->in = NULL;           /* a fila ficou vazia */

    free(removido);
    fila->tamanho--;
    return conteudo;
}
