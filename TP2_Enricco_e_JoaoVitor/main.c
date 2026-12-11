// Implementação de algoritmos em grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 19/10/2026

// Professor:
// Walace de Almeida Rodrigues

/*
 * Programa principal do TP de algoritmos.
 *
 * Uso:
 *   ./main                      menu interativo
 *   ./main grafo.txt            carrega o arquivo e pergunta o tipo
 *   ./main grafo.txt d          carrega como grafo dirigido
 *   ./main grafo.txt n          carrega como grafo nao dirigido
 *
 * Formato do arquivo do grafo (enunciado): primeira linha com o numero
 * de vertices e de arestas; depois uma aresta por linha ("v1 v2").
 * Formato do arquivo de pesos: um peso por linha, na ordem das arestas.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AlgoritmoGrafo.h"
#include "Grafo.h"
#include "Terminal.h"

/* Espaço extra reservado para incluir vértices/arestas pelo menu. */
#define RESERVA_MANIPULACAO 10
#define TAM_NOME 256

/* Estado do programa: o grafo atual e o vetor de pesos das arestas. */
typedef struct {
    Grafo *grafo;
    float *pesos;        /* pesos[a] = peso da aresta a; pesos[0] sem uso */
    int tamanhoPesos;
    char origem[TAM_NOME];
} Sessao;

/* =========================================================
   PESOS
   ========================================================= */

/*
 * Garante que o vetor de pesos cubra todos os identificadores de
 * aresta existentes. Arestas novas recebem peso 1.
 */
static int garantePesos(Sessao *s) {
    int necessario = GImaiorIdAresta(s->grafo) + 1;

    if (necessario <= s->tamanhoPesos) {
        return 1;
    }

    float *novo = realloc(s->pesos, (size_t)necessario * sizeof(float));
    if (novo == NULL) {
        return 0;
    }

    for (int i = s->tamanhoPesos; i < necessario; i++) {
        novo[i] = (i == 0) ? 0.0f : 1.0f;
    }
    s->pesos = novo;
    s->tamanhoPesos = necessario;
    return 1;
}

static void pesosUnitarios(Sessao *s) {
    for (int i = 1; i < s->tamanhoPesos; i++) {
        s->pesos[i] = 1.0f;
    }
}

static int pesosTodosUnitarios(Sessao *s) {
    for (int a = GAprimeiraAresta(s->grafo); a != 0;
         a = GAproximaAresta(s->grafo, a)) {
        if (s->pesos[a] != 1.0f) {
            return 0;
        }
    }
    return 1;
}

static void descreveAresta(Grafo *grafo, int a, char *buffer, size_t tam) {
    snprintf(buffer, tam, "a%d (v%d %s v%d)", a, GValfa(grafo, a),
             GehDirigido(grafo) ? "->" : "--", GVomega(grafo, a));
}

static int digitaPesos(Sessao *s) {
    char pergunta[96];

    Tinfo("Informe o peso (>= 0) de cada aresta:");
    for (int a = GAprimeiraAresta(s->grafo); a != 0;
         a = GAproximaAresta(s->grafo, a)) {
        char aresta[64];
        descreveAresta(s->grafo, a, aresta, sizeof aresta);
        snprintf(pergunta, sizeof pergunta, "Peso de %s: ", aresta);
        if (!TleReal(pergunta, 0.0f, 1e9f, &s->pesos[a])) {
            return 0;
        }
    }
    return 1;
}

static void carregaPesosDeArquivo(Sessao *s) {
    char nome[TAM_NOME];
    if (!TleTexto("Arquivo de pesos: ", nome, sizeof nome)) {
        return;
    }

    FILE *arquivo = fopen(nome, "r");
    if (arquivo == NULL) {
        Terro("Nao foi possivel abrir o arquivo de pesos.");
        return;
    }

    /* Lê tudo antes de alterar, para não deixar pesos pela metade. */
    float *lidos = malloc((size_t)s->tamanhoPesos * sizeof(float));
    if (lidos == NULL) {
        fclose(arquivo);
        Terro("Memoria insuficiente.");
        return;
    }

    int ok = 1;
    for (int a = GAprimeiraAresta(s->grafo); a != 0 && ok;
         a = GAproximaAresta(s->grafo, a)) {
        if (fscanf(arquivo, "%f", &lidos[a]) != 1 || !(lidos[a] >= 0.0f)) {
            printf("  [erro] Peso ausente ou invalido para a aresta a%d.\n", a);
            ok = 0;
        }
    }
    fclose(arquivo);

    if (ok) {
        for (int a = GAprimeiraAresta(s->grafo); a != 0;
             a = GAproximaAresta(s->grafo, a)) {
            s->pesos[a] = lidos[a];
        }
        Tok("Pesos carregados.");
    }
    free(lidos);
}

