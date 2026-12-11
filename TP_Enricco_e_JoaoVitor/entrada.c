// Leitura de dados do teclado

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "entrada.h"

/* descarta o resto da linha digitada */
void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* lê um inteiro; se digitar algo errado, pergunta de novo */
int leInteiro(const char *mensagem) {
    int x;
    printf("%s", mensagem);
    while (scanf("%d", &x) != 1) {
        if (feof(stdin))
            exit(0);   /* entrada acabou (ex.: Ctrl+D) */
        limpaBuffer();
        printf("Valor invalido, digite um numero: ");
    }
    limpaBuffer();
    return x;
}

/* lê um número real maior ou igual a zero */
float lePeso(const char *mensagem) {
    float x;
    printf("%s", mensagem);
    while (scanf("%f", &x) != 1 || x < 0) {
        if (feof(stdin))
            exit(0);
        limpaBuffer();
        printf("Peso invalido, digite um numero >= 0: ");
    }
    limpaBuffer();
    return x;
}

/* lê uma palavra (ex.: nome de arquivo) */
void leTexto(const char *mensagem, char *texto) {
    printf("%s", mensagem);
    if (scanf("%255s", texto) != 1)
        exit(0);
    limpaBuffer();
}

/* pergunta s/n e retorna 1 para sim e 0 para não */
int leSimNao(const char *mensagem) {
    char resp[256];
    while (1) {
        leTexto(mensagem, resp);
        if (resp[0] == 's' || resp[0] == 'S')
            return 1;
        if (resp[0] == 'n' || resp[0] == 'N')
            return 0;
        printf("Responda s ou n.\n");
    }
}

/* lê o id de um vértice que exista no grafo g */
int leVertice(Grafo g, const char *mensagem) {
    int v = leInteiro(mensagem);
    while (!GBexisteIdVertice(g, v)) {
        printf("Esse vertice nao existe (use 1 a %d).\n",
               GInumeroVertices(g));
        v = leInteiro(mensagem);
    }
    return v;
}

void pausa(void) {
    printf("\nAperte ENTER para continuar...");
    limpaBuffer();
}
