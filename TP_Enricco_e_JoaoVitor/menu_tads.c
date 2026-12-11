// Menus de teste das TADs básicas (pilha, fila e lista)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "menu_tads.h"
#include "entrada.h"
#include "pilha.h"
#include "fila.h"
#include "lista.h"

/* As TADs guardam ponteiros, então cada número digitado é alocado. */
static int *novoNumero(int valor) {
    int *p = malloc(sizeof(int));
    *p = valor;
    return p;
}

static int comparaNumeros(void *a, void *b) {
    return *(int *)a == *(int *)b;
}

/* Mostra a pilha com o topo à esquerda: < 7, 5, 6 >.
   Usa só a TAD: tira tudo para uma pilha auxiliar e depois devolve. */
static void mostraPilha(Pilha *p) {
    Pilha *aux = Pcria();

    printf("Pilha: <");
    while (!Pvazia(p)) {
        int *x = Premove(p);
        printf(" %d%s", *x, Pvazia(p) ? "" : ",");
        Pinsere(aux, x);
    }
    printf(" >\n");

    while (!Pvazia(aux))
        Pinsere(p, Premove(aux));
    Pdestroi(&aux);
}

void menuPilha(void) {
    Pilha *p = Pcria();
    int op;

    do {
        printf("\n--- PILHA ---\n");
        mostraPilha(p);
        printf("1 - Inserir (push)\n");
        printf("2 - Remover (pop)\n");
        printf("3 - Examinar topo\n");
        printf("0 - Voltar\n");
        op = leInteiro("Opcao: ");

        if (op == 1) {
            Pinsere(p, novoNumero(leInteiro("Numero: ")));
        } else if ((op == 2 || op == 3) && Pvazia(p)) {
            printf("A pilha esta vazia.\n");
        } else if (op == 2) {
            int *x = Premove(p);
            printf("Removido: %d\n", *x);
            free(x);
        } else if (op == 3) {
            printf("Topo: %d\n", *(int *)Pexamina(p));
        } else if (op != 0) {
            printf("Opcao invalida.\n");
        }
    } while (op != 0);

    while (!Pvazia(p))
        free(Premove(p));
    Pdestroi(&p);
}

/* Mostra a fila como no enunciado: entra pela esquerda e sai pela
   direita. Para percorrer, remove e insere de novo cada elemento. */
static void mostraFila(Fila *f) {
    int n = Ftamanho(f);
    int *valores = malloc((n + 1) * sizeof(int));

    for (int i = 0; i < n; i++) {
        int *x = Fremove(f);
        valores[i] = *x;      /* valores[0] é o próximo a sair */
        Finsere(f, x);
    }

    printf("Fila: entrada -> <");
    for (int i = n - 1; i >= 0; i--)
        printf(" %d%s", valores[i], i > 0 ? "," : "");
    printf(" > -> saida\n");

    free(valores);
}

void menuFila(void) {
    Fila *f = Fcria();
    int op;

    do {
        printf("\n--- FILA ---\n");
        mostraFila(f);
        printf("1 - Inserir\n");
        printf("2 - Remover\n");
        printf("3 - Examinar proximo a sair\n");
        printf("0 - Voltar\n");
        op = leInteiro("Opcao: ");

        if (op == 1) {
            Finsere(f, novoNumero(leInteiro("Numero: ")));
        } else if ((op == 2 || op == 3) && Fvazia(f)) {
            printf("A fila esta vazia.\n");
        } else if (op == 2) {
            int *x = Fremove(f);
            printf("Removido: %d\n", *x);
            free(x);
        } else if (op == 3) {
            printf("Proximo a sair: %d\n", *(int *)Fexamina(f));
        } else if (op != 0) {
            printf("Opcao invalida.\n");
        }
    } while (op != 0);

    while (!Fvazia(f))
        free(Fremove(f));
    Fdestroi(&f);
}

static void mostraLista(Lista *l) {
    printf("Lista: <");
    for (int i = 0; i < Ltamanho(l); i++)
        printf(" %d%s", *(int *)Lexamina(l, i),
               i < Ltamanho(l) - 1 ? "," : "");
    if (Lvazia(l))
        printf(" >  (vazia)\n");
    else
        printf(" >  (posicoes de 0 a %d)\n", Ltamanho(l) - 1);
}

void menuLista(void) {
    Lista *l = Lcria();
    int op;

    do {
        printf("\n--- LISTA ---\n");
        mostraLista(l);
        printf("1 - Inserir em uma posicao\n");
        printf("2 - Remover de uma posicao\n");
        printf("3 - Examinar uma posicao\n");
        printf("4 - Localizar um numero\n");
        printf("0 - Voltar\n");
        op = leInteiro("Opcao: ");

        if (op == 1) {
            int x = leInteiro("Numero: ");
            int *novo = novoNumero(x);
            if (!Linsere(l, novo, leInteiro("Posicao: "))) {
                printf("Posicao invalida.\n");
                free(novo);
            }
        } else if (op == 2) {
            int *x = Lremove(l, leInteiro("Posicao: "));
            if (x == NULL) {
                printf("Posicao invalida.\n");
            } else {
                printf("Removido: %d\n", *x);
                free(x);
            }
        } else if (op == 3) {
            int *x = Lexamina(l, leInteiro("Posicao: "));
            if (x == NULL)
                printf("Posicao invalida.\n");
            else
                printf("Elemento: %d\n", *x);
        } else if (op == 4) {
            int x = leInteiro("Numero: ");
            int pos = Llocaliza(l, &x, comparaNumeros);
            if (pos < 0)
                printf("%d nao esta na lista.\n", x);
            else
                printf("%d esta na posicao %d.\n", x, pos);
        } else if (op != 0) {
            printf("Opcao invalida.\n");
        }
    } while (op != 0);

    while (!Lvazia(l))
        free(Lremove(l, 0));
    Ldestroi(&l);
}
