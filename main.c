// Implementação de TADs simples e grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 19/10/2026

// Professor:
// Walace de Almeida Rodrigues

/*
 * Programa principal do TP1: demonstra as TADs Pilha, Fila e Lista,
 * a TAD Grafo e o procedimento Gcaminho.
 *
 * Uso:
 *   ./main
 */

#include <stdio.h>
#include <stdlib.h>

#include "Fila.h"
#include "Grafo.h"
#include "Lista.h"
#include "Pilha.h"
#include "Terminal.h"
#include "caminho.h"

#define TAM_NOME 256
#define VALOR_MAXIMO 999999

/* Os elementos das TADs são ponteiros; cada inteiro é alocado à parte. */
static int *novoInteiro(int valor) {
    int *p = malloc(sizeof(int));
    if (p != NULL) {
        *p = valor;
    }
    return p;
}

static int comparaInteiros(void *a, void *b) {
    return *(int *)a == *(int *)b;
}

/* =========================================================
   PILHA
   ========================================================= */

/*
 * Imprime a pilha na notação do enunciado, topo à esquerda:
 * < 7, 5, 6 >. Usa apenas a interface da TAD (desempilha numa pilha
 * auxiliar e empilha de volta).
 */
static void mostraPilha(Pilha *pilha) {
    Pilha *auxiliar = Pcria();
    int primeiro = 1;

    printf("  Pilha: <");
    while (!Pvazia(pilha)) {
        int *valor = Premove(pilha);
        printf("%s %d", primeiro ? "" : ",", *valor);
        primeiro = 0;
        Pinsere(auxiliar, valor);
    }
    printf(" >   tamanho: %d\n", Ptamanho(auxiliar));

    while (!Pvazia(auxiliar)) {
        Pinsere(pilha, Premove(auxiliar));
    }
    Pdestroi(&auxiliar);
}

static void menuPilha(void) {
    Pilha *pilha = Pcria();
    int opcao;
    int valor;

    Ttitulo("TAD Pilha (LIFO)");
    Tinfo("O ultimo elemento inserido e o primeiro a ser removido.");

    for (;;) {
        Tsecao("Pilha");
        mostraPilha(pilha);
        Titem(1, "Inserir no topo (push)");
        Titem(2, "Remover do topo (pop)");
        Titem(3, "Examinar o topo (top)");
        Titem(0, "Voltar");

        if (!TleInteiro("Opcao: ", 0, 3, &opcao) || opcao == 0) {
            break;
        }

        if (opcao == 1) {
            if (TleInteiro("Elemento: ", -VALOR_MAXIMO, VALOR_MAXIMO,
                           &valor)) {
                Pinsere(pilha, novoInteiro(valor));
                printf("  [ok] %d -> empilhado.\n", valor);
            }
        } else if (Pvazia(pilha)) {
            Terro("A pilha esta vazia.");
        } else if (opcao == 2) {
            int *removido = Premove(pilha);
            printf("  [ok] Removido -> %d\n", *removido);
            free(removido);
        } else {
            printf("  Topo: %d\n", *(int *)Pexamina(pilha));
        }
    }

    while (!Pvazia(pilha)) {
        free(Premove(pilha));
    }
    Pdestroi(&pilha);
}

/* =========================================================
   FILA
   ========================================================= */

/*
 * Imprime a fila na notação do enunciado: entrada à esquerda e saída à
 * direita, < 7, 5, 6 > (6 é o próximo a sair). A fila é percorrida
 * por rotação (remove e reinsere cada elemento).
 */
static void mostraFila(Fila *fila) {
    int tamanho = Ftamanho(fila);
    int *valores = malloc((size_t)(tamanho > 0 ? tamanho : 1) * sizeof(int));

    for (int i = 0; i < tamanho; i++) {
        int *valor = Fremove(fila);
        valores[i] = *valor;
        Finsere(fila, valor);
    }

    printf("  Fila: entrada -> <");
    for (int i = tamanho - 1; i >= 0; i--) {
        printf("%s %d", i == tamanho - 1 ? "" : ",", valores[i]);
    }
    printf(" > -> saida   tamanho: %d\n", tamanho);

    free(valores);
}

