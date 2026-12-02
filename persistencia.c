#include "persistencia.h"
#include <stdio.h>
#include <stdlib.h>

static int serializarArvore(FILE *arquivo, No *no)
{
    int chave = no ? no->chave : -1;
    if (fwrite(&chave, sizeof chave, 1, arquivo) != 1)
        return 0;
    if (!no)
        return 1;
    int cor = no->cor;
    return fwrite(&cor, sizeof cor, 1, arquivo) == 1 && serializarArvore(arquivo, no->esquerda) && serializarArvore(arquivo, no->direita);
}

int salvarArvore(const Arvore *arvore, const char *nomeArquivo)
{
    if (!verificarPropriedades(arvore->raiz))
        return 0;
    FILE *arquivo = fopen(nomeArquivo, "wb");
    if (!arquivo)
        return 0;
    int sucesso = serializarArvore(arquivo, arvore->raiz);
    if (fclose(arquivo) != 0)
        sucesso = 0;
    return sucesso;
}

static No *desserializarArvore(FILE *arquivo, No *pai, int *sucesso, int profundidade)
{
    int chave, cor;
    /* Uma rubro-negra com chaves int nao pode atingir essa profundidade. */
    if (profundidade > 2 * (int)(sizeof(int) * 8) + 2 || fread(&chave, sizeof chave, 1, arquivo) != 1)
    {
        *sucesso = 0;
        return NULL;
    }
    if (chave == -1)
        return NULL;
    if (fread(&cor, sizeof cor, 1, arquivo) != 1 || (cor != PRETO && cor != VERMELHO))
    {
        *sucesso = 0;
        return NULL;
    }
    No *no = malloc(sizeof *no);
    if (!no)
    {
        *sucesso = 0;
        return NULL;
    }
    *no = (No){chave, (Cor)cor, NULL, NULL, pai};
    no->esquerda = desserializarArvore(arquivo, no, sucesso, profundidade + 1);
    if (*sucesso)
        no->direita = desserializarArvore(arquivo, no, sucesso, profundidade + 1);
    return no;
}

int carregarArvore(Arvore *arvore, const char *nomeArquivo)
{
    FILE *arquivo = fopen(nomeArquivo, "rb");
    if (!arquivo)
        return 0;
    int sucesso = 1;
    No *raiz = desserializarArvore(arquivo, NULL, &sucesso, 0);
    if (fgetc(arquivo) != EOF || ferror(arquivo))
        sucesso = 0;
    if (fclose(arquivo) != 0)
        sucesso = 0;
    if (!sucesso || !verificarPropriedades(raiz))
    {
        liberarArvore(raiz);
        return 0;
    }

    liberarArvore(arvore->raiz);
    arvore->raiz = raiz;
    arvore->rotacoes = 0;
    return 1;
}
