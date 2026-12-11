// Algoritmos em grafos (TP de algoritmos)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "grafo.h"

/*
 * Em todos os algoritmos:
 *  - dirigido = 1 percorre só as arestas de saída de cada vértice;
 *  - dirigido = 0 percorre a estrela do vértice (ignora a direção);
 *  - pesos[a] é o peso da aresta a (posição 0 não usada).
 *
 * Os históricos e caminhos saem no formato do enunciado:
 *   v1,a3,v2,a5,...
 */

/* AGM (Kruskal): lista as arestas da árvore geradora mínima */
void GarvoreGeradoraMinima(Grafo g, float *pesos);

/* Kruskal: coloca em arestas[] (|A| posições) os ids das arestas da
   AGM, na ordem em que foram escolhidas. Retorna quantas são. */
int Gkruskal(Grafo g, float *pesos, int *arestas);

/* BEL: histórico de visitação da busca em largura */
void GbuscaLargura(Grafo g, int dirigido, int inicio);

/* BEP: histórico de visitação da busca em profundidade */
void GbuscaProfundidade(Grafo g, int dirigido, int inicio);

/*
 * Iguais à BEL e à BEP, mas também salvam uma tabela .csv (separada
 * por ",") com uma linha por vértice, na ordem de visita. Se
 * arquivoCsv for NULL, não salvam nada.
 *
 * BEL: ordem,vertice,pai,aresta,nivel,fila
 *   nivel = número de arestas desde o início
 *   fila  = como a fila ficou depois de processar o vértice
 *
 * BEP: ordem,vertice,pai,aresta,descoberta,termino
 *   descoberta/termino = tempo em que o vértice foi visitado e em que
 *   a busca terminou de explorar tudo a partir dele (o contador
 *   aumenta 1 a cada evento)
 *
 * Vértices que a busca não alcança aparecem no fim da tabela.
 */
void GbuscaLarguraCsv(Grafo g, int dirigido, int inicio, char *arquivoCsv);
void GbuscaProfundidadeCsv(Grafo g, int dirigido, int inicio,
                           char *arquivoCsv);

/* CMC: caminho mais curto e a distância percorrida */
void GcaminhoMaisCurto(Grafo g, float *pesos, int dirigido,
                       int inicio, int chegada);

/* CC: conjuntos conexos, ex.: {1,2,3}, {4,5} */
void GcomponentesConexos(Grafo g);

#endif