static void menuFila(void) {
    Fila *fila = Fcria();
    int opcao;
    int valor;

    Ttitulo("TAD Fila (FIFO)");
    Tinfo("O primeiro elemento inserido e o primeiro a ser removido.");

    for (;;) {
        Tsecao("Fila");
        mostraFila(fila);
        Titem(1, "Inserir (enqueue)");
        Titem(2, "Remover (dequeue)");
        Titem(3, "Examinar o proximo a sair");
        Titem(0, "Voltar");

        if (!TleInteiro("Opcao: ", 0, 3, &opcao) || opcao == 0) {
            break;
        }

        if (opcao == 1) {
            if (TleInteiro("Elemento: ", -VALOR_MAXIMO, VALOR_MAXIMO,
                           &valor)) {
                Finsere(fila, novoInteiro(valor));
                printf("  [ok] %d -> enfileirado.\n", valor);
            }
        } else if (Fvazia(fila)) {
            Terro("A fila esta vazia.");
        } else if (opcao == 2) {
            int *removido = Fremove(fila);
            printf("  [ok] Removido -> %d\n", *removido);
            free(removido);
        } else {
            printf("  Proximo a sair: %d\n", *(int *)Fexamina(fila));
        }
    }

    while (!Fvazia(fila)) {
        free(Fremove(fila));
    }
    Fdestroi(&fila);
}

/* =========================================================
   LISTA
   ========================================================= */

static void mostraLista(Lista *lista) {
    int tamanho = Ltamanho(lista);

    printf("  Lista: <");
    for (int i = 0; i < tamanho; i++) {
        printf("%s %d", i == 0 ? "" : ",", *(int *)Lexamina(lista, i));
    }
    printf(" >   tamanho: %d\n", tamanho);

    if (tamanho > 0) {
        printf("  Posicao:");
        for (int i = 0; i < tamanho; i++) {
            printf(" [%d]=%d", i, *(int *)Lexamina(lista, i));
        }
        printf("\n");
    }
}

static void menuLista(void) {
    Lista *lista = Lcria();
    int opcao;
    int valor;
    int posicao;
    char pergunta[64];

    Ttitulo("TAD Lista (duplamente encadeada)");
    Tinfo("Insercao, remocao e consulta em qualquer posicao "
          "(a primeira e 0).");

    for (;;) {
        Tsecao("Lista");
        mostraLista(lista);
        Titem(1, "Inserir elemento em uma posicao");
        Titem(2, "Remover elemento de uma posicao");
        Titem(3, "Examinar elemento de uma posicao");
        Titem(4, "Localizar elemento");
        Titem(0, "Voltar");

        if (!TleInteiro("Opcao: ", 0, 4, &opcao) || opcao == 0) {
            break;
        }

        int tamanho = Ltamanho(lista);

        if (opcao == 1) {
            snprintf(pergunta, sizeof pergunta, "Posicao (0-%d): ", tamanho);
            if (TleInteiro("Elemento: ", -VALOR_MAXIMO, VALOR_MAXIMO,
                           &valor) &&
                TleInteiro(pergunta, 0, tamanho, &posicao)) {
                Linsere(lista, novoInteiro(valor), posicao);
                printf("  [ok] %d inserido na posicao %d.\n", valor, posicao);
            }
        } else if (opcao == 4) {
            if (TleInteiro("Elemento: ", -VALOR_MAXIMO, VALOR_MAXIMO,
                           &valor)) {
                int encontrado = Llocaliza(lista, &valor, comparaInteiros);
                if (encontrado >= 0) {
                    printf("  %d esta na posicao %d.\n", valor, encontrado);
                } else {
                    printf("  %d nao esta na lista.\n", valor);
                }
            }
        } else if (tamanho == 0) {
            Terro("A lista esta vazia.");
        } else {
            snprintf(pergunta, sizeof pergunta, "Posicao (0-%d): ",
                     tamanho - 1);
            if (!TleInteiro(pergunta, 0, tamanho - 1, &posicao)) {
                continue;
            }
            if (opcao == 2) {
                int *removido = Lremove(lista, posicao);
                printf("  [ok] Removido da posicao %d -> %d\n",
                       posicao, *removido);
                free(removido);
            } else {
                printf("  Posicao %d: %d\n", posicao,
                       *(int *)Lexamina(lista, posicao));
            }
        }
    }

    while (!Lvazia(lista)) {
        free(Lremove(lista, 0));
    }
    Ldestroi(&lista);
}

/* =========================================================
   TAD GRAFO
   ========================================================= */

/* Grafo dirigido da figura 1 do enunciado. */
static Grafo *criaGrafoFigura1(void) {
    const int arestas[][2] = {
        {6, 1}, {6, 3}, {3, 6}, {1, 3}, {1, 2}, {2, 3}, {2, 2}, {5, 4}
    };
    /* Capacidade com folga para demonstrar a inclusão de arestas. */
    Grafo *g = GGcriaGrafoTipo(10, 10, 1);

    if (g == NULL) {
        return NULL;
    }
    for (int i = 0; i < 6; i++) {
        GVcriaVertice(g);
    }
    for (int i = 0; i < 8; i++) {
        GAcriaAresta(g, arestas[i][0], arestas[i][1]);
    }
    return g;
}

