#ifndef ARVORE_RUBRO_NEGRA_H
#define ARVORE_RUBRO_NEGRA_H
#include <stddef.h>

typedef enum
{
    VERMELHO = 0,
    PRETO = 1
} Cor;

typedef struct No
{
    int chave;
    Cor cor;
    struct No *esquerda, *direita, *pai;
} No;

typedef struct
{
    No *raiz;
    size_t rotacoes;
} Arvore;

int inserirChave(Arvore *arvore, int chave);
No *buscarChave(No *no, int chave);
int removerChave(Arvore *arvore, int chave);
No *encontrarMenor(No *no);
No *encontrarMaior(No *no);
int calcularAltura(No *no);
size_t contarNos(No *no);
int verificarPropriedades(No *raiz);
void exibirEmOrdem(No *no);
void exibirArvore(No *no, int nivel);
void liberarArvore(No *no);
int compararArvores(No *a, No *b);
#endif