static void menuPesos(Sessao *s) {
    if (s->grafo == NULL) {
        Terro("Carregue ou digite um grafo primeiro.");
        return;
    }
    if (GInumeroArestas(s->grafo) == 0) {
        Terro("O grafo nao tem arestas.");
        return;
    }
    if (!garantePesos(s)) {
        Terro("Memoria insuficiente.");
        return;
    }

    Tsecao("Pesos das arestas");
    Titem(1, "Todas as arestas com peso 1");
    Titem(2, "Digitar o peso de cada aresta");
    Titem(3, "Ler pesos de arquivo (um por linha, na ordem das arestas)");
    Titem(0, "Voltar");

    int opcao;
    if (!TleInteiro("Opcao: ", 0, 3, &opcao)) {
        return;
    }

    if (opcao == 1) {
        pesosUnitarios(s);
        Tok("Todas as arestas agora tem peso 1.");
    } else if (opcao == 2) {
        if (digitaPesos(s)) {
            Tok("Pesos atualizados.");
        }
    } else if (opcao == 3) {
        carregaPesosDeArquivo(s);
    }
}

/* =========================================================
   EXIBIÇÃO
   ========================================================= */

static void resumoGrafo(Sessao *s) {
    if (s->grafo == NULL) {
        Tinfo("Grafo atual: (nenhum) - use a opcao 1 ou 2 para comecar");
        return;
    }

    printf("  Grafo atual: %s | %s | %d vertice(s) | %d aresta(s) | "
           "pesos: %s\n",
           s->origem,
           GehDirigido(s->grafo) ? "dirigido" : "nao dirigido",
           GInumeroVertices(s->grafo), GInumeroArestas(s->grafo),
           pesosTodosUnitarios(s) ? "todos 1" : "personalizados");
}

static void mostraGrafo(Sessao *s) {
    Grafo *g = s->grafo;

    Tsecao("Grafo atual");
    printf("  Tipo: %s   Vertices: %d (max %d)   Arestas: %d (max %d)\n",
           GehDirigido(g) ? "dirigido" : "nao dirigido",
           GInumeroVertices(g), GInumeroVerticesMax(g),
           GInumeroArestas(g), GInumeroArestasMax(g));

    printf("\n  Vertices (grau):\n   ");
    int coluna = 0;
    for (int v = GVprimeiroVertice(g); v != 0; v = GVproximoVertice(g, v)) {
        printf(" v%d(%d)", v, GIpegaGrau(g, v));
        if (++coluna % 8 == 0) {
            printf("\n   ");
        }
    }
    if (coluna == 0) {
        printf(" (nenhum)");
    }
    printf("\n\n  Arestas:\n");

    if (GInumeroArestas(g) == 0) {
        Tinfo("  (nenhuma)");
    }
    for (int a = GAprimeiraAresta(g); a != 0; a = GAproximaAresta(g, a)) {
        printf("    a%-4d v%-4d %s v%-4d peso %.2f%s\n", a, GValfa(g, a),
               GehDirigido(g) ? "->" : "--", GVomega(g, a), s->pesos[a],
               GBarestaLaco(g, a) ? "  (laco)" : "");
    }
}

/* =========================================================
   CRIAÇÃO E CARGA DO GRAFO
   ========================================================= */

