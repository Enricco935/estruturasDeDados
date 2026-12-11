// TAD Pilha

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef PILHA_H
#define PILHA_H

/*
 * Pilha (LIFO): o último elemento que entra é o primeiro que sai.
 * Os elementos são ponteiros (void *), então a pilha guarda qualquer tipo.
 * Implementação dinâmica, encadeada pelo nó anterior.
 */

typedef struct pilha Pilha;

Pilha *Pcria(void);
void Pdestroi(Pilha **pilha);

int Pvazia(Pilha *pilha);
int Pcheia(void);        /* lista dinâmica: nunca fica cheia */
int Ptamanho(Pilha *pilha);
void *Pexamina(Pilha *pilha);    /* olha o topo sem remover */

void Pinsere(Pilha *pilha, void *conteudo);   /* push */
void *Premove(Pilha *pilha);                  /* pop  */

#endif
