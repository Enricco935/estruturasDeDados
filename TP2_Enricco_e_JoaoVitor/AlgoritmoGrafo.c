// Implementação de algoritmos em grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 19/10/2026

// Professor:
// Walace de Almeida Rodrigues

#include <float.h>
#include <stdio.h>
#include <stdlib.h>

#include "AlgoritmoGrafo.h"

/* =========================================================
   FUNÇÕES AUXILIARES
   ========================================================= */

int GImaiorIdVertice(Grafo *grafo) {
    int maior = 0;

    for (int v = GVprimeiroVertice(grafo); v != 0;
         v = GVproximoVertice(grafo, v)) {
        maior = v;
    }

    return maior;
}

int GImaiorIdAresta(Grafo *grafo) {
    int maior = 0;

    for (int a = GAprimeiraAresta(grafo); a != 0;
         a = GAproximaAresta(grafo, a)) {
        maior = a;
    }

    return maior;
}

/*
 * Vetores auxiliares são indexados pelo identificador do vértice.
 * Como vértices podem ter sido removidos, o tamanho é o maior id + 1
 * (e não a quantidade de vértices), evitando acesso fora do vetor.
 */
static int tamanhoPorVertice(Grafo *grafo) {
    return GImaiorIdVertice(grafo) + 1;
}

/* Primeira aresta que pode ser percorrida a partir de v. */
static int primeiraArestaPercorrivel(Grafo *grafo, int v) {
    return GehDirigido(grafo) ? GAprimaSaida(grafo, v)
                              : GAprimaAresta(grafo, v);
}

/* Próxima aresta de saída/incidência, conforme o tipo do grafo. */
static int proximaArestaPercorrivel(Grafo *grafo, int v, int aresta) {
    return GehDirigido(grafo) ? GAproxSaida(grafo, v, aresta)
                              : GAproxAresta(grafo, v, aresta);
}

/*
 * Vértice alcançado ao percorrer a aresta a partir de v.
 * Na estrela de saída, v é sempre o vértice de partida, então o
 * vizinho é o vértice de chegada; em grafos não dirigidos é o outro
 * extremo. Laços levam ao próprio v.
 */
static int destinoPercorrivel(Grafo *grafo, int v, int aresta) {
    return GVvizinho(grafo, v, aresta);
}