/* Copia o grafo para outro com espaço extra para manipulação. */
static Grafo *copiaComReserva(Grafo *original) {
    int qtdV = GInumeroVertices(original);
    int qtdA = GInumeroArestas(original);

    if (qtdV > INT_MAX - RESERVA_MANIPULACAO ||
        qtdA > INT_MAX - RESERVA_MANIPULACAO) {
        return NULL;
    }

    Grafo *copia = GGcriaGrafoTipo(qtdV + RESERVA_MANIPULACAO,
                                   qtdA + RESERVA_MANIPULACAO,
                                   GehDirigido(original));
    if (copia == NULL) {
        return NULL;
    }

    /* Ids são sequenciais em um grafo recém-carregado: 1..|V| e 1..|A|. */
    for (int v = GVprimeiroVertice(original); v != 0;
         v = GVproximoVertice(original, v)) {
        if (GVcriaVertice(copia) == NULL || !GBexisteIdVertice(copia, v)) {
            GGdestroiGrafo(copia);
            return NULL;
        }
    }

    for (int a = GAprimeiraAresta(original); a != 0;
         a = GAproximaAresta(original, a)) {
        if (GAcriaAresta(copia, GValfa(original, a),
                         GVomega(original, a)) == NULL) {
            GGdestroiGrafo(copia);
            return NULL;
        }
    }

    return copia;
}

/* Substitui o grafo da sessão; os pesos voltam a ser todos 1. */
static int instalaGrafo(Sessao *s, Grafo *novo, const char *origem) {
    GGdestroiGrafo(s->grafo);
    free(s->pesos);
    s->grafo = novo;
    s->pesos = NULL;
    s->tamanhoPesos = 0;
    snprintf(s->origem, sizeof s->origem, "%s", origem);

    if (!garantePesos(s)) {
        Terro("Memoria insuficiente para os pesos.");
        return 0;
    }
    return 1;
}

/* dirigido: 1, 0, ou -1 para perguntar ao usuário. */
static void carregaArquivo(Sessao *s, const char *nome, int dirigido) {
    if (dirigido < 0) {
        dirigido = TleSimNao("As arestas sao dirigidas? (s/n): ");
        if (dirigido < 0) {
            return;
        }
    }

    Grafo *carregado = GGcarregaGrafoTipo((char *)nome, dirigido);
    if (carregado == NULL) {
        printf("  [erro] Nao foi possivel carregar '%s' "
               "(arquivo inexistente ou fora do formato).\n", nome);
        return;
    }

    Grafo *grafo = copiaComReserva(carregado);
    GGdestroiGrafo(carregado);
    if (grafo == NULL) {
        Terro("Nao foi possivel preparar o grafo.");
        return;
    }

    if (instalaGrafo(s, grafo, nome)) {
        printf("  [ok] '%s' carregado como grafo %s. "
               "Pesos iniciais: todos 1.\n",
               nome, dirigido ? "dirigido" : "nao dirigido");
    }
}

static void menuCarregaArquivo(Sessao *s) {
    char nome[TAM_NOME];

    Tsecao("Carregar grafo de arquivo");
    Tinfo("Formato: 1a linha \"<vertices> <arestas>\"; depois \"v1 v2\" "
          "por aresta.");
    Tinfo("Os vertices sao numerados a partir de 1.");
    if (!TleTexto("Arquivo (ex.: grafo_exemplo.txt): ", nome, sizeof nome)) {
        return;
    }
    carregaArquivo(s, nome, -1);
}

static void menuDigitaGrafo(Sessao *s) {
    int qtdV;
    int qtdA;

    Tsecao("Digitar grafo");
    if (!TleInteiro("Quantidade de vertices: ", 1,
                    INT_MAX - RESERVA_MANIPULACAO, &qtdV) ||
        !TleInteiro("Quantidade de arestas: ", 0,
                    INT_MAX - RESERVA_MANIPULACAO, &qtdA)) {
        return;
    }

    int dirigido = TleSimNao("As arestas sao dirigidas? (s/n): ");
    if (dirigido < 0) {
        return;
    }

    int comPesos = 0;
    if (qtdA > 0) {
        comPesos = TleSimNao("Informar o peso de cada aresta? (s/n): ");
        if (comPesos < 0) {
            return;
        }
    }

    Grafo *grafo = GGcriaGrafoTipo(qtdV + RESERVA_MANIPULACAO,
                                   qtdA + RESERVA_MANIPULACAO, dirigido);
    float *pesos = malloc((size_t)(qtdA + 1) * sizeof(float));
    if (grafo == NULL || pesos == NULL) {
        Terro("Memoria insuficiente.");
        GGdestroiGrafo(grafo);
        free(pesos);
        return;
    }

    for (int i = 0; i < qtdV; i++) {
        GVcriaVertice(grafo);
    }
    printf("  Vertices criados: v1 a v%d.\n", qtdV);

    for (int i = 1; i <= qtdA; i++) {
        int origem;
        int destino;
        char pergunta[64];

        printf("  Aresta a%d\n", i);
        snprintf(pergunta, sizeof pergunta, "  %s (1-%d): ",
                 dirigido ? "Partida" : "Vertice 1", qtdV);
        if (!TleInteiro(pergunta, 1, qtdV, &origem)) {
            GGdestroiGrafo(grafo);
            free(pesos);
            return;
        }
        snprintf(pergunta, sizeof pergunta, "  %s (1-%d): ",
                 dirigido ? "Chegada" : "Vertice 2", qtdV);
        if (!TleInteiro(pergunta, 1, qtdV, &destino)) {
            GGdestroiGrafo(grafo);
            free(pesos);
            return;
        }
        pesos[i] = 1.0f;
        if (comPesos && !TleReal("  Peso: ", 0.0f, 1e9f, &pesos[i])) {
            GGdestroiGrafo(grafo);
            free(pesos);
            return;
        }
        GAcriaAresta(grafo, origem, destino);
    }

    if (instalaGrafo(s, grafo, "digitado")) {
        for (int a = 1; a <= qtdA; a++) {
            s->pesos[a] = pesos[a];
        }
        Tok("Grafo criado.");
        mostraGrafo(s);
    }
    free(pesos);
}

