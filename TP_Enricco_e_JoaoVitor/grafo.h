// TAD Grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef GRAFO_H
#define GRAFO_H

/*
 * Convenções (iguais às do enunciado):
 *  - prefixo G + letra do tipo de retorno: G (Grafo), V (vértice),
 *    A (aresta), B (booleano), I (inteiro);
 *  - vértices e arestas são numerados 1, 2, 3, ... na ordem de criação;
 *  - o número 0 significa "vértice/aresta que não existe";
 *  - as funções não imprimem nada, só retornam o resultado.
 *
 * O mesmo grafo serve como dirigido ou não dirigido. Quem decide é o
 * algoritmo, pela função que usa para consultar:
 *  - dirigido:     GBexisteArestaDir, GAprimaSaida, GAprimaEntrada...
 *  - não dirigido: GBexisteAresta, GAprimaAresta...
 */

struct grafo;
typedef struct grafo *Grafo;

/* ---------- operações do grafo ---------- */

Grafo GGcriaGrafo(int v, int a);
Grafo GGdestroiGrafo(Grafo g);          /* sempre retorna NULL */

int GVcriaVertice(Grafo g);             /* retorna o id do vértice criado */
int GAcriaAresta(Grafo g, int v1, int v2); /* retorna o id da aresta criada */

int GBexisteIdVertice(Grafo g, int v);
int GBexisteIdAresta(Grafo g, int a);
int GBexisteArestaDir(Grafo g, int v1, int v2);
int GBexisteAresta(Grafo g, int v1, int v2);

int GApegaArestaDir(Grafo g, int v1, int v2);
int GApegaAresta(Grafo g, int v1, int v2);

int GVprimeiroVertice(Grafo g);
int GVproximoVertice(Grafo g, int v1);
int GAprimeiraAresta(Grafo g);
int GAproximaAresta(Grafo g, int a1);

int GInumeroVertices(Grafo g);
int GInumeroVerticesMax(Grafo g);
int GInumeroArestas(Grafo g);
int GInumeroArestasMax(Grafo g);

Grafo GGcarregaGrafo(char *f);
int GBsalvaGrafo(Grafo g, char *f);

/* ---------- operações dos vértices ---------- */

int GIpegaGrau(Grafo g, int v);

/* estrela do vértice (grafo não dirigido) */
int GAprimaAresta(Grafo g, int v);
int GAproxAresta(Grafo g, int v, int a1);

/* estrela de entrada (grafo dirigido) */
int GAprimaEntrada(Grafo g, int v);
int GAproxEntrada(Grafo g, int v, int a1);

/* estrela de saída (grafo dirigido) */
int GAprimaSaida(Grafo g, int v);
int GAproxSaida(Grafo g, int v, int a1);

/* ---------- operações das arestas ---------- */

int GBarestaLaco(Grafo g, int a);
int GValfa(Grafo g, int a);             /* vértice de partida */
int GVomega(Grafo g, int a);            /* vértice de chegada */
int GVvizinho(Grafo g, int a, int v1);  /* o outro extremo da aresta */

#endif
