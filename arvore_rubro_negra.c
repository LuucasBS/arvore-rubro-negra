#include "arvore_rubro_negra.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

static Cor obterCor(No *no) { return no ? no->cor : PRETO; }

static void definirCor(No *no, Cor cor)
{
    if (no)
        no->cor = cor;
}

static void rotacionarEsquerda(Arvore *arvore, No *no)
{
    No *filho = no->direita;
    no->direita = filho->esquerda;
    if (filho->esquerda)
        filho->esquerda->pai = no;
    filho->pai = no->pai;
    if (!no->pai)
        arvore->raiz = filho;
    else if (no == no->pai->esquerda)
        no->pai->esquerda = filho;
    else
        no->pai->direita = filho;
    filho->esquerda = no;
    no->pai = filho;
    arvore->rotacoes++;
}

static void rotacionarDireita(Arvore *arvore, No *no)
{
    No *filho = no->esquerda;
    no->esquerda = filho->direita;
    if (filho->direita)
        filho->direita->pai = no;
    filho->pai = no->pai;
    if (!no->pai)
        arvore->raiz = filho;
    else if (no == no->pai->esquerda)
        no->pai->esquerda = filho;
    else
        no->pai->direita = filho;
    filho->direita = no;
    no->pai = filho;
    arvore->rotacoes++;
}

static void corrigirInsercao(Arvore *arvore, No *no)
{
    while (obterCor(no->pai) == VERMELHO)
    {
        No *pai = no->pai, *avo = pai->pai;
        if (pai == avo->esquerda)
        {
            No *tio = avo->direita;
            if (obterCor(tio) == VERMELHO)
            {
                pai->cor = tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            }
            else
            {
                if (no == pai->direita)
                {
                    no = pai;
                    rotacionarEsquerda(arvore, no);
                }
                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacionarDireita(arvore, no->pai->pai);
            }
        }
        else
        {
            No *tio = avo->esquerda;
            if (obterCor(tio) == VERMELHO)
            {
                pai->cor = tio->cor = PRETO;
                avo->cor = VERMELHO;
                no = avo;
            }
            else
            {
                if (no == pai->esquerda)
                {
                    no = pai;
                    rotacionarDireita(arvore, no);
                }
                no->pai->cor = PRETO;
                no->pai->pai->cor = VERMELHO;
                rotacionarEsquerda(arvore, no->pai->pai);
            }
        }
    }
    arvore->raiz->cor = PRETO;
}

int inserirChave(Arvore *arvore, int chave)
{
    if (chave == -1)
        return -2;
    No *pai = NULL, *atual = arvore->raiz;
    while (atual)
    {
        pai = atual;
        if (chave == atual->chave)
            return 0;
        atual = chave < atual->chave ? atual->esquerda : atual->direita;
    }
    No *no = malloc(sizeof *no);
    if (!no)
        return -1;
    *no = (No){chave, VERMELHO, NULL, NULL, pai};
    if (!pai)
        arvore->raiz = no;
    else if (chave < pai->chave)
        pai->esquerda = no;
    else
        pai->direita = no;
    corrigirInsercao(arvore, no);
    return 1;
}

No *buscarChave(No *no, int chave)
{
    while (no && no->chave != chave)
        no = chave < no->chave ? no->esquerda : no->direita;
    return no;
}

No *encontrarMenor(No *no)
{
    while (no && no->esquerda)
        no = no->esquerda;
    return no;
}

No *encontrarMaior(No *no)
{
    while (no && no->direita)
        no = no->direita;
    return no;
}

static void substituirNo(Arvore *arvore, No *antigo, No *novo)
{
    if (!antigo->pai)
        arvore->raiz = novo;
    else if (antigo == antigo->pai->esquerda)
        antigo->pai->esquerda = novo;
    else
        antigo->pai->direita = novo;
    if (novo)
        novo->pai = antigo->pai;
}

