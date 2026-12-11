// Leitura de dados do teclado

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 10/12/2026

// Professor:
// Walace de Almeida Rodrigues

#ifndef ENTRADA_H
#define ENTRADA_H

#include "grafo.h"

/*
 * Funções para ler o que o usuário digita. Se ele digitar algo
 * inválido (ex.: letra no lugar de número), a pergunta é repetida.
 */

void limpaBuffer(void);                          /* descarta o resto da linha */
int leInteiro(const char *mensagem);
float lePeso(const char *mensagem);              /* número real >= 0 */
void leTexto(const char *mensagem, char *texto); /* uma palavra, até 255 letras */
int leSimNao(const char *mensagem);              /* 1 = sim, 0 = não */
int leVertice(Grafo g, const char *mensagem);    /* id de vértice que exista em g */
void pausa(void);                                /* espera o ENTER */

#endif
