// Utilidades de interface em modo texto

// Alunos:
// Enricco Augusto Rodrigues Faria  | RA: 0117036
// João Vitor Da Silva Silverio     | RA: 0117181
// 19/10/2026

// Professor:
// Walace de Almeida Rodrigues

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Terminal.h"

#define T_BUFFER 256

static void repete(char c, int vezes) {
    for (int i = 0; i < vezes; i++) {
        putchar(c);
    }
}

void Tlinha(void) {
    repete('-', T_LARGURA);
    putchar('\n');
}

void Ttitulo(const char *texto) {
    int interno = T_LARGURA - 2;
    int tamanho = (int)strlen(texto);
    int esquerda = tamanho < interno ? (interno - tamanho) / 2 : 0;
    int direita = tamanho < interno ? interno - tamanho - esquerda : 0;

    putchar('\n');
    putchar('+');
    repete('=', interno);
    printf("+\n|");
    repete(' ', esquerda);
    printf("%s", texto);
    repete(' ', direita);
    printf("|\n+");
    repete('=', interno);
    printf("+\n");
}

void Tsecao(const char *texto) {
    int tamanho = (int)strlen(texto);
    int resto = T_LARGURA - tamanho - 4;

    printf("\n== %s ", texto);
    repete('=', resto > 0 ? resto : 0);
    putchar('\n');
}

void Titem(int numero, const char *descricao) {
    printf("  [%2d] %s\n", numero, descricao);
}

void Tok(const char *mensagem) {
    printf("  [ok] %s\n", mensagem);
}

void Terro(const char *mensagem) {
    printf("  [erro] %s\n", mensagem);
}

void Tinfo(const char *mensagem) {
    printf("  %s\n", mensagem);
}

/*
 * Lê uma linha inteira da entrada padrão, descartando o que passar do
 * tamanho do buffer e removendo espaços das extremidades.
 * Retorna 0 em EOF.
 */
static int leLinha(const char *pergunta, char *linha, int tamanho) {
    printf("  > %s", pergunta);
    fflush(stdout);

    if (fgets(linha, tamanho, stdin) == NULL) {
        printf("\n");
        return 0;
    }

    size_t n = strlen(linha);
    if (n > 0 && linha[n - 1] != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    while (n > 0 && isspace((unsigned char)linha[n - 1])) {
        linha[--n] = '\0';
    }

    size_t inicio = 0;
    while (linha[inicio] != '\0' && isspace((unsigned char)linha[inicio])) {
        inicio++;
    }
    memmove(linha, linha + inicio, n - inicio + 1);

    return 1;
}

int TleInteiro(const char *pergunta, int minimo, int maximo, int *valor) {
    char linha[T_BUFFER];

    for (;;) {
        if (!leLinha(pergunta, linha, T_BUFFER)) {
            return 0;
        }

        char *fim;
        errno = 0;
        long lido = strtol(linha, &fim, 10);

        if (linha[0] != '\0' && *fim == '\0' && errno == 0 &&
            lido >= minimo && lido <= maximo) {
            *valor = (int)lido;
            return 1;
        }

        printf("  [erro] Digite um inteiro entre %d e %d.\n", minimo, maximo);
    }
}

int TleReal(const char *pergunta, float minimo, float maximo, float *valor) {
    char linha[T_BUFFER];

    for (;;) {
        if (!leLinha(pergunta, linha, T_BUFFER)) {
            return 0;
        }

        /* Aceita vírgula como separador decimal. */
        for (char *c = linha; *c != '\0'; c++) {
            if (*c == ',') {
                *c = '.';
            }
        }

        char *fim;
        errno = 0;
        double lido = strtod(linha, &fim);

        if (linha[0] != '\0' && *fim == '\0' && errno == 0 &&
            lido >= minimo && lido <= maximo) {
            *valor = (float)lido;
            return 1;
        }

        printf("  [erro] Digite um numero entre %.2f e %.2f.\n",
               minimo, maximo);
    }
}

int TleTexto(const char *pergunta, char *destino, int tamanho) {
    for (;;) {
        if (!leLinha(pergunta, destino, tamanho)) {
            return 0;
        }
        if (destino[0] != '\0') {
            return 1;
        }
        Terro("Entrada vazia.");
    }
}

int TleSimNao(const char *pergunta) {
    char linha[T_BUFFER];

    for (;;) {
        if (!leLinha(pergunta, linha, T_BUFFER)) {
            return -1;
        }

        char c = (char)tolower((unsigned char)linha[0]);
        if (linha[0] != '\0' && linha[1] == '\0' && (c == 's' || c == 'n')) {
            return c == 's';
        }
        if (strcmp(linha, "1") == 0 || strcmp(linha, "0") == 0) {
            return linha[0] == '1';
        }

        Terro("Responda s (sim) ou n (nao).");
    }
}

int Tpausa(void) {
    char linha[T_BUFFER];
    printf("\n");
    return leLinha("Pressione ENTER para voltar ao menu...", linha, T_BUFFER);
}
