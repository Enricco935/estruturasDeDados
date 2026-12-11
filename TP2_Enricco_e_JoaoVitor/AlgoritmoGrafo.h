#pragma once

#include "Grafo.h"

/*
 * Algoritmos sobre a TAD Grafo.
 *
 * O tipo do grafo (dirigido ou não) define como ele é percorrido:
 * - dirigido: usa a estrela de saída de cada vértice (GAprimaSaida);
 * - não dirigido: usa a estrela do vértice (GAprimaAresta).
 *
 * Vetores de pesos são indexados pelo identificador da aresta
 * (pesos[a] é o peso da aresta a; pesos[0] não é usado) e devem ter
 * pelo menos GImaiorIdAresta(grafo) + 1 posições.
 */

/* Maior identificador de vértice existente (0 se não houver). */
int GImaiorIdVertice(Grafo *grafo);

/* Maior identificador de aresta existente (0 se não houver). */
int GImaiorIdAresta(Grafo *grafo);

/* BEL: imprime o histórico de visitação, ex.: v1,a3,v2,a5,v4 */
void GbuscaLargura(Grafo *grafo, int inicio);

/* BEP: imprime o histórico de visitação, ex.: v1,a3,v2,a5,v4 */
void GbuscaProfundidade(Grafo *grafo, int inicio);

/* CMC (Dijkstra): imprime o caminho v<id>,a<id>,... e a distância. */
void GcaminhoMaisCurto(Grafo *grafo, const float *pesos,
                       int inicio, int chegada);

/* CC: imprime os conjuntos conexos, ex.: {1,2,3}, {4,5} */
void GcomponentesConexos(Grafo *grafo);

/* AGM (Kruskal): imprime a lista de arestas da árvore geradora mínima. */
void Gkruskal(Grafo *grafo, const float *pesos);
