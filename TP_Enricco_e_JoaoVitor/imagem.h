// Exportação do grafo para o Graphviz (.dot e imagem .png)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef IMAGEM_H
#define IMAGEM_H

#include "grafo.h"

/* Salva o grafo no formato .dot. Retorna 1 se conseguiu. */
int salvaDot(Grafo g, int dirigido, float *pesos, char *nome);

/* Igual ao salvaDot, mas desenha em destaque (vermelho) as arestas
   com destaque[a] = 1 e os vértices delas. destaque tem |A| + 1
   posições; se for NULL nada é destacado. */
int salvaDotDestaque(Grafo g, int dirigido, float *pesos, int *destaque,
                     char *nome);

/* Pergunta o nome, salva o .dot e, se o usuário quiser, gera e abre
   a imagem PNG (precisa do Graphviz instalado). */
void salvaImagem(Grafo g, int dirigido, float *pesos);

#endif