static int comparaInteiros(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* =========================================================
   BUSCA EM LARGURA
   ========================================================= */

/* Registra cada aresta usada para descobrir um vértice. */
void GbuscaLargura(Grafo *grafo, int inicio) {
    if (grafo == NULL || !GBexisteIdVertice(grafo, inicio)) {
        printf("  [erro] Vertice inicial invalido.\n");
        return;
    }

    int tamanho = tamanhoPorVertice(grafo);
    int *visitado = calloc((size_t)tamanho, sizeof(int));
    int *fila = malloc((size_t)tamanho * sizeof(int));

    if (visitado == NULL || fila == NULL) {
        printf("  [erro] Memoria insuficiente para a busca em largura.\n");
        free(visitado);
        free(fila);
        return;
    }

    int frente = 0;
    int fim = 0;

    visitado[inicio] = 1;
    fila[fim++] = inicio;

    printf("  Historico: v%d", inicio);

    while (frente < fim) {
        int atual = fila[frente++];

        for (int aresta = primeiraArestaPercorrivel(grafo, atual);
             aresta != 0;
             aresta = proximaArestaPercorrivel(grafo, atual, aresta)) {
            int destino = destinoPercorrivel(grafo, atual, aresta);

            if (destino > 0 && destino < tamanho && !visitado[destino]) {
                visitado[destino] = 1;
                fila[fim++] = destino;
                printf(",a%d,v%d", aresta, destino);
            }
        }
    }

    printf("\n  Vertices alcancados: %d de %d\n", fim,
           GInumeroVertices(grafo));

    free(visitado);
    free(fila);
}

/* =========================================================
   BUSCA EM PROFUNDIDADE
   ========================================================= */

/* DFS recursiva; imprime a aresta e o vértice no momento da descoberta. */
static int buscaProfundidadeRecursiva(Grafo *grafo, int atual,
                                      int *visitado, int tamanho) {
    int alcancados = 1;
    visitado[atual] = 1;

    for (int aresta = primeiraArestaPercorrivel(grafo, atual);
         aresta != 0;
         aresta = proximaArestaPercorrivel(grafo, atual, aresta)) {
        int destino = destinoPercorrivel(grafo, atual, aresta);

        if (destino > 0 && destino < tamanho && !visitado[destino]) {
            printf(",a%d,v%d", aresta, destino);
            alcancados += buscaProfundidadeRecursiva(grafo, destino,
                                                     visitado, tamanho);
        }
    }

    return alcancados;
}

void GbuscaProfundidade(Grafo *grafo, int inicio) {
    if (grafo == NULL || !GBexisteIdVertice(grafo, inicio)) {
        printf("  [erro] Vertice inicial invalido.\n");
        return;
    }

    int tamanho = tamanhoPorVertice(grafo);
    int *visitado = calloc((size_t)tamanho, sizeof(int));

    if (visitado == NULL) {
        printf("  [erro] Memoria insuficiente para a busca em profundidade.\n");
        return;
    }

    printf("  Historico: v%d", inicio);
    int alcancados = buscaProfundidadeRecursiva(grafo, inicio,
                                                visitado, tamanho);
    printf("\n  Vertices alcancados: %d de %d\n", alcancados,
           GInumeroVertices(grafo));

    free(visitado);
}

/* =========================================================
   CAMINHO MAIS CURTO (DIJKSTRA)
   ========================================================= */

/* Menor caminho por distância total; exige pesos não negativos. */
void GcaminhoMaisCurto(Grafo *grafo, const float *pesos,
                       int inicio, int chegada) {
    if (grafo == NULL || pesos == NULL ||
        !GBexisteIdVertice(grafo, inicio) ||
        !GBexisteIdVertice(grafo, chegada)) {
        printf("  [erro] Vertice de partida ou de chegada invalido.\n");
        return;
    }

    for (int aresta = GAprimeiraAresta(grafo); aresta != 0;
         aresta = GAproximaAresta(grafo, aresta)) {
        if (!(pesos[aresta] >= 0.0f)) {
            printf("  [erro] Peso invalido na aresta a%d "
                   "(use pesos nao negativos).\n", aresta);
            return;
        }
    }

    int tamanho = tamanhoPorVertice(grafo);
    double *distancia = malloc((size_t)tamanho * sizeof(double));
    int *verticeAnterior = malloc((size_t)tamanho * sizeof(int));
    int *arestaAnterior = malloc((size_t)tamanho * sizeof(int));
    int *visitado = calloc((size_t)tamanho, sizeof(int));
    int *caminho = malloc((size_t)tamanho * sizeof(int));

    if (distancia == NULL || verticeAnterior == NULL ||
        arestaAnterior == NULL || visitado == NULL || caminho == NULL) {
        printf("  [erro] Memoria insuficiente para o caminho mais curto.\n");
        free(distancia);
        free(verticeAnterior);
        free(arestaAnterior);
        free(visitado);
        free(caminho);
        return;
    }

    for (int v = 0; v < tamanho; ++v) {
        distancia[v] = DBL_MAX;
        verticeAnterior[v] = 0;
        arestaAnterior[v] = 0;
    }
    distancia[inicio] = 0.0;

    for (;;) {
        /* Escolhe o vértice não visitado de menor distância. */
        int atual = 0;
        for (int v = GVprimeiroVertice(grafo); v != 0;
             v = GVproximoVertice(grafo, v)) {
            if (!visitado[v] && distancia[v] < DBL_MAX &&
                (atual == 0 || distancia[v] < distancia[atual])) {
                atual = v;
            }
        }

        if (atual == 0 || atual == chegada) {
            break;
        }
        visitado[atual] = 1;

        /* Relaxa as arestas que saem do vértice atual. */
        for (int aresta = primeiraArestaPercorrivel(grafo, atual);
             aresta != 0;
             aresta = proximaArestaPercorrivel(grafo, atual, aresta)) {
            int destino = destinoPercorrivel(grafo, atual, aresta);

            if (destino <= 0 || destino >= tamanho || visitado[destino]) {
                continue;
            }

            double novaDistancia = distancia[atual] + pesos[aresta];
            if (novaDistancia < distancia[destino]) {
                distancia[destino] = novaDistancia;
                verticeAnterior[destino] = atual;
                arestaAnterior[destino] = aresta;
            }
        }
    }

    if (distancia[chegada] == DBL_MAX) {
        printf("  Caminho:   v%d\n", inicio);
        printf("  Nao existe caminho de v%d ate v%d.\n", inicio, chegada);
    } else {
        /* Reconstrói o caminho de trás para frente. */
        int quantidade = 0;
        for (int v = chegada; v != 0; v = verticeAnterior[v]) {
            caminho[quantidade++] = v;
            if (v == inicio) {
                break;
            }
        }

        printf("  Caminho:   v%d", caminho[quantidade - 1]);
        for (int i = quantidade - 2; i >= 0; --i) {
            printf(",a%d,v%d", arestaAnterior[caminho[i]], caminho[i]);
        }
        printf("\n  Distancia percorrida: %.2f\n", distancia[chegada]);
    }

    free(distancia);
    free(verticeAnterior);
    free(arestaAnterior);
    free(visitado);
    free(caminho);
}

/* =========================================================
   COMPONENTES CONEXOS
   ========================================================= */

/*
 * Encontra os componentes conexos por busca em largura na estrela de
 * cada vértice. Em grafo dirigido as arestas são consideradas nos dois
 * sentidos (componentes fracamente conexos).
 */
void GcomponentesConexos(Grafo *grafo) {
    if (grafo == NULL) {
        printf("  [erro] Grafo invalido.\n");
        return;
    }

    if (GInumeroVertices(grafo) == 0) {
        printf("  Conjuntos: (grafo sem vertices)\n");
        return;
    }

    int tamanho = tamanhoPorVertice(grafo);
    int *visitado = calloc((size_t)tamanho, sizeof(int));
    int *fila = malloc((size_t)tamanho * sizeof(int));

    if (visitado == NULL || fila == NULL) {
        printf("  [erro] Memoria insuficiente para os componentes conexos.\n");
        free(visitado);
        free(fila);
        return;
    }

    int quantidadeComponentes = 0;
    printf("  Conjuntos: ");

    for (int inicio = GVprimeiroVertice(grafo); inicio != 0;
         inicio = GVproximoVertice(grafo, inicio)) {
        if (visitado[inicio]) {
            continue;
        }

        int frente = 0;
        int fim = 0;
        fila[fim++] = inicio;
        visitado[inicio] = 1;

        while (frente < fim) {
            int atual = fila[frente++];

            for (int aresta = GAprimaAresta(grafo, atual); aresta != 0;
                 aresta = GAproxAresta(grafo, atual, aresta)) {
                int vizinho = GVvizinho(grafo, atual, aresta);

                if (vizinho > 0 && vizinho < tamanho && !visitado[vizinho]) {
                    visitado[vizinho] = 1;
                    fila[fim++] = vizinho;
                }
            }
        }

        /* A fila guarda exatamente os vértices do componente. */
        qsort(fila, (size_t)fim, sizeof(int), comparaInteiros);

        printf("%s{", quantidadeComponentes == 0 ? "" : ", ");
        for (int i = 0; i < fim; i++) {
            printf("%s%d", i == 0 ? "" : ",", fila[i]);
        }
        printf("}");
        quantidadeComponentes++;
    }

    printf("\n  Quantidade de componentes: %d\n", quantidadeComponentes);
    if (GehDirigido(grafo)) {
        printf("  (grafo dirigido: direcao das arestas ignorada, "
               "componentes fracamente conexos)\n");
    }

    free(visitado);
    free(fila);
}

/* =========================================================
   ÁRVORE GERADORA MÍNIMA (KRUSKAL)
   ========================================================= */

typedef struct {
    int id;
    int origem;
    int destino;
    float peso;
} ArestaPonderada;

/* Ordena por peso; em empate, pelo identificador (resultado estável). */
static int comparaArestas(const void *a, const void *b) {
    const ArestaPonderada *x = a;
    const ArestaPonderada *y = b;

    if (x->peso < y->peso) return -1;
    if (x->peso > y->peso) return 1;
    return (x->id > y->id) - (x->id < y->id);
}

/* Procura a raiz do conjunto, comprimindo o caminho. */
static int encontraRaiz(int *pai, int vertice) {
    while (pai[vertice] != vertice) {
        pai[vertice] = pai[pai[vertice]];
        vertice = pai[vertice];
    }
    return vertice;
}

void Gkruskal(Grafo *grafo, const float *pesos) {
    if (grafo == NULL || pesos == NULL) {
        printf("  [erro] Grafo ou vetor de pesos invalido.\n");
        return;
    }

    int quantidadeVertices = GInumeroVertices(grafo);
    int quantidadeArestas = GInumeroArestas(grafo);
    int tamanho = tamanhoPorVertice(grafo);

    ArestaPonderada *arestas =
        malloc((size_t)(quantidadeArestas > 0 ? quantidadeArestas : 1) *
               sizeof(ArestaPonderada));
    int *selecionadas =
        malloc((size_t)(quantidadeArestas > 0 ? quantidadeArestas : 1) *
               sizeof(int));
    int *pai = malloc((size_t)tamanho * sizeof(int));
    int *altura = calloc((size_t)tamanho, sizeof(int));

    if (arestas == NULL || selecionadas == NULL || pai == NULL ||
        altura == NULL) {
        printf("  [erro] Memoria insuficiente para Kruskal.\n");
        free(arestas);
        free(selecionadas);
        free(pai);
        free(altura);
        return;
    }

    for (int v = 0; v < tamanho; ++v) {
        pai[v] = v;
    }

    int quantidadeLida = 0;
    for (int id = GAprimeiraAresta(grafo); id != 0;
         id = GAproximaAresta(grafo, id)) {
        arestas[quantidadeLida].id = id;
        arestas[quantidadeLida].origem = GValfa(grafo, id);
        arestas[quantidadeLida].destino = GVomega(grafo, id);
        arestas[quantidadeLida].peso = pesos[id];
        ++quantidadeLida;
    }

    qsort(arestas, (size_t)quantidadeLida, sizeof(ArestaPonderada),
          comparaArestas);

    int quantidadeSelecionadas = 0;
    double pesoTotal = 0.0;

    for (int i = 0; i < quantidadeLida; ++i) {
        int raizOrigem = encontraRaiz(pai, arestas[i].origem);
        int raizDestino = encontraRaiz(pai, arestas[i].destino);

        /* Raízes diferentes: a aresta não forma ciclo (laços são ignorados). */
        if (raizOrigem == raizDestino) {
            continue;
        }

        if (altura[raizOrigem] < altura[raizDestino]) {
            pai[raizOrigem] = raizDestino;
        } else if (altura[raizOrigem] > altura[raizDestino]) {
            pai[raizDestino] = raizOrigem;
        } else {
            pai[raizDestino] = raizOrigem;
            ++altura[raizOrigem];
        }

        selecionadas[quantidadeSelecionadas++] = i;
        pesoTotal += arestas[i].peso;
    }

    printf("  Arestas da AGM: ");
    if (quantidadeSelecionadas == 0) {
        printf("(nenhuma)");
    }
    for (int i = 0; i < quantidadeSelecionadas; ++i) {
        printf("%sa%d", i == 0 ? "" : ",", arestas[selecionadas[i]].id);
    }
    printf("\n");

    for (int i = 0; i < quantidadeSelecionadas; ++i) {
        const ArestaPonderada *a = &arestas[selecionadas[i]];
        printf("    a%-4d {v%d,v%d}  peso %.2f\n",
               a->id, a->origem, a->destino, a->peso);
    }
    printf("  Peso total: %.2f\n", pesoTotal);

    int componentes = quantidadeVertices - quantidadeSelecionadas;
    if (componentes > 1) {
        printf("  (grafo desconexo: o resultado e uma floresta geradora "
               "minima com %d componentes)\n", componentes);
    }
    if (GehDirigido(grafo)) {
        printf("  (grafo dirigido: direcao das arestas ignorada)\n");
    }

    free(arestas);
    free(selecionadas);
    free(pai);
    free(altura);
}
