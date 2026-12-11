// TAD Lista

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef LISTA_H
#define LISTA_H

/*
 * Lista duplamente encadeada. Os elementos são ponteiros (void *) e
 * as posições começam em 0.
 */

typedef struct lista Lista;

Lista *Lcria(void);
void Ldestroi(Lista **lista);

int Lvazia(Lista *lista);
int Lcheia(void);        /* lista dinâmica: nunca fica cheia */
int Ltamanho(Lista *lista);

/* retorna o elemento da posição (NULL se a posição não existir) */
void *Lexamina(Lista *lista, int posicao);

/* retorna a posição do elemento ou -1 se não achar.
   compara(a, b) deve retornar 1 quando a e b forem iguais. */
int Llocaliza(Lista *lista, void *elemento, int (*compara)(void *a, void *b));

/* insere na posição (0 até tamanho); retorna 0 se a posição for inválida */
int Linsere(Lista *lista, void *conteudo, int posicao);

/* remove e retorna o elemento da posição (NULL se não existir) */
void *Lremove(Lista *lista, int posicao);

#endif
