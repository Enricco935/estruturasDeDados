#pragma once

#include "Grafo.h"

/*
 * Encontra e imprime o caminho mais curto do vértice a até o vértice b
 * (algoritmo de Dijkstra), no formato "3 -> 6 -> 1 -> 2".
 *
 * pesos: vetor de |A| + 1 posições indexado pelo identificador da
 *        aresta (pesos[0] não é usado); pesos devem ser não negativos.
 *
 * Se não existir caminho, imprime apenas o vértice de partida.
 * Em grafos dirigidos usa a estrela de saída; em não dirigidos, a
 * estrela do vértice.
 */
void Gcaminho(Grafo *g, float *pesos, int a, int b);
