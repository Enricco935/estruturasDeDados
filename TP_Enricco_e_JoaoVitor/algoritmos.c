// Algoritmos em grafos (TP de algoritmos)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "algoritmos.h"
#include "caminho.h"
#include "fila.h"

/* Funções para andar pelos vizinhos de v, conforme o tipo do grafo.
   Uso: for (a = primeira(...); a != 0; a = proxima(...)) */
static int primeira(Grafo g, int dirigido, int v) {
    return dirigido ? GAprimaSaida(g, v) : GAprimaAresta(g, v);
}

static int proxima(Grafo g, int dirigido, int v, int a) {
    return dirigido ? GAproxSaida(g, v, a) : GAproxAresta(g, v, a);
}

/* ============================================================
   AGM - Árvore geradora mínima (algoritmo de Kruskal)
   ============================================================ */

/*
 * Union-find (conjuntos disjuntos), usado pelo Kruskal para saber se
 * dois vértices já estão na mesma árvore.
 *
 * Cada conjunto é uma árvore guardada no vetor pai[]: pai[v] é o pai
 * de v e a raiz é quem tem pai[v] == v. A raiz representa o conjunto.
 *
 * Duas melhorias deixam as operações quase O(1):
 *  - compressão de caminho: ao procurar a raiz de v, todo vértice do
 *    caminho passa a apontar direto para a raiz;
 *  - união por altura: a árvore mais baixa entra embaixo da mais alta,
 *    assim as árvores não ficam compridas.
 */

/* devolve a raiz (representante) do conjunto de v */
static int ufRaiz(int *pai, int v) {
    if (pai[v] != v)
        pai[v] = ufRaiz(pai, pai[v]);   /* compressão de caminho */
    return pai[v];
}

/* junta os conjuntos de u e v. Retorna 0 se já eram o mesmo conjunto */
static int ufUne(int *pai, int *altura, int u, int v) {
    int ru = ufRaiz(pai, u);
    int rv = ufRaiz(pai, v);
    if (ru == rv)
        return 0;

    /* união por altura */
    if (altura[ru] < altura[rv]) {
        pai[ru] = rv;
    } else if (altura[ru] > altura[rv]) {
        pai[rv] = ru;
    } else {
        pai[rv] = ru;
        altura[ru]++;
    }
    return 1;
}

/*
 * Ideia do Kruskal: ordena as arestas pelo peso e vai pegando da
 * menor para a maior, desde que ela não feche um ciclo.
 *
 * Para saber se fecha ciclo usamos o union-find: cada vértice começa
 * no seu próprio conjunto. Uma aresta só entra se ligar dois
 * conjuntos diferentes; aí os dois conjuntos viram um só.
 *
 * A direção das arestas não importa aqui.
 */
int Gkruskal(Grafo g, float *pesos, int *arestas) {
    int nv = GInumeroVertices(g);
    int na = GInumeroArestas(g);

    int *ordem = malloc((na + 1) * sizeof(int));
    int *pai = malloc((nv + 1) * sizeof(int));
    int *altura = calloc(nv + 1, sizeof(int));

    /* ordem[] recebe os ids das arestas */
    int n = 0;
    for (int a = GAprimeiraAresta(g); a != 0; a = GAproximaAresta(g, a))
        ordem[n++] = a;

    /* ordena por peso (insertion sort, é simples e basta aqui) */
    for (int i = 1; i < n; i++) {
        int atual = ordem[i];
        int j = i - 1;
        while (j >= 0 && pesos[ordem[j]] > pesos[atual]) {
            ordem[j + 1] = ordem[j];
            j--;
        }
        ordem[j + 1] = atual;
    }

    /* cada vértice começa sozinho no seu conjunto */
    for (int v = 1; v <= nv; v++)
        pai[v] = v;

    int escolhidas = 0;

    for (int i = 0; i < n; i++) {
        int a = ordem[i];

        /* só entra se ligar dois conjuntos diferentes; se os dois
           vértices já estão juntos, fecharia um ciclo (ou é laço) */
        if (ufUne(pai, altura, GValfa(g, a), GVomega(g, a)))
            arestas[escolhidas++] = a;
    }

    free(ordem);
    free(pai);
    free(altura);
    return escolhidas;
}

void GarvoreGeradoraMinima(Grafo g, float *pesos) {
    int nv = GInumeroVertices(g);
    int *arestas = malloc((GInumeroArestas(g) + 1) * sizeof(int));
    int escolhidas = Gkruskal(g, pesos, arestas);
    float total = 0;

    printf("Arestas da AGM: ");
    for (int i = 0; i < escolhidas; i++) {
        printf("%sa%d", i == 0 ? "" : ",", arestas[i]);
        total += pesos[arestas[i]];
    }
    if (escolhidas == 0)
        printf("(nenhuma)");
    printf("\n");
    printf("Peso total: %.2f\n", total);

    /* uma árvore com nv vértices tem nv - 1 arestas */
    if (escolhidas < nv - 1)
        printf("Obs.: o grafo e desconexo, entao o resultado e uma "
               "floresta (uma arvore para cada componente).\n");

    free(arestas);
}

