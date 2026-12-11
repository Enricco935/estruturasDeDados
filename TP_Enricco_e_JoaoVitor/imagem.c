// Exportação do grafo para o Graphviz (.dot e imagem .png)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>
#include <stdlib.h>
#include "imagem.h"
#include "entrada.h"

/*
 * Salva o grafo no formato .dot do Graphviz. Exemplo de arquivo:
 *
 *   digraph G {
 *       1; 2; 3;
 *       1 -> 2 [label="a1"];
 *   }
 *
 * Em grafo não dirigido usa "graph" e "--" no lugar de "digraph" e "->".
 * O rótulo da aresta mostra o id e, se o peso não for 1, o peso.
 */
int salvaDot(Grafo g, int dirigido, float *pesos, char *nome) {
    return salvaDotDestaque(g, dirigido, pesos, NULL, nome);
}

/* diz se o vértice v é ponta de alguma aresta destacada */
static int verticeDestacado(Grafo g, int *destaque, int v) {
    for (int a = GAprimeiraAresta(g); a != 0; a = GAproximaAresta(g, a))
        if (destaque[a] && (GValfa(g, a) == v || GVomega(g, a) == v))
            return 1;
    return 0;
}

/*
 * Mesmo formato do salvaDot. As arestas com destaque[a] = 1 saem em
 * vermelho e mais grossas, e os vértices delas pintados de vermelho:
 *
 *   1 [color=red, style=filled, fillcolor="#ffcccc"];
 *   1 -> 2 [label="a1", color=red, fontcolor=red, penwidth=3];
 */
int salvaDotDestaque(Grafo g, int dirigido, float *pesos, int *destaque,
                     char *nome) {
    FILE *arq = fopen(nome, "w");
    if (arq == NULL)
        return 0;

    fprintf(arq, "%s G {\n", dirigido ? "digraph" : "graph");
    fprintf(arq, "    rankdir=LR;\n");             /* desenha da esquerda p/ direita */
    fprintf(arq, "    node [shape=circle];\n");

    /* vértices (precisa listar todos para aparecer os isolados) */
    for (int v = GVprimeiroVertice(g); v != 0;
         v = GVproximoVertice(g, v)) {
        if (destaque != NULL && verticeDestacado(g, destaque, v))
            fprintf(arq, "    %d [color=red, style=filled, "
                         "fillcolor=\"#ffcccc\"];\n", v);
        else
            fprintf(arq, "    %d;\n", v);
    }

    /* arestas */
    for (int a = GAprimeiraAresta(g); a != 0;
         a = GAproximaAresta(g, a)) {
        fprintf(arq, "    %d %s %d [label=\"a%d", GValfa(g, a),
                dirigido ? "->" : "--", GVomega(g, a), a);
        if (pesos[a] != 1)
            fprintf(arq, " (%g)", pesos[a]);
        fprintf(arq, "\"");
        if (destaque != NULL && destaque[a])
            fprintf(arq, ", color=red, fontcolor=red, penwidth=3");
        fprintf(arq, "];\n");
    }

    fprintf(arq, "}\n");
    return fclose(arq) == 0;
}

/*
 * Salva o .dot e, se o usuário quiser, gera a imagem PNG com o
 * programa "dot" do Graphviz e abre a imagem.
 * Os dois comandos são executados com system().
 */
void salvaImagem(Grafo g, int dirigido, float *pesos) {
    char nome[256];
    char arqDot[300], arqPng[300], comando[700];

    leTexto("Nome do arquivo (sem extensao): ", nome);
    snprintf(arqDot, sizeof(arqDot), "%s.dot", nome);
    snprintf(arqPng, sizeof(arqPng), "%s.png", nome);

    if (!salvaDot(g, dirigido, pesos, arqDot)) {
        printf("Nao foi possivel salvar %s\n", arqDot);
        return;
    }
    printf("Grafo salvo em %s\n", arqDot);

    if (!leSimNao("Gerar e abrir a imagem? Precisa do Graphviz (s/n): "))
        return;

    snprintf(comando, sizeof(comando), "dot -Tpng \"%s\" -o \"%s\"",
             arqDot, arqPng);
    if (system(comando) != 0) {
        printf("Nao foi possivel gerar a imagem. Verifique se o Graphviz\n");
        printf("esta instalado (Linux: sudo apt install graphviz).\n");
        return;
    }
    printf("Imagem salva em %s\n", arqPng);

    /* abre a imagem com o programa padrão do sistema */
#ifdef _WIN32
    snprintf(comando, sizeof(comando), "start \"\" \"%s\"", arqPng);
#elif defined(__APPLE__)
    snprintf(comando, sizeof(comando), "open \"%s\"", arqPng);
#else
    snprintf(comando, sizeof(comando), "xdg-open \"%s\" > /dev/null 2>&1 &", arqPng);
#endif
    if (system(comando) != 0)
        printf("Nao foi possivel abrir a imagem, abra %s manualmente.\n", arqPng);
}
