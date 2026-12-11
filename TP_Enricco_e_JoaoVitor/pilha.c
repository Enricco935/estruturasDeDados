// TAD Pilha

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdlib.h>
#include "pilha.h"

typedef struct no {
    void *conteudo;
    struct no *anterior;   /* nó que estava no topo antes deste */
} No;

struct pilha {
    No *topo;
    int tamanho;
};

Pilha *Pcria(void) {
    Pilha *pilha = malloc(sizeof(Pilha));
    if (pilha == NULL)
        return NULL;

    pilha->topo = NULL;
    pilha->tamanho = 0;
    return pilha;
}

void Pdestroi(Pilha **pilha) {
    /* remove os nós um por um e depois libera a pilha.
       Os conteúdos são de quem usou a pilha, não liberamos aqui. */
    while (!Pvazia(*pilha))
        Premove(*pilha);

    free(*pilha);
    *pilha = NULL;
}

int Pvazia(Pilha *pilha) {
    return pilha->topo == NULL;
}

int Pcheia(void) {
    return 0;
}

int Ptamanho(Pilha *pilha) {
    return pilha->tamanho;
}

void *Pexamina(Pilha *pilha) {
    if (Pvazia(pilha))
        return NULL;
    return pilha->topo->conteudo;
}

void Pinsere(Pilha *pilha, void *conteudo) {
    No *novo = malloc(sizeof(No));
    novo->conteudo = conteudo;

    /* o novo nó aponta para o antigo topo e vira o topo */
    novo->anterior = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
}

void *Premove(Pilha *pilha) {
    if (Pvazia(pilha))
        return NULL;

    No *removido = pilha->topo;
    void *conteudo = removido->conteudo;

    /* o topo passa a ser o nó de baixo */
    pilha->topo = removido->anterior;
    free(removido);
    pilha->tamanho--;

    return conteudo;
}
