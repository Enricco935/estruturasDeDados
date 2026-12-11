// TAD Grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

/*
 * Representação (seguindo o esquema passado em aula):
 *
 *   vertice: vetor com nvMax + 1 posições
 *     vertice[0].num   -> quantidade de vértices criados
 *     vertice[i].lista -> lista com os ids das arestas que incidem em i
 *
 *   aresta: vetor com naMax + 1 posições
 *     aresta[0].alfa   -> quantidade de arestas criadas
 *     aresta[i]        -> (alfa, omega) = (origem, destino) da aresta i
 *
 * Como a TAD não tem operação de remoção, os ids nunca ficam "buracos":
 * os vértices são sempre 1..nv e as arestas 1..na. Por isso não foi
 * preciso a lista de posições livres que aparece no esquema.
 */

/* nó da lista de arestas de um vértice */
typedef struct no {
    int aresta;
    struct no *prox;
} No;

typedef struct {
    int num;    /* só é usado na posição 0 */
    No *lista;  /* arestas incidentes, em ordem crescente de id */
} Vertice;

typedef struct {
    int alfa;
    int omega;
} Aresta;

struct grafo {
    int nvMax;
    int naMax;
    Vertice *vertice;
    Aresta *aresta;
};

/* atalhos para ler os contadores guardados na posição 0 */
#define NV(g) ((g)->vertice[0].num)
#define NA(g) ((g)->aresta[0].alfa)

/* ============================================================
   Funções auxiliares (só usadas aqui dentro)
   ============================================================ */

/* insere o id da aresta no fim da lista do vértice.
   Como os ids crescem, a lista já fica ordenada. */
static void insereNaLista(Grafo g, int v, int a) {
    No *novo = malloc(sizeof(No));
    novo->aresta = a;
    novo->prox = NULL;

    if (g->vertice[v].lista == NULL) {
        g->vertice[v].lista = novo;
    } else {
        No *p = g->vertice[v].lista;
        while (p->prox != NULL)
            p = p->prox;
        p->prox = novo;
    }
}

/* ============================================================
   Operações relacionadas ao grafo
   ============================================================ */

Grafo GGcriaGrafo(int v, int a) {
    if (v <= 0 || a <= 0)
        return NULL;

    Grafo g = malloc(sizeof(struct grafo));
    if (g == NULL)
        return NULL;

    g->nvMax = v;
    g->naMax = a;

    /* +1 porque a posição 0 é reservada para os contadores */
    g->vertice = calloc(v + 1, sizeof(Vertice));
    g->aresta = calloc(a + 1, sizeof(Aresta));

    if (g->vertice == NULL || g->aresta == NULL) {
        free(g->vertice);
        free(g->aresta);
        free(g);
        return NULL;
    }

    /* calloc já zera tudo: 0 vértices, 0 arestas e listas vazias */
    return g;
}

Grafo GGdestroiGrafo(Grafo g) {
    if (g == NULL)
        return NULL;

    /* libera a lista de cada vértice */
    for (int v = 1; v <= NV(g); v++) {
        No *p = g->vertice[v].lista;
        while (p != NULL) {
            No *prox = p->prox;
            free(p);
            p = prox;
        }
    }

    free(g->vertice);
    free(g->aresta);
    free(g);
    return NULL;
}

int GVcriaVertice(Grafo g) {
    if (NV(g) >= g->nvMax)
        return 0; /* não cabe mais nenhum vértice */

    NV(g)++;
    return NV(g); /* o id do novo vértice é a nova quantidade */
}

int GAcriaAresta(Grafo g, int v1, int v2) {
    if (NA(g) >= g->naMax)
        return 0;
    if (!GBexisteIdVertice(g, v1) || !GBexisteIdVertice(g, v2))
        return 0;

    /* arestas múltiplas e laços são permitidos */
    NA(g)++;
    int a = NA(g);
    g->aresta[a].alfa = v1;
    g->aresta[a].omega = v2;

    /* a aresta entra na lista dos dois extremos
       (se for laço, entra só uma vez) */
    insereNaLista(g, v1, a);
    if (v1 != v2)
        insereNaLista(g, v2, a);

    return a;
}

int GBexisteIdVertice(Grafo g, int v) {
    return v >= 1 && v <= NV(g);
}

int GBexisteIdAresta(Grafo g, int a) {
    return a >= 1 && a <= NA(g);
}

int GApegaArestaDir(Grafo g, int v1, int v2) {
    if (!GBexisteIdVertice(g, v1))
        return 0;

    /* procura nas arestas de v1 uma que saia de v1 e chegue em v2 */
    for (No *p = g->vertice[v1].lista; p != NULL; p = p->prox) {
        Aresta ar = g->aresta[p->aresta];
        if (ar.alfa == v1 && ar.omega == v2)
            return p->aresta;
    }
    return 0;
}

int GApegaAresta(Grafo g, int v1, int v2) {
    if (!GBexisteIdVertice(g, v1))
        return 0;

    /* aqui não importa a direção: basta o outro extremo ser v2 */
    for (No *p = g->vertice[v1].lista; p != NULL; p = p->prox) {
        if (GVvizinho(g, p->aresta, v1) == v2)
            return p->aresta;
    }
    return 0;
}

int GBexisteArestaDir(Grafo g, int v1, int v2) {
    return GApegaArestaDir(g, v1, v2) != 0;
}