/* =========================================================
   MANIPULAÇÃO DO GRAFO PELA TAD
   ========================================================= */

static int leVertice(Grafo *g, const char *pergunta, int *v) {
    int maior = GImaiorIdVertice(g);
    if (maior == 0) {
        Terro("O grafo nao tem vertices.");
        return 0;
    }
    if (!TleInteiro(pergunta, 1, maior, v)) {
        return 0;
    }
    if (!GBexisteIdVertice(g, *v)) {
        printf("  [erro] O vertice v%d nao existe.\n", *v);
        return 0;
    }
    return 1;
}

static void menuManipulacao(Sessao *s) {
    Grafo *g = s->grafo;

    for (;;) {
        Tsecao("Manipular grafo");
        resumoGrafo(s);
        Titem(1, "Incluir vertice");
        Titem(2, "Incluir aresta");
        Titem(3, "Remover aresta");
        Titem(4, "Remover vertice (e suas arestas)");
        Titem(5, "Salvar grafo em arquivo texto");
        Titem(6, "Salvar grafo em arquivo .dot (Graphviz)");
        Titem(0, "Voltar");

        int opcao;
        if (!TleInteiro("Opcao: ", 0, 6, &opcao) || opcao == 0) {
            return;
        }

        if (opcao == 1) {
            if (GVcriaVertice(g) == NULL) {
                Terro("Capacidade maxima de vertices atingida.");
            } else {
                printf("  [ok] Vertice v%d incluido.\n", GImaiorIdVertice(g));
            }
        } else if (opcao == 2) {
            int v1;
            int v2;
            float peso;
            if (!leVertice(g, GehDirigido(g) ? "Partida: " : "Vertice 1: ",
                           &v1) ||
                !leVertice(g, GehDirigido(g) ? "Chegada: " : "Vertice 2: ",
                           &v2) ||
                !TleReal("Peso: ", 0.0f, 1e9f, &peso)) {
                continue;
            }
            if (GAcriaAresta(g, v1, v2) == NULL) {
                Terro("Capacidade maxima de arestas atingida.");
            } else if (!garantePesos(s)) {
                Terro("Memoria insuficiente para os pesos.");
            } else {
                int a = GImaiorIdAresta(g);
                s->pesos[a] = peso;
                printf("  [ok] Aresta a%d incluida.\n", a);
            }
        } else if (opcao == 3) {
            int a;
            int maior = GImaiorIdAresta(g);
            if (maior == 0) {
                Terro("O grafo nao tem arestas.");
            } else if (TleInteiro("Aresta (id): ", 1, maior, &a)) {
                if (GAremoveAresta(g, a)) {
                    printf("  [ok] Aresta a%d removida.\n", a);
                } else {
                    printf("  [erro] A aresta a%d nao existe.\n", a);
                }
            }
        } else if (opcao == 4) {
            int v;
            if (leVertice(g, "Vertice (id): ", &v)) {
                GVremoveVertice(g, v);
                printf("  [ok] Vertice v%d e suas arestas removidos.\n", v);
            }
        } else if (opcao == 5 || opcao == 6) {
            char nome[TAM_NOME];
            if (!TleTexto("Nome do arquivo: ", nome, sizeof nome)) {
                continue;
            }
            int ok = (opcao == 5) ? GBsalvaGrafo(g, nome)
                                  : GBsalvaGrafoDot(g, nome);
            if (ok) {
                printf("  [ok] Grafo salvo em '%s'.\n", nome);
            } else {
                Terro("Nao foi possivel salvar o arquivo.");
            }
        }
    }
}