static void imprimeEstrela(const char *nome, Grafo *g, int v,
                           int (*primeira)(Grafo *, int),
                           int (*proxima)(Grafo *, int, int)) {
    int primeiro = 1;

    printf("%s{", nome);
    for (int a = primeira(g, v); a != 0; a = proxima(g, v, a)) {
        printf("%s%d", primeiro ? "" : ",", a);
        primeiro = 0;
    }
    printf("}");
}

static void mostraArestas(Grafo *g) {
    for (int a = GAprimeiraAresta(g); a != 0; a = GAproximaAresta(g, a)) {
        printf("    a%-3d (%d,%d)%s\n", a, GValfa(g, a), GVomega(g, a),
               GBarestaLaco(g, a) ? "  laco" : "");
    }
}

static void demonstraGrafo(void) {
    Grafo *g = criaGrafoFigura1();
    if (g == NULL) {
        Terro("Nao foi possivel criar o grafo.");
        return;
    }

    Ttitulo("TAD Grafo - grafo dirigido da figura 1");
    Tinfo("V = {1,2,3,4,5,6}");
    Tinfo("A = {(6,1),(6,3),(3,6),(1,3),(1,2),(2,3),(2,2),(5,4)}");

    Tsecao("Grafo");
    printf("  GInumeroVertices = %d   GInumeroVerticesMax = %d\n",
           GInumeroVertices(g), GInumeroVerticesMax(g));
    printf("  GInumeroArestas  = %d   GInumeroArestasMax  = %d\n",
           GInumeroArestas(g), GInumeroArestasMax(g));
    printf("  GVprimeiroVertice = %d   GAprimeiraAresta = %d\n",
           GVprimeiroVertice(g), GAprimeiraAresta(g));

    Tsecao("Arestas (GAprimeiraAresta / GAproximaAresta)");
    mostraArestas(g);

    Tsecao("Vertices: grau e estrelas");
    for (int v = GVprimeiroVertice(g); v != 0; v = GVproximoVertice(g, v)) {
        printf("  v%d  grau %d   ", v, GIpegaGrau(g, v));
        imprimeEstrela("entrada ", g, v, GAprimaEntrada, GAproxEntrada);
        imprimeEstrela("   saida ", g, v, GAprimaSaida, GAproxSaida);
        printf("\n");
    }

    Tsecao("Consultas");
    printf("  GBexisteIdVertice(6)   = %d    GBexisteIdVertice(7)   = %d\n",
           GBexisteIdVertice(g, 6), GBexisteIdVertice(g, 7));
    printf("  GBexisteIdAresta(8)    = %d    GBexisteIdAresta(9)    = %d\n",
           GBexisteIdAresta(g, 8), GBexisteIdAresta(g, 9));
    printf("  GBexisteArestaDir(6,3) = %d    GBexisteArestaDir(4,5) = %d\n",
           GBexisteArestaDir(g, 6, 3), GBexisteArestaDir(g, 4, 5));
    printf("  GBarestaLaco(7)        = %d    GBarestaLaco(1)        = %d\n",
           GBarestaLaco(g, 7), GBarestaLaco(g, 1));
    printf("  GValfa(1) = %d   GVomega(1) = %d   GVvizinho(v1, a1) = %d\n",
           GValfa(g, 1), GVomega(g, 1), GVvizinho(g, 1, 1));

    Tsecao("Arestas multiplas");
    if (GAcriaAresta(g, 5, 4) != NULL) {
        printf("  GAcriaAresta(5,4) de novo -> aresta a%d criada\n",
               GInumeroArestas(g));
        printf("  Estrela de saida de v5: ");
        imprimeEstrela("", g, 5, GAprimaSaida, GAproxSaida);
        printf("\n");
    } else {
        Terro("Nao foi possivel criar a aresta.");
    }

    if (GBsalvaGrafo(g, "grafo_figura1.txt")) {
        Tsecao("Arquivo");
        Tok("GBsalvaGrafo -> 'grafo_figura1.txt'");
        Grafo *lido = GGcarregaGrafoTipo("grafo_figura1.txt", 1);
        if (lido != NULL) {
            printf("  [ok] GGcarregaGrafo -> %d vertices, %d arestas\n",
                   GInumeroVertices(lido), GInumeroArestas(lido));
            GGdestroiGrafo(lido);
        }
    }

    GGdestroiGrafo(g);
    Tok("GGdestroiGrafo: memoria liberada.");
}

/* =========================================================
   CAMINHO (Gcaminho)
   ========================================================= */

