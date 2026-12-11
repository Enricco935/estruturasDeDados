// Programa principal dos trabalhos de ED2
//  - TADs básicas (pilha, fila e lista)
//  - TAD Grafo + caminho (Gcaminho)
//  - Algoritmos em grafos (AGM, BEL, BEP, CMC, CC)

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#include <stdio.h>

#include "entrada.h"
#include "menu_tads.h"
#include "menu_grafo.h"

/*
 * Organização dos arquivos:
 *   pilha, fila, lista      -> TADs básicas
 *   grafo                   -> TAD Grafo
 *   caminho                 -> Gcaminho (caminho mais curto do TP da TAD)
 *   algoritmos              -> AGM, BEL, BEP, CMC e CC
 *   entrada                 -> leitura do teclado
 *   menu_tads, menu_grafo   -> opções do menu
 *   imagem                  -> arquivo .dot e imagem do grafo
 */

static void mostraMenu(void) {
    printf("\n==================================================\n");
    printf("           ED2 - Trabalhos Praticos\n");
    printf("==================================================\n");
    mostraResumoGrafo();

    printf("\n TADs basicas\n");
    printf("   1 - Pilha\n");
    printf("   2 - Fila\n");
    printf("   3 - Lista\n");
    printf("\n Grafo\n");
    printf("   4 - Carregar grafo de arquivo\n");
    printf("   5 - Digitar grafo\n");
    printf("   6 - Mostrar grafo\n");
    printf("   7 - Definir pesos das arestas\n");
    printf("   8 - Salvar grafo em arquivo\n");
    printf("   9 - Salvar .dot e mostrar imagem do grafo\n");
    printf("  10 - Caminho entre dois vertices (Gcaminho)\n");
    printf("\n Algoritmos\n");
    printf("  11 - AGM: arvore geradora minima\n");
    printf("  12 - BEL: busca em largura\n");
    printf("  13 - BEP: busca em profundidade\n");
    printf("  14 - CMC: caminho mais curto\n");
    printf("  15 - CC:  componentes conexos\n");
    printf("\n   0 - Sair\n");
}

int main(void) {
    int op;

    do {
        mostraMenu();
        op = leInteiro("Opcao: ");
        printf("\n");

        /* TADs básicas: não precisam de grafo e voltam direto pro menu */
        if (op == 0)
            break;
        if (op == 1) { menuPilha(); continue; }
        if (op == 2) { menuFila(); continue; }
        if (op == 3) { menuLista(); continue; }

        if (op < 0 || op > 15)
            printf("Opcao invalida.\n");
        else if (op != 4 && op != 5 && !temGrafo())
            printf("Carregue (4) ou digite (5) um grafo primeiro.\n");
        else {
            switch (op) {
                case 4:  carregaGrafo(); break;
                case 5:  digitaGrafo(); break;
                case 6:  mostraGrafo(); break;
                case 7:  definePesos(); break;
                case 8:  salvaGrafo(); break;
                case 9:  salvaImagemGrafo(); break;
                case 10: opcaoGcaminho(); break;
                case 11: opcaoAGM(); break;
                case 12: opcaoBEL(); break;
                case 13: opcaoBEP(); break;
                case 14: opcaoCMC(); break;
                case 15: opcaoCC(); break;
            }
        }

        pausa();
    } while (op != 0);

    liberaGrafo();
    return 0;
}
