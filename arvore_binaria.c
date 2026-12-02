#include "arvore_binaria.h"
#include <stdlib.h>

typedef struct
{
    NoBinario *no;
    int nivel;
} Visita;

int inserirBinaria(NoBinario **raiz, int chave)
{
    while (*raiz)
    {
        if ((*raiz)->chave == chave)
            return 0;
        raiz = chave < (*raiz)->chave ? &(*raiz)->esquerda : &(*raiz)->direita;
    }
    *raiz = malloc(sizeof **raiz);
    if (!*raiz)
        return -1;
    **raiz = (NoBinario){chave, NULL, NULL};
    return 1;
}

NoBinario *buscarBinaria(NoBinario *raiz, int chave)
{
    while (raiz && raiz->chave != chave)
        raiz = chave < raiz->chave ? raiz->esquerda : raiz->direita;
    return raiz;
}

int removerBinaria(NoBinario **raiz, int chave)
{
    while (*raiz && (*raiz)->chave != chave)
        raiz = chave < (*raiz)->chave ? &(*raiz)->esquerda : &(*raiz)->direita;
    if (!*raiz)
        return 0;
    NoBinario *alvo = *raiz;
    if (alvo->esquerda && alvo->direita)
    {
        NoBinario **sucessor = &alvo->direita;
        while ((*sucessor)->esquerda)
            sucessor = &(*sucessor)->esquerda;
        alvo->chave = (*sucessor)->chave;
        alvo = *sucessor;
        *sucessor = alvo->direita;
    }
    else
        *raiz = alvo->esquerda ? alvo->esquerda : alvo->direita;
    free(alvo);
    return 1;
}

int alturaBinaria(NoBinario *raiz)
{
    if (!raiz)
        return -1;
    size_t capacidade = 64, quantidade = 0;
    int altura = 0;
    Visita *pilha = malloc(capacidade * sizeof *pilha);
    if (!pilha)
        return -2;
    pilha[quantidade++] = (Visita){raiz, 0};
    while (quantidade)
    {
        Visita visita = pilha[--quantidade];
        if (visita.nivel > altura)
            altura = visita.nivel;
        if (quantidade + 2 > capacidade)
        {
            capacidade *= 2;
            Visita *nova = realloc(pilha, capacidade * sizeof *pilha);
            if (!nova)
            {
                free(pilha);
                return -2;
            }
            pilha = nova;
        }
        if (visita.no->esquerda)
            pilha[quantidade++] = (Visita){visita.no->esquerda, visita.nivel + 1};
        if (visita.no->direita)
            pilha[quantidade++] = (Visita){visita.no->direita, visita.nivel + 1};
    }
    free(pilha);
    return altura;
}
void liberarBinaria(NoBinario *raiz)
{
    while (raiz)
    {
        if (raiz->esquerda)
        {
            NoBinario *filho = raiz->esquerda;
            raiz->esquerda = filho->direita;
            filho->direita = raiz;
            raiz = filho;
        }
        else
        {
            NoBinario *proximo = raiz->direita;
            free(raiz);
            raiz = proximo;
        }
    }
}
