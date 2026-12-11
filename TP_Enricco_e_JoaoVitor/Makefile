# Compilar: make
# Executar: ./tp
# Apagar o executavel e imagens geradas: make clean

CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic

FONTES = main.c entrada.c menu_tads.c menu_grafo.c imagem.c \
         pilha.c fila.c lista.c grafo.c caminho.c algoritmos.c

tp: $(FONTES) *.h
	$(CC) $(CFLAGS) $(FONTES) -o tp

clean:
	rm -f tp *.dot *.png *.csv
