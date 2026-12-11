// Opções do menu que trabalham com o grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "menu_grafo.h"
#include "entrada.h"
#include "imagem.h"
#include "grafo.h"
#include "caminho.h"
#include "algoritmos.h"

/* Grafo que está carregado no momento e as informações dele.
   São static: só as funções deste arquivo mexem nelas. */
static Grafo grafo = NULL;
static int dirigido = 0;      /* 1 = dirigido, 0 = não dirigido */
static float *pesos = NULL;   /* pesos[a] = peso da aresta a */

int temGrafo(void) {
    return grafo != NULL;
}

void mostraResumoGrafo(void) {
    if (grafo == NULL)
        printf("Grafo atual: nenhum\n");
    else
        printf("Grafo atual: %s, %d vertices, %d arestas\n",
               dirigido ? "dirigido" : "nao dirigido",
               GInumeroVertices(grafo), GInumeroArestas(grafo));
}

void liberaGrafo(void) {
    grafo = GGdestroiGrafo(grafo);
    free(pesos);
    pesos = NULL;
}

/* ============================================================
   Carregar, digitar, mostrar e salvar
   ============================================================ */

/* troca o grafo atual por um novo, com todos os pesos iguais a 1 */
static void trocaGrafo(Grafo novo, int ehDirigido) {
    grafo = GGdestroiGrafo(grafo);
    free(pesos);

    grafo = novo;
    dirigido = ehDirigido;

    /* reserva espaço para todas as arestas que o grafo pode ter */
    int na = GInumeroArestasMax(grafo);
    pesos = malloc((na + 1) * sizeof(float));
    pesos[0] = 0;               /* posição 0 não é usada */
    for (int a = 1; a <= na; a++)
        pesos[a] = 1;
}

void carregaGrafo(void) {
    char nome[256];
    printf("Formato: na 1a linha \"vertices arestas\" e depois uma aresta\n");
    printf("por linha \"v1 v2\". Exemplos na pasta grafos/.\n");
    leTexto("Arquivo: ", nome);

    Grafo novo = GGcarregaGrafo(nome);
    if (novo == NULL) {
        printf("Nao foi possivel carregar o arquivo.\n");
        return;
    }

    trocaGrafo(novo, leSimNao("O grafo e dirigido? (s/n): "));
    printf("Grafo carregado: %d vertices e %d arestas (pesos = 1).\n",
           GInumeroVertices(grafo), GInumeroArestas(grafo));
}

void digitaGrafo(void) {
    int nv = leInteiro("Quantidade de vertices: ");
    int na = leInteiro("Quantidade de arestas: ");
    if (nv <= 0 || na < 0) {
        printf("Quantidade invalida.\n");
        return;
    }

    Grafo novo = GGcriaGrafo(nv, na > 0 ? na : 1);
    for (int i = 0; i < nv; i++)
        GVcriaVertice(novo);

    trocaGrafo(novo, leSimNao("O grafo e dirigido? (s/n): "));

    printf("Digite cada aresta (vertices de 1 a %d).\n", nv);
    for (int i = 1; i <= na; i++) {
        printf("Aresta a%d\n", i);
        int v1 = leVertice(grafo, "  vertice de partida: ");
        int v2 = leVertice(grafo, "  vertice de chegada: ");
        GAcriaAresta(grafo, v1, v2);
        pesos[i] = lePeso("  peso: ");
    }
}

/* imprime os ids de uma estrela, ex.: {5,7} */
static void imprimeEstrela(int v, int tipo) {
    int a;
    int primeiro = 1;

    printf("{");
    if (tipo == 0)      a = GAprimaAresta(grafo, v);
    else if (tipo == 1) a = GAprimaEntrada(grafo, v);
    else                a = GAprimaSaida(grafo, v);

    while (a != 0) {
        printf("%s%d", primeiro ? "" : ",", a);
        primeiro = 0;

        if (tipo == 0)      a = GAproxAresta(grafo, v, a);
        else if (tipo == 1) a = GAproxEntrada(grafo, v, a);
        else                a = GAproxSaida(grafo, v, a);
    }
    printf("}");
}

void mostraGrafo(void) {
    printf("Grafo %s com %d vertices e %d arestas\n",
           dirigido ? "dirigido" : "nao dirigido",
           GInumeroVertices(grafo), GInumeroArestas(grafo));

    printf("\nArestas:\n");
    for (int a = GAprimeiraAresta(grafo); a != 0;
         a = GAproximaAresta(grafo, a)) {
        printf("  a%d: %d %s %d   peso %.2f%s\n", a,
               GValfa(grafo, a), dirigido ? "->" : "--", GVomega(grafo, a),
               pesos[a], GBarestaLaco(grafo, a) ? "   (laco)" : "");
    }

    printf("\nVertices:\n");
    for (int v = GVprimeiroVertice(grafo); v != 0;
         v = GVproximoVertice(grafo, v)) {
        printf("  v%d: grau %d   ", v, GIpegaGrau(grafo, v));
        if (dirigido) {
            printf("entrada ");
            imprimeEstrela(v, 1);
            printf("   saida ");
            imprimeEstrela(v, 2);
        } else {
            printf("estrela ");
            imprimeEstrela(v, 0);
        }
        printf("\n");
    }
}

