// Caminho mais curto (tarefa 2 do TP da TAD Grafo)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef CAMINHO_H
#define CAMINHO_H

#include "grafo.h"

/*
 * Vetor de pesos: tem |A| + 1 posições e pesos[a] é o peso da aresta a.
 * A posição 0 não é usada (assim o id da aresta já é o índice).
 */

/*
 * Imprime o trajeto mais curto de a até b no grafo dirigido g,
 * no formato "3 -> 6 -> 1 -> 2". Se não existir caminho, imprime só "a".
 */
void Gcaminho(Grafo g, float *pesos, int a, int b);

/*
 * Algoritmo de Dijkstra (usado pelo Gcaminho e pelo CMC dos algoritmos).
 *
 * dirigido = 1: anda só pelas arestas de saída (GAprimaSaida...)
 * dirigido = 0: anda pela estrela do vértice (GAprimaAresta...)
 *
 * Preenche, para cada vértice v (vetores com |V| + 1 posições):
 *   antVertice[v] = vértice de onde se chega em v no caminho mais curto
 *   antAresta[v]  = aresta usada para chegar em v
 * Retorna a distância de origem até destino, ou -1 se não houver caminho.
 */
float Gdijkstra(Grafo g, float *pesos, int dirigido, int origem, int destino,
                int *antVertice, int *antAresta);

#endif
