CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic

FONTES = main.c Pilha.c Fila.c Lista.c Grafo.c caminho.c Terminal.c
CABECALHOS = Pilha.h Fila.h Lista.h Grafo.h caminho.h Terminal.h

all: main

main: $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) -DGRAFO_SEM_MAIN $(FONTES) -o main

run: main
	./main

clean:
	$(RM) main