int GBexisteAresta(Grafo g, int v1, int v2) {
    return GApegaAresta(g, v1, v2) != 0;
}

int GVprimeiroVertice(Grafo g) {
    return NV(g) > 0 ? 1 : 0;
}

int GVproximoVertice(Grafo g, int v1) {
    int v = (v1 < 1) ? 1 : v1 + 1;
    return v <= NV(g) ? v : 0;
}

int GAprimeiraAresta(Grafo g) {
    return NA(g) > 0 ? 1 : 0;
}

int GAproximaAresta(Grafo g, int a1) {
    int a = (a1 < 1) ? 1 : a1 + 1;
    return a <= NA(g) ? a : 0;
}

int GInumeroVertices(Grafo g) {
    return NV(g);
}

int GInumeroVerticesMax(Grafo g) {
    return g->nvMax;
}

int GInumeroArestas(Grafo g) {
    return NA(g);
}

int GInumeroArestasMax(Grafo g) {
    return g->naMax;
}

/*
 * Formato do arquivo:
 *   nv na
 *   v1 v2     <- uma linha por aresta
 */
Grafo GGcarregaGrafo(char *f) {
    FILE *arq = fopen(f, "r");
    if (arq == NULL)
        return NULL;

    int nv, na;
    if (fscanf(arq, "%d %d", &nv, &na) != 2 || nv <= 0 || na < 0) {
        fclose(arq);
        return NULL;
    }

    /* GGcriaGrafo não aceita 0 arestas, então reserva pelo menos 1 */
    Grafo g = GGcriaGrafo(nv, na > 0 ? na : 1);
    if (g == NULL) {
        fclose(arq);
        return NULL;
    }

    for (int i = 0; i < nv; i++)
        GVcriaVertice(g);

    for (int i = 0; i < na; i++) {
        int v1, v2;
        /* linha faltando ou vértice inexistente: arquivo inválido */
        if (fscanf(arq, "%d %d", &v1, &v2) != 2 ||
            GAcriaAresta(g, v1, v2) == 0) {
            fclose(arq);
            return GGdestroiGrafo(g);
        }
    }

    fclose(arq);
    return g;
}

int GBsalvaGrafo(Grafo g, char *f) {
    FILE *arq = fopen(f, "w");
    if (arq == NULL)
        return 0;

    fprintf(arq, "%d %d\n", NV(g), NA(g));
    for (int a = 1; a <= NA(g); a++)
        fprintf(arq, "%d %d\n", g->aresta[a].alfa, g->aresta[a].omega);

    return fclose(arq) == 0;
}

/* ============================================================
   Operações relacionadas aos vértices
   ============================================================ */

int GIpegaGrau(Grafo g, int v) {
    if (!GBexisteIdVertice(g, v))
        return 0;

    /* cada aresta conta 1; o laço conta 2 (sai e chega no vértice) */
    int grau = 0;
    for (No *p = g->vertice[v].lista; p != NULL; p = p->prox)
        grau += GBarestaLaco(g, p->aresta) ? 2 : 1;

    return grau;
}

/*
 * As funções de estrela percorrem a lista do vértice e devolvem a
 * primeira aresta com id maior que a1 que atenda ao critério:
 *   tipo 0 -> qualquer aresta (estrela)
 *   tipo 1 -> aresta que chega em v (estrela de entrada)
 *   tipo 2 -> aresta que sai de v (estrela de saída)
 */
static int proximaNaEstrela(Grafo g, int v, int a1, int tipo) {
    if (!GBexisteIdVertice(g, v))
        return 0;

    for (No *p = g->vertice[v].lista; p != NULL; p = p->prox) {
        int a = p->aresta;
        if (a <= a1)
            continue;
        if (tipo == 0)
            return a;
        if (tipo == 1 && g->aresta[a].omega == v)
            return a;
        if (tipo == 2 && g->aresta[a].alfa == v)
            return a;
    }
    return 0;
}

int GAprimaAresta(Grafo g, int v)          { return proximaNaEstrela(g, v, 0, 0); }
int GAproxAresta(Grafo g, int v, int a1)   { return proximaNaEstrela(g, v, a1, 0); }
int GAprimaEntrada(Grafo g, int v)         { return proximaNaEstrela(g, v, 0, 1); }
int GAproxEntrada(Grafo g, int v, int a1)  { return proximaNaEstrela(g, v, a1, 1); }
int GAprimaSaida(Grafo g, int v)           { return proximaNaEstrela(g, v, 0, 2); }
int GAproxSaida(Grafo g, int v, int a1)    { return proximaNaEstrela(g, v, a1, 2); }

/* ============================================================
   Operações relacionadas às arestas
   ============================================================ */

int GBarestaLaco(Grafo g, int a) {
    if (!GBexisteIdAresta(g, a))
        return 0;
    return g->aresta[a].alfa == g->aresta[a].omega;
}

int GValfa(Grafo g, int a) {
    return GBexisteIdAresta(g, a) ? g->aresta[a].alfa : 0;
}

int GVomega(Grafo g, int a) {
    return GBexisteIdAresta(g, a) ? g->aresta[a].omega : 0;
}

int GVvizinho(Grafo g, int a, int v1) {
    if (!GBexisteIdAresta(g, a))
        return 0;
    if (g->aresta[a].alfa == v1)
        return g->aresta[a].omega;
    if (g->aresta[a].omega == v1)
        return g->aresta[a].alfa;
    return 0; /* v1 não é extremo da aresta */
}