/* ============================================================
   BEL - Busca em largura
   ============================================================ */

/*
 * Usa a TAD Fila do primeiro trabalho. Como a fila guarda ponteiros,
 * colocamos nela o endereço de id[v], onde id[v] = v.
 */
void GbuscaLargura(Grafo g, int dirigido, int inicio) {
    int nv = GInumeroVertices(g);
    int *visitado = calloc(nv + 1, sizeof(int));
    int *id = malloc((nv + 1) * sizeof(int));
    for (int v = 1; v <= nv; v++)
        id[v] = v;

    Fila *fila = Fcria();

    visitado[inicio] = 1;
    Finsere(fila, &id[inicio]);
    printf("v%d", inicio);

    while (!Fvazia(fila)) {
        int u = *(int *)Fremove(fila);

        /* visita todos os vizinhos de u que ainda não foram vistos */
        for (int a = primeira(g, dirigido, u); a != 0;
             a = proxima(g, dirigido, u, a)) {
            int w = GVvizinho(g, a, u);
            if (!visitado[w]) {
                visitado[w] = 1;
                printf(",a%d,v%d", a, w);
                Finsere(fila, &id[w]);
            }
        }
    }
    printf("\n");

    Fdestroi(&fila);
    free(visitado);
    free(id);
}

/* ============================================================
   BEP - Busca em profundidade
   ============================================================ */

/* desce recursivamente pelo primeiro vizinho ainda não visitado */
static void profundidade(Grafo g, int dirigido, int u, int *visitado) {
    visitado[u] = 1;

    for (int a = primeira(g, dirigido, u); a != 0;
         a = proxima(g, dirigido, u, a)) {
        int w = GVvizinho(g, a, u);
        if (!visitado[w]) {
            printf(",a%d,v%d", a, w);
            profundidade(g, dirigido, w, visitado);
        }
    }
}

void GbuscaProfundidade(Grafo g, int dirigido, int inicio) {
    int *visitado = calloc(GInumeroVertices(g) + 1, sizeof(int));

    printf("v%d", inicio);
    profundidade(g, dirigido, inicio, visitado);
    printf("\n");

    free(visitado);
}

/* ============================================================
   CMC - Caminho mais curto
   ============================================================ */

/* usa o Dijkstra do caminho.c e imprime no formato v1,a3,v2,... */
void GcaminhoMaisCurto(Grafo g, float *pesos, int dirigido,
                       int inicio, int chegada) {
    int nv = GInumeroVertices(g);
    int *antVertice = malloc((nv + 1) * sizeof(int));
    int *antAresta = malloc((nv + 1) * sizeof(int));
    int *pilhaV = malloc((nv + 1) * sizeof(int));

    float distancia = Gdijkstra(g, pesos, dirigido, inicio, chegada,
                                antVertice, antAresta);

    if (distancia < 0) {
        printf("Nao existe caminho de v%d ate v%d.\n", inicio, chegada);
    } else {
        /* volta da chegada até o início guardando os vértices */
        int n = 0;
        for (int v = chegada; v != inicio; v = antVertice[v])
            pilhaV[n++] = v;

        /* imprime do início para a chegada */
        printf("Caminho: v%d", inicio);
        for (int i = n - 1; i >= 0; i--)
            printf(",a%d,v%d", antAresta[pilhaV[i]], pilhaV[i]);
        printf("\nDistancia percorrida: %.2f\n", distancia);
    }

    free(antVertice);
    free(antAresta);
    free(pilhaV);
}

/* ============================================================
   CC - Componentes conexos
   ============================================================ */

/*
 * Para cada vértice ainda sem componente, faz uma busca em largura
 * (ignorando a direção das arestas) e marca todo mundo que alcançar
 * com o mesmo número de componente.
 */
void GcomponentesConexos(Grafo g) {
    int nv = GInumeroVertices(g);
    int *comp = calloc(nv + 1, sizeof(int));   /* 0 = sem componente */
    int *id = malloc((nv + 1) * sizeof(int));
    for (int v = 1; v <= nv; v++)
        id[v] = v;

    Fila *fila = Fcria();
    int total = 0;

    for (int v = 1; v <= nv; v++) {
        if (comp[v] != 0)
            continue;

        total++;
        comp[v] = total;
        Finsere(fila, &id[v]);

        while (!Fvazia(fila)) {
            int u = *(int *)Fremove(fila);
            for (int a = GAprimaAresta(g, u); a != 0;
                 a = GAproxAresta(g, u, a)) {
                int w = GVvizinho(g, a, u);
                if (comp[w] == 0) {
                    comp[w] = total;
                    Finsere(fila, &id[w]);
                }
            }
        }
    }

    /* imprime cada componente com seus vértices em ordem crescente */
    for (int c = 1; c <= total; c++) {
        printf("%s{", c == 1 ? "" : ", ");
        int primeiro = 1;
        for (int v = 1; v <= nv; v++) {
            if (comp[v] == c) {
                printf("%s%d", primeiro ? "" : ",", v);
                primeiro = 0;
            }
        }
        printf("}");
    }
    printf("\nTotal de componentes: %d\n", total);

    Fdestroi(&fila);
    free(comp);
    free(id);
}
