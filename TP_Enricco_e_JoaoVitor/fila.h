// TAD Fila

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef FILA_H
#define FILA_H

/*
 * Fila (FIFO): o primeiro elemento que entra é o primeiro que sai.
 * Os elementos são ponteiros (void *).
 * Implementação dinâmica: "in" é o fim (onde entra) e "out" é o
 * começo (de onde sai).
 */

typedef struct fila Fila;

Fila *Fcria(void);
void Fdestroi(Fila **fila);

int Fvazia(Fila *fila);
int Fcheia(void);        /* lista dinâmica: nunca fica cheia */
int Ftamanho(Fila *fila);
void *Fexamina(Fila *fila);     /* olha o próximo a sair sem remover */

void Finsere(Fila *fila, void *conteudo);    /* enqueue */
void *Fremove(Fila *fila);                   /* dequeue */

#endif
