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
 * Funções usadas pelas tabelas .csv da BEL e da BEP.
 * O separador é "," porque o Excel/LibreOffice em português usa a
 * vírgula como separador decimal; assim o arquivo abre já em colunas.
 */

/* abre o .csv e escreve o cabeçalho. Retorna NULL se não conseguir */
static FILE *abreCsv(char *nome, char *cabecalho) {
    if (nome == NULL)
        return NULL;
    FILE *arq = fopen(nome, "w");
    if (arq == NULL)
        printf("Nao foi possivel salvar %s\n", nome);
    else
        fprintf(arq, "%s\n", cabecalho);
    return arq;
}

/* escreve as colunas "pai,aresta" de v ("-,-" para o vértice inicial) */
static void csvPaiAresta(FILE *arq, int *pai, int *aresta, int v) {
    if (pai[v] == 0)
        fprintf(arq, "-,-");
    else
        fprintf(arq, "v%d,a%d", pai[v], aresta[v]);
}

/* vértices que não foram visitados vão no fim da tabela */
static void csvNaoAlcancados(FILE *arq, int nv, int *visitado, int colunas) {
    for (int v = 1; v <= nv; v++) {
        if (visitado[v])
            continue;
        fprintf(arq, "-,v%d,nao alcancado", v);
        for (int c = 3; c < colunas; c++)
            fprintf(arq, ",-");
        fprintf(arq, "\n");
    }
}

static void fechaCsv(FILE *arq, char *nome) {
    if (arq == NULL)
        return;
    if (fclose(arq) == 0)
        printf("Tabela salva em %s\n", nome);
    else
        printf("Nao foi possivel salvar %s\n", nome);
}

/* ============================================================
   BEL - Busca em largura
   ============================================================ */

/*
 * Usa a TAD Fila do primeiro trabalho. Como a fila guarda ponteiros,
 * colocamos nela o endereço de id[v], onde id[v] = v.
 *
 * Para a tabela guardamos também:
 *   ordem[]  = vértices na ordem em que foram descobertos
 *   fimFila[i] = quantos vértices já tinham sido descobertos depois
 *                de processar ordem[i]
 * Como a fila sai na mesma ordem em que entra, depois de processar
 * ordem[i] a fila contém exatamente ordem[i+1] ... ordem[fimFila[i]-1].
 */
void GbuscaLarguraCsv(Grafo g, int dirigido, int inicio, char *arquivoCsv) {
    int nv = GInumeroVertices(g);
    int *visitado = calloc(nv + 1, sizeof(int));
    int *id = malloc((nv + 1) * sizeof(int));
    int *pai = calloc(nv + 1, sizeof(int));
    int *aresta = calloc(nv + 1, sizeof(int));
    int *nivel = calloc(nv + 1, sizeof(int));
    int *ordem = malloc((nv + 1) * sizeof(int));
    int *fimFila = malloc((nv + 1) * sizeof(int));
    for (int v = 1; v <= nv; v++)
        id[v] = v;

    Fila *fila = Fcria();
    int descobertos = 0;   /* quantos já entraram na fila */
    int processados = 0;   /* quantos já saíram da fila */

    visitado[inicio] = 1;
    ordem[descobertos++] = inicio;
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
                pai[w] = u;
                aresta[w] = a;
                nivel[w] = nivel[u] + 1;
                ordem[descobertos++] = w;
                printf(",a%d,v%d", a, w);
                Finsere(fila, &id[w]);
            }
        }
        fimFila[processados++] = descobertos;
    }
    printf("\n");

    /* tabela: uma linha por vértice, na ordem de visita */
    FILE *arq = abreCsv(arquivoCsv, "ordem,vertice,pai,aresta,nivel,fila");
    if (arq != NULL) {
        for (int i = 0; i < descobertos; i++) {
            int v = ordem[i];
            fprintf(arq, "%d,v%d,", i + 1, v);
            csvPaiAresta(arq, pai, aresta, v);
            fprintf(arq, ",%d,", nivel[v]);

            if (fimFila[i] == i + 1)
                fprintf(arq, "vazia");
            for (int j = i + 1; j < fimFila[i]; j++)
                fprintf(arq, "%sv%d", j == i + 1 ? "" : " ", ordem[j]);
            fprintf(arq, "\n");
        }
        csvNaoAlcancados(arq, nv, visitado, 6);
        fechaCsv(arq, arquivoCsv);
    }

    Fdestroi(&fila);
    free(visitado);
    free(id);
    free(pai);
    free(aresta);
    free(nivel);
    free(ordem);
    free(fimFila);
}

void GbuscaLargura(Grafo g, int dirigido, int inicio) {
    GbuscaLarguraCsv(g, dirigido, inicio, NULL);
}

/* ============================================================
   BEP - Busca em profundidade
   ============================================================ */

/* o que a busca vai anotando sobre cada vértice (para a tabela) */
typedef struct {
    int *visitado;
    int *pai, *aresta;
    int *descoberta, *termino;
    int *ordem;      /* vértices na ordem de visita */
    int visitados;   /* quantos já estão em ordem[] */
    int tempo;       /* relógio: aumenta 1 a cada descoberta/término */
} Busca;

/* desce recursivamente pelo primeiro vizinho ainda não visitado */
static void profundidade(Grafo g, int dirigido, int u, Busca *b) {
    b->visitado[u] = 1;
    b->descoberta[u] = ++b->tempo;
    b->ordem[b->visitados++] = u;

    for (int a = primeira(g, dirigido, u); a != 0;
         a = proxima(g, dirigido, u, a)) {
        int w = GVvizinho(g, a, u);
        if (!b->visitado[w]) {
            b->pai[w] = u;
            b->aresta[w] = a;
            printf(",a%d,v%d", a, w);
            profundidade(g, dirigido, w, b);
        }
    }

    /* terminou de explorar tudo o que dá para alcançar a partir de u */
    b->termino[u] = ++b->tempo;
}

void GbuscaProfundidadeCsv(Grafo g, int dirigido, int inicio,
                           char *arquivoCsv) {
    int nv = GInumeroVertices(g);
    Busca b;
    b.visitado = calloc(nv + 1, sizeof(int));
    b.pai = calloc(nv + 1, sizeof(int));
    b.aresta = calloc(nv + 1, sizeof(int));
    b.descoberta = calloc(nv + 1, sizeof(int));
    b.termino = calloc(nv + 1, sizeof(int));
    b.ordem = malloc((nv + 1) * sizeof(int));
    b.visitados = 0;
    b.tempo = 0;

    printf("v%d", inicio);
    profundidade(g, dirigido, inicio, &b);
    printf("\n");

    /* tabela: uma linha por vértice, na ordem de visita */
    FILE *arq = abreCsv(arquivoCsv,
                        "ordem,vertice,pai,aresta,descoberta,termino");
    if (arq != NULL) {
        for (int i = 0; i < b.visitados; i++) {
            int v = b.ordem[i];
            fprintf(arq, "%d,v%d,", i + 1, v);
            csvPaiAresta(arq, b.pai, b.aresta, v);
            fprintf(arq, ",%d,%d\n", b.descoberta[v], b.termino[v]);
        }
        csvNaoAlcancados(arq, nv, b.visitado, 6);
        fechaCsv(arq, arquivoCsv);
    }

    free(b.visitado);
    free(b.pai);
    free(b.aresta);
    free(b.descoberta);
    free(b.termino);
    free(b.ordem);
}

void GbuscaProfundidade(Grafo g, int dirigido, int inicio) {
    GbuscaProfundidadeCsv(g, dirigido, inicio, NULL);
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