static void exemploCaminho(void) {
    float pesos[] = {0, 1, 1, 1, 1, 1, 1, 1, 1};
    Grafo *g = criaGrafoFigura1();

    if (g == NULL) {
        Terro("Nao foi possivel criar o grafo.");
        return;
    }

    Ttitulo("Gcaminho - exemplo do enunciado");
    Tinfo("Grafo dirigido da figura 1, todas as arestas com peso 1.");
    Tinfo("Vetor de pesos: (0, 1, 1, 1, 1, 1, 1, 1, 1); pesos[0] sem uso.");
    printf("\n");
    mostraArestas(g);

    Tsecao("De 3 ate 2 (esperado: 3 -> 6 -> 1 -> 2)");
    printf("  ");
    Gcaminho(g, pesos, 3, 2);

    Tsecao("De 1 ate 4 (sem caminho: imprime apenas 1)");
    printf("  ");
    Gcaminho(g, pesos, 1, 4);

    GGdestroiGrafo(g);
}

static void caminhoDeArquivo(void) {
    char nome[TAM_NOME];

    Ttitulo("Gcaminho - grafo de arquivo");
    Tinfo("Formato: 1a linha \"<vertices> <arestas>\"; depois \"v1 v2\" "
          "por aresta.");
    Tinfo("Os vertices sao numerados a partir de 1 (ex.: figura1.txt).");
    if (!TleTexto("Arquivo: ", nome, sizeof nome)) {
        return;
    }

    int dirigido = TleSimNao("As arestas sao dirigidas? (s/n): ");
    if (dirigido < 0) {
        return;
    }

    Grafo *g = GGcarregaGrafoTipo(nome, dirigido);
    if (g == NULL) {
        printf("  [erro] Nao foi possivel carregar '%s'.\n", nome);
        return;
    }

    int qtdA = GInumeroArestas(g);
    int qtdV = GInumeroVertices(g);
    float *pesos = malloc((size_t)(qtdA + 1) * sizeof(float));
    if (pesos == NULL) {
        Terro("Memoria insuficiente.");
        GGdestroiGrafo(g);
        return;
    }
    printf("  [ok] %d vertices e %d arestas carregados.\n", qtdV, qtdA);

    pesos[0] = 0.0f;
    for (int a = 1; a <= qtdA; a++) {
        pesos[a] = 1.0f;
    }

    int digitar = qtdA > 0
        ? TleSimNao("Digitar os pesos? (n = todas as arestas com peso 1): ")
        : 0;
    for (int a = 1; digitar == 1 && a <= qtdA; a++) {
        char pergunta[64];
        snprintf(pergunta, sizeof pergunta, "Peso de a%d (%d %s %d): ", a,
                 GValfa(g, a), dirigido ? "->" : "--", GVomega(g, a));
        if (!TleReal(pergunta, 0.0f, 1e9f, &pesos[a])) {
            digitar = -1;
        }
    }

    int continuar = digitar >= 0 && qtdV > 0;
    while (continuar) {
        int a;
        int b;

        Tsecao("Caminho");
        if (!TleInteiro("Vertice de partida: ", 1, qtdV, &a) ||
            !TleInteiro("Vertice de chegada: ", 1, qtdV, &b)) {
            break;
        }
        printf("  ");
        Gcaminho(g, pesos, a, b);

        continuar = TleSimNao("Calcular outro caminho? (s/n): ") == 1;
    }

    free(pesos);
    GGdestroiGrafo(g);
}

/* =========================================================
   PROGRAMA PRINCIPAL
   ========================================================= */

static void mostraMenu(void) {
    Ttitulo("TP1 - TADs basicas e TAD Grafo");
    printf("  TADs basicas\n");
    Titem(1, "Pilha (LIFO)");
    Titem(2, "Fila (FIFO)");
    Titem(3, "Lista");
    printf("\n  TAD Grafo\n");
    Titem(4, "Demonstrar as operacoes da TAD (grafo da figura 1)");
    Titem(5, "Caminho mais curto: exemplo do enunciado");
    Titem(6, "Caminho mais curto: grafo de arquivo");
    printf("\n");
    Titem(0, "Sair");
}

int main(void) {
    int opcao;

    for (;;) {
        mostraMenu();
        if (!TleInteiro("Opcao: ", 0, 6, &opcao) || opcao == 0) {
            break;
        }

        switch (opcao) {
            case 1: menuPilha(); break;
            case 2: menuFila(); break;
            case 3: menuLista(); break;
            case 4: demonstraGrafo(); break;
            case 5: exemploCaminho(); break;
            case 6: caminhoDeArquivo(); break;
            default: break;
        }

        /* Os submenus das TADs básicas já voltam direto. */
        if (opcao >= 4 && !Tpausa()) {
            break;
        }
    }

    printf("  Ate mais!\n");
    return 0;
}
