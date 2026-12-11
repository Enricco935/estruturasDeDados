// Caminho mais curto (tarefa 2 do TP da TAD Grafo)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "caminho.h"

float Gdijkstra(Grafo g, float *pesos, int dirigido, int origem, int destino,
                int *antVertice, int *antAresta) {
    int nv = GInumeroVertices(g);

    /* dist[v] = menor distância conhecida até v (-1 = ainda infinita)
       fechado[v] = 1 quando a distância de v já é definitiva */
    float *dist = malloc((nv + 1) * sizeof(float));
    int *fechado = calloc(nv + 1, sizeof(int));

    for (int v = 1; v <= nv; v++) {
        dist[v] = -1;
        antVertice[v] = 0;
        antAresta[v] = 0;
    }
    dist[origem] = 0;

    while (1) {
        /* escolhe o vértice aberto com a menor distância */
        int u = 0;
        for (int v = 1; v <= nv; v++) {
            if (!fechado[v] && dist[v] >= 0 && (u == 0 || dist[v] < dist[u]))
                u = v;
        }

        /* nenhum vértice alcançável sobrou, ou já chegamos no destino */
        if (u == 0 || u == destino)
            break;

        fechado[u] = 1;

        /* relaxa as arestas que saem de u */
        int a = dirigido ? GAprimaSaida(g, u) : GAprimaAresta(g, u);
        while (a != 0) {
            int w = GVvizinho(g, a, u);
            float nova = dist[u] + pesos[a];

            if (!fechado[w] && (dist[w] < 0 || nova < dist[w])) {
                dist[w] = nova;
                antVertice[w] = u;
                antAresta[w] = a;
            }

            a = dirigido ? GAproxSaida(g, u, a) : GAproxAresta(g, u, a);
        }
    }

    float resposta = dist[destino];
    free(dist);
    free(fechado);
    return resposta;
}

void Gcaminho(Grafo g, float *pesos, int a, int b) {
    if (!GBexisteIdVertice(g, a) || !GBexisteIdVertice(g, b))
        return;

    int nv = GInumeroVertices(g);
    int *antVertice = malloc((nv + 1) * sizeof(int));
    int *antAresta = malloc((nv + 1) * sizeof(int));
    int *caminho = malloc((nv + 1) * sizeof(int));

    float distancia = Gdijkstra(g, pesos, 1, a, b, antVertice, antAresta);

    if (distancia < 0) {
        /* não existe caminho: imprime só o vértice de partida */
        printf("%d\n", a);
    } else {
        /* volta do destino até a origem guardando os vértices */
        int n = 0;
        for (int v = b; v != a; v = antVertice[v])
            caminho[n++] = v;
        caminho[n++] = a;

        /* imprime de trás pra frente (origem -> destino) */
        printf("%d", caminho[n - 1]);
        for (int i = n - 2; i >= 0; i--)
            printf(" -> %d", caminho[i]);
        printf("\n");
    }

    free(antVertice);
    free(antAresta);
    free(caminho);
}