void definePesos(void) {
    printf("1 - Todas as arestas com peso 1\n");
    printf("2 - Digitar o peso de cada aresta\n");
    printf("3 - Ler de um arquivo (um peso por linha, na ordem das arestas)\n");
    int op = leInteiro("Opcao: ");

    if (op == 1) {
        for (int a = 1; a <= GInumeroArestas(grafo); a++)
            pesos[a] = 1;
    } else if (op == 2) {
        for (int a = 1; a <= GInumeroArestas(grafo); a++) {
            printf("a%d (%d %s %d) ", a, GValfa(grafo, a),
                   dirigido ? "->" : "--", GVomega(grafo, a));
            pesos[a] = lePeso("peso: ");
        }
    } else if (op == 3) {
        char nome[256];
        leTexto("Arquivo: ", nome);
        FILE *arq = fopen(nome, "r");
        if (arq == NULL) {
            printf("Nao foi possivel abrir o arquivo.\n");
            return;
        }
        for (int a = 1; a <= GInumeroArestas(grafo); a++) {
            if (fscanf(arq, "%f", &pesos[a]) != 1) {
                printf("Faltou o peso da aresta a%d; ela ficou com 1.\n", a);
                pesos[a] = 1;
            }
        }
        fclose(arq);
    }
}

void salvaGrafo(void) {
    char nome[256];
    leTexto("Nome do arquivo: ", nome);
    if (GBsalvaGrafo(grafo, nome))
        printf("Grafo salvo em %s\n", nome);
    else
        printf("Nao foi possivel salvar.\n");
}

void salvaImagemGrafo(void) {
    salvaImagem(grafo, dirigido, pesos);
}

/* ============================================================
   Algoritmos
   ============================================================ */

/* tarefa do TP da TAD: o Gcaminho sempre considera o grafo dirigido */
/* salva o .dot com as arestas marcadas em destaque[] e avisa o usuário */
static void salvaDotResultado(int *destaque, char *nome) {
    if (salvaDotDestaque(grafo, dirigido, pesos, destaque, nome))
        printf("Arquivo %s salvo (resultado em vermelho).\n", nome);
    else
        printf("Nao foi possivel salvar %s\n", nome);
}

/* vetor de |A| + 1 posições, todas 0 (nenhuma aresta destacada) */
static int *criaDestaque(void) {
    return calloc(GInumeroArestasMax(grafo) + 1, sizeof(int));
}

void opcaoGcaminho(void) {
    int a = leVertice(grafo, "Vertice de partida: ");
    int b = leVertice(grafo, "Vertice de chegada: ");
    Gcaminho(grafo, pesos, a, b);

    /* refaz o Dijkstra (dirigido, como no Gcaminho) para saber
       quais arestas fazem parte do caminho e salva o .dot */
    int nv = GInumeroVertices(grafo);
    int *antVertice = malloc((nv + 1) * sizeof(int));
    int *antAresta = malloc((nv + 1) * sizeof(int));
    int *destaque = criaDestaque();

    if (Gdijkstra(grafo, pesos, 1, a, b, antVertice, antAresta) >= 0)
        for (int v = b; v != a; v = antVertice[v])
            destaque[antAresta[v]] = 1;

    char nome[64];
    snprintf(nome, sizeof(nome), "caminho_%d_%d.dot", a, b);
    salvaDotResultado(destaque, nome);

    free(antVertice);
    free(antAresta);
    free(destaque);
}

void opcaoAGM(void) {
    GarvoreGeradoraMinima(grafo, pesos);

    /* marca as arestas da AGM e salva o .dot */
    int *arestas = malloc((GInumeroArestas(grafo) + 1) * sizeof(int));
    int *destaque = criaDestaque();
    int n = Gkruskal(grafo, pesos, arestas);
    for (int i = 0; i < n; i++)
        destaque[arestas[i]] = 1;

    salvaDotResultado(destaque, "agm.dot");

    free(arestas);
    free(destaque);
}

/* a BEL e a BEP salvam a tabela automaticamente em bel_vX.csv / bep_vX.csv */
void opcaoBEL(void) {
    int v = leVertice(grafo, "Vertice de partida: ");
    char nome[64];
    snprintf(nome, sizeof(nome), "bel_v%d.csv", v);
    GbuscaLarguraCsv(grafo, dirigido, v, nome);
}

void opcaoBEP(void) {
    int v = leVertice(grafo, "Vertice de partida: ");
    char nome[64];
    snprintf(nome, sizeof(nome), "bep_v%d.csv", v);
    GbuscaProfundidadeCsv(grafo, dirigido, v, nome);
}

void opcaoCMC(void) {
    int a = leVertice(grafo, "Vertice de partida: ");
    int b = leVertice(grafo, "Vertice de chegada: ");
    GcaminhoMaisCurto(grafo, pesos, dirigido, a, b);
}

void opcaoCC(void) {
    GcomponentesConexos(grafo);
}