static void corrigirRemocao(Arvore *arvore, No *no, No *pai)
{
    while (no != arvore->raiz && obterCor(no) == PRETO)
    {
        if (!pai)
            break;
        if (no == pai->esquerda)
        {
            No *irmao = pai->direita;

            if (obterCor(irmao) == VERMELHO)
            {
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacionarEsquerda(arvore, pai);
                irmao = pai->direita;
            }
            if (!irmao || (obterCor(irmao->esquerda) == PRETO && obterCor(irmao->direita) == PRETO))
            {
                definirCor(irmao, VERMELHO);
                no = pai;
                pai = no->pai;
            }
            else
            {
                if (obterCor(irmao->direita) == PRETO)
                {
                    definirCor(irmao->esquerda, PRETO);
                    irmao->cor = VERMELHO;
                    rotacionarDireita(arvore, irmao);
                    irmao = pai->direita;
                }
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                definirCor(irmao->direita, PRETO);
                rotacionarEsquerda(arvore, pai);
                no = arvore->raiz;
                pai = NULL;
            }
        }
        else
        {
            No *irmao = pai->esquerda;
            if (obterCor(irmao) == VERMELHO)
            {
                irmao->cor = PRETO;
                pai->cor = VERMELHO;
                rotacionarDireita(arvore, pai);
                irmao = pai->esquerda;
            }
            if (!irmao || (obterCor(irmao->direita) == PRETO && obterCor(irmao->esquerda) == PRETO))
            {
                definirCor(irmao, VERMELHO);
                no = pai;
                pai = no->pai;
            }
            else
            {
                if (obterCor(irmao->esquerda) == PRETO)
                {
                    definirCor(irmao->direita, PRETO);
                    irmao->cor = VERMELHO;
                    rotacionarEsquerda(arvore, irmao);
                    irmao = pai->esquerda;
                }
                irmao->cor = pai->cor;
                pai->cor = PRETO;
                definirCor(irmao->esquerda, PRETO);
                rotacionarDireita(arvore, pai);
                no = arvore->raiz;
                pai = NULL;
            }
        }
    }
    definirCor(no, PRETO);
}

int removerChave(Arvore *arvore, int chave)
{
    No *alvo = buscarChave(arvore->raiz, chave);
    if (!alvo)
        return 0;
    No *sucessor = alvo, *filho, *pai;
    Cor corOriginal = alvo->cor;
    if (!alvo->esquerda)
    {
        filho = alvo->direita;
        pai = alvo->pai;
        substituirNo(arvore, alvo, filho);
    }
    else if (!alvo->direita)
    {
        filho = alvo->esquerda;
        pai = alvo->pai;
        substituirNo(arvore, alvo, filho);
    }
    else
    {
        sucessor = encontrarMenor(alvo->direita);
        corOriginal = sucessor->cor;
        filho = sucessor->direita;
        if (sucessor->pai == alvo)
        {
            pai = sucessor;
            if (filho)
                filho->pai = sucessor;
        }
        else
        {
            pai = sucessor->pai;
            substituirNo(arvore, sucessor, filho);
            sucessor->direita = alvo->direita;
            sucessor->direita->pai = sucessor;
        }
        substituirNo(arvore, alvo, sucessor);
        sucessor->esquerda = alvo->esquerda;
        sucessor->esquerda->pai = sucessor;
        sucessor->cor = alvo->cor;
    }
    free(alvo);
    if (corOriginal == PRETO)
        corrigirRemocao(arvore, filho, pai);
    return 1;
}

int calcularAltura(No *no)
{
    if (!no)
        return -1; /* Altura medida em arestas. */
    int esquerda = calcularAltura(no->esquerda), direita = calcularAltura(no->direita);
    return 1 + (esquerda > direita ? esquerda : direita);
}

size_t contarNos(No *no) { return no ? 1 + contarNos(no->esquerda) + contarNos(no->direita) : 0; }

static int verificarNo(No *no, No *pai, long long minimo, long long maximo)
{
    if (!no)
        return 1;
    if (no->pai != pai || no->chave <= minimo || no->chave >= maximo || no->chave == -1)
        return -1;
    if (no->cor != VERMELHO && no->cor != PRETO)
        return -1;
    if (no->cor == VERMELHO && (obterCor(no->esquerda) == VERMELHO || obterCor(no->direita) == VERMELHO))
        return -1;
    int esquerda = verificarNo(no->esquerda, no, minimo, no->chave);
    int direita = verificarNo(no->direita, no, no->chave, maximo);
    if (esquerda < 0 || esquerda != direita)
        return -1;
    return esquerda + (no->cor == PRETO);
}

int verificarPropriedades(No *raiz) { return obterCor(raiz) == PRETO && verificarNo(raiz, NULL, LLONG_MIN, LLONG_MAX) >= 0; }

void exibirEmOrdem(No *no)
{
    if (no)
    {
        exibirEmOrdem(no->esquerda);
        printf("%d ", no->chave);
        exibirEmOrdem(no->direita);
    }
}

void exibirArvore(No *no, int nivel)
{
    if (!no)
        return;
    exibirArvore(no->direita, nivel + 1);
    printf("%*s%d[%c]\n", nivel * 4, "", no->chave, no->cor == PRETO ? 'P' : 'V');
    exibirArvore(no->esquerda, nivel + 1);
}

void liberarArvore(No *no)
{
    if (no)
    {
        liberarArvore(no->esquerda);
        liberarArvore(no->direita);
        free(no);
    }
}

int compararArvores(No *a, No *b)
{
    if (!a || !b)
        return a == b;
    return a->chave == b->chave && a->cor == b->cor && compararArvores(a->esquerda, b->esquerda) && compararArvores(a->direita, b->direita);
}
