#ifndef ARVORE_BINARIA_H
#define ARVORE_BINARIA_H

typedef struct NoBinario
{
    int chave;
    struct NoBinario *esquerda, *direita;
} NoBinario;

int inserirBinaria(NoBinario **raiz, int chave);
NoBinario *buscarBinaria(NoBinario *raiz, int chave);
int removerBinaria(NoBinario **raiz, int chave);
int alturaBinaria(NoBinario *raiz);
void liberarBinaria(NoBinario *raiz);
#endif
