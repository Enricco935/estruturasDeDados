// Implementação de TADs simples e grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 19/10/2026

// Professor:
// Walace de Almeida Rodrigues

#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#include "caminho.h"

/* Primeira aresta que pode ser percorrida a partir de v. */
static int primeiraAresta(Grafo *g, int v) {
    return GehDirigido(g) ? GAprimaSaida(g, v) : GAprimaAresta(g, v);
}

/* Próxima aresta que pode ser percorrida a partir de v. */
static int proximaAresta(Grafo *g, int v, int a) {
    return GehDirigido(g) ? GAproxSaida(g, v, a) : GAproxAresta(g, v, a);
}

/*
 * Os vetores auxiliares são indexados pelo identificador do vértice.
 * O tamanho é o maior id existente + 1, pois após remoções os ids
 * podem ser maiores que a quantidade de vértices.
 */
static int tamanhoPorVertice(Grafo *g) {
    int maior = 0;
    for (int v = GVprimeiroVertice(g); v != 0; v = GVproximoVertice(g, v)) {
        maior = v;
    }
    return maior + 1;
}

void Gcaminho(Grafo *g, float *pesos, int a, int b) {
    if (g == NULL || pesos == NULL ||
        !GBexisteIdVertice(g, a) || !GBexisteIdVertice(g, b)) {
        return;
    }

    int tamanho = tamanhoPorVertice(g);
    double *distancia = malloc((size_t)tamanho * sizeof(double));
    int *anterior = calloc((size_t)tamanho, sizeof(int));
    int *visitado = calloc((size_t)tamanho, sizeof(int));
    int *caminho = malloc((size_t)tamanho * sizeof(int));

    if (distancia == NULL || anterior == NULL || visitado == NULL ||
        caminho == NULL) {
        free(distancia);
        free(anterior);
        free(visitado);
        free(caminho);
        return;
    }

    for (int v = 0; v < tamanho; v++) {
        distancia[v] = DBL_MAX;
    }
    distancia[a] = 0.0;

    for (;;) {
        /* Vértice não visitado com a menor distância conhecida. */
        int atual = 0;
        for (int v = GVprimeiroVertice(g); v != 0;
             v = GVproximoVertice(g, v)) {
            if (!visitado[v] && distancia[v] < DBL_MAX &&
                (atual == 0 || distancia[v] < distancia[atual])) {
                atual = v;
            }
        }

        if (atual == 0 || atual == b) {
            break;
        }
        visitado[atual] = 1;

        /* Relaxa as arestas que saem do vértice atual. */
        for (int aresta = primeiraAresta(g, atual); aresta != 0;
             aresta = proximaAresta(g, atual, aresta)) {
            int vizinho = GVvizinho(g, atual, aresta);
            double nova = distancia[atual] + pesos[aresta];

            if (vizinho > 0 && !visitado[vizinho] &&
                nova < distancia[vizinho]) {
                distancia[vizinho] = nova;
                anterior[vizinho] = atual;
            }
        }
    }

    if (distancia[b] == DBL_MAX) {
        /* Sem caminho: imprime apenas o vértice de partida. */
        printf("%d\n", a);
    } else {
        int quantidade = 0;
        for (int v = b; v != 0; v = (v == a) ? 0 : anterior[v]) {
            caminho[quantidade++] = v;
        }

        printf("%d", caminho[quantidade - 1]);
        for (int i = quantidade - 2; i >= 0; i--) {
            printf(" -> %d", caminho[i]);
        }
        printf("\n");
    }

    free(distancia);
    free(anterior);
    free(visitado);
    free(caminho);
}
