CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic

FONTES = main.c AlgoritmoGrafo.c Grafo.c Terminal.c
CABECALHOS = AlgoritmoGrafo.h Grafo.h Terminal.h

all: main

main: $(FONTES) $(CABECALHOS)
	$(CC) $(CFLAGS) -DGRAFO_SEM_MAIN $(FONTES) -o main

run: main
	./main

clean:
	$(RM) main