/* =========================================================
   EXECUÇÃO DOS ALGORITMOS
   ========================================================= */

static void executaAlgoritmo(Sessao *s, int opcao) {
    Grafo *g = s->grafo;
    int inicio;
    int chegada;

    if (!garantePesos(s)) {
        Terro("Memoria insuficiente para os pesos.");
        return;
    }

    switch (opcao) {
        case 6:
            Tsecao("AGM - Arvore geradora minima (Kruskal)");
            Gkruskal(g, s->pesos);
            break;
        case 7:
            Tsecao("BEL - Busca em largura");
            if (leVertice(g, "Vertice de partida: ", &inicio)) {
                GbuscaLargura(g, inicio);
            }
            break;
        case 8:
            Tsecao("BEP - Busca em profundidade");
            if (leVertice(g, "Vertice de partida: ", &inicio)) {
                GbuscaProfundidade(g, inicio);
            }
            break;
        case 9:
            Tsecao("CMC - Caminho mais curto (Dijkstra)");
            if (leVertice(g, "Vertice de partida: ", &inicio) &&
                leVertice(g, "Vertice de chegada: ", &chegada)) {
                GcaminhoMaisCurto(g, s->pesos, inicio, chegada);
            }
            break;
        case 10:
            Tsecao("CC - Componentes conexos");
            GcomponentesConexos(g);
            break;
        default:
            break;
    }
}

/* =========================================================
   PROGRAMA PRINCIPAL
   ========================================================= */

static void mostraMenu(Sessao *s) {
    Ttitulo("TP - Algoritmos em Grafos");
    resumoGrafo(s);
    printf("\n  Grafo\n");
    Titem(1, "Carregar grafo de arquivo");
    Titem(2, "Digitar grafo pelo teclado");
    Titem(3, "Exibir grafo");
    Titem(4, "Definir pesos das arestas");
    Titem(5, "Manipular grafo (incluir/remover/salvar)");
    printf("\n  Algoritmos\n");
    Titem(6, "AGM - Arvore geradora minima");
    Titem(7, "BEL - Busca em largura");
    Titem(8, "BEP - Busca em profundidade");
    Titem(9, "CMC - Caminho mais curto");
    Titem(10, "CC  - Componentes conexos");
    printf("\n");
    Titem(0, "Sair");
}

int main(int argc, char *argv[]) {
    Sessao sessao = {NULL, NULL, 0, ""};

    if (argc >= 2) {
        int dirigido = -1;
        if (argc >= 3) {
            if (strcmp(argv[2], "d") == 0) {
                dirigido = 1;
            } else if (strcmp(argv[2], "n") == 0) {
                dirigido = 0;
            }
        }
        carregaArquivo(&sessao, argv[1], dirigido);
    }

    for (;;) {
        int opcao;

        mostraMenu(&sessao);
        if (!TleInteiro("Opcao: ", 0, 10, &opcao) || opcao == 0) {
            break;
        }

        if (opcao == 1) {
            menuCarregaArquivo(&sessao);
        } else if (opcao == 2) {
            menuDigitaGrafo(&sessao);
        } else if (sessao.grafo == NULL) {
            Terro("Carregue ou digite um grafo primeiro (opcao 1 ou 2).");
        } else if (opcao == 3) {
            mostraGrafo(&sessao);
        } else if (opcao == 4) {
            menuPesos(&sessao);
        } else if (opcao == 5) {
            menuManipulacao(&sessao);
        } else {
            executaAlgoritmo(&sessao, opcao);
        }

        if (!Tpausa()) {
            break;
        }
    }

    GGdestroiGrafo(sessao.grafo);
    free(sessao.pesos);
    printf("  Ate mais!\n");
    return 0;
}
