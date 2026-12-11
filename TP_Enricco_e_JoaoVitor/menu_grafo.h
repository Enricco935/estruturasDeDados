// Opções do menu que trabalham com o grafo

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef MENU_GRAFO_H
#define MENU_GRAFO_H

/*
 * O grafo atual (se ele é dirigido e os pesos das arestas) fica
 * guardado dentro do menu_grafo.c. O main só chama estas funções.
 */

int temGrafo(void);            /* 1 se já tem um grafo carregado */
void mostraResumoGrafo(void);  /* linha "Grafo atual: ..." do menu */
void liberaGrafo(void);        /* libera a memória ao sair */

/* opções do grafo */
void carregaGrafo(void);
void digitaGrafo(void);
void mostraGrafo(void);
void definePesos(void);
void salvaGrafo(void);
void salvaImagemGrafo(void);

/* opções que rodam os algoritmos (leem os vértices e chamam a função) */
void opcaoGcaminho(void);
void opcaoAGM(void);
void opcaoBEL(void);
void opcaoBEP(void);
void opcaoCMC(void);
void opcaoCC(void);

#endif
