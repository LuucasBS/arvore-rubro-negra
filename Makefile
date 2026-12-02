CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
COMUNS = arvore_rubro_negra.c persistencia.c
.PHONY: all testar medir limpar
all: programa testes experimentos
programa: main.c $(COMUNS) arvore_rubro_negra.h persistencia.h
	$(CC) $(CFLAGS) main.c $(COMUNS) -o $@
testes: testes.c $(COMUNS) arvore_rubro_negra.h persistencia.h
	$(CC) $(CFLAGS) testes.c $(COMUNS) -o $@
experimentos: experimentos.c arvore_rubro_negra.c arvore_binaria.c arvore_rubro_negra.h arvore_binaria.h
	$(CC) $(CFLAGS) experimentos.c arvore_rubro_negra.c arvore_binaria.c -o $@
testar: testes
	./testes
medir: experimentos
	./experimentos
limpar:
	rm -f programa testes experimentos teste_arvore_temporario.bin
