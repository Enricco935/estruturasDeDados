#pragma once

/*
 * Utilidades de interface em modo texto: títulos, seções, menus e
 * leitura segura de valores digitados pelo usuário.
 *
 * As funções de leitura repetem a pergunta enquanto a entrada for
 * inválida e retornam 0 apenas quando a entrada padrão termina (EOF).
 */

#define T_LARGURA 62

/* Desenha um título em caixa. */
void Ttitulo(const char *texto);

/* Desenha o cabeçalho de uma seção. */
void Tsecao(const char *texto);

/* Desenha uma linha horizontal. */
void Tlinha(void);

/* Imprime um item de menu no formato "  [n] descrição". */
void Titem(int numero, const char *descricao);

/* Mensagens padronizadas. */
void Tok(const char *mensagem);
void Terro(const char *mensagem);
void Tinfo(const char *mensagem);

/* Lê um inteiro em [minimo, maximo]. */
int TleInteiro(const char *pergunta, int minimo, int maximo, int *valor);

/* Lê um número real em [minimo, maximo]. */
int TleReal(const char *pergunta, float minimo, float maximo, float *valor);

/* Lê uma palavra (sem espaços nas extremidades). */
int TleTexto(const char *pergunta, char *destino, int tamanho);

/* Pergunta sim/não; retorna 1 para sim, 0 para não, -1 em EOF. */
int TleSimNao(const char *pergunta);

/* Aguarda ENTER; retorna 0 se a entrada terminou (EOF). */
int Tpausa(void);
