#include "arvore_rubro_negra.h"
#include "arvore_binaria.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double calcularTempo(clock_t inicio, int quantidade) { return (double)(clock() - inicio) * 1000000.0 / CLOCKS_PER_SEC / quantidade; }
static int obterChave(int indice, int quantidade, int crescente) { return crescente ? indice + 1 : quantidade - indice; }

static void executarExperimento(int quantidade, int crescente, FILE *arquivo)
{
    Arvore arvore = {0};
    NoBinario *binaria = NULL;
    clock_t inicio;
    int validacoes = 0;
    double inserirRN, buscarRN, removerRN, inserirABB, buscarABB, removerABB;
    inicio = clock();
    for (int i = 0; i < quantidade; i++)
        if (inserirChave(&arvore, obterChave(i, quantidade, crescente)) != 1)
            exit(EXIT_FAILURE);
    inserirRN = calcularTempo(inicio, quantidade);
    validacoes += verificarPropriedades(arvore.raiz);
    int alturaRN = calcularAltura(arvore.raiz);
    size_t rotacoes = arvore.rotacoes;
    inicio = clock();
    for (int i = 0; i < quantidade; i++)
        if (!buscarChave(arvore.raiz, obterChave(i, quantidade, crescente)))
            exit(EXIT_FAILURE);
    buscarRN = calcularTempo(inicio, quantidade);
    validacoes += verificarPropriedades(arvore.raiz);
    inicio = clock();
    for (int i = 0; i < quantidade; i++)
        if (!removerChave(&arvore, obterChave(quantidade - 1 - i, quantidade, crescente)))
            exit(EXIT_FAILURE);
    removerRN = calcularTempo(inicio, quantidade);
    validacoes += verificarPropriedades(arvore.raiz) && !arvore.raiz;
    inicio = clock();

    for (int i = 0; i < quantidade; i++)
        if (inserirBinaria(&binaria, obterChave(i, quantidade, crescente)) != 1)
            exit(EXIT_FAILURE);
    inserirABB = calcularTempo(inicio, quantidade);
    int alturaABB = alturaBinaria(binaria);
    if (alturaABB < 0)
        exit(EXIT_FAILURE);
    inicio = clock();
    for (int i = 0; i < quantidade; i++)
        if (!buscarBinaria(binaria, obterChave(i, quantidade, crescente)))
            exit(EXIT_FAILURE);
    buscarABB = calcularTempo(inicio, quantidade);
    inicio = clock();
    for (int i = 0; i < quantidade; i++)
        if (!removerBinaria(&binaria, obterChave(quantidade - 1 - i, quantidade, crescente)))
            exit(EXIT_FAILURE);
    removerABB = calcularTempo(inicio, quantidade);
    fprintf(arquivo, "%d,%s,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%zu,%.6f,%d,3\n", quantidade, crescente ? "crescente" : "decrescente", alturaRN, alturaABB, inserirRN, inserirABB, buscarRN, buscarABB, removerRN, removerABB, rotacoes, (double)rotacoes / quantidade, validacoes);
    fflush(arquivo);
    printf("N=%d %s: altura RN=%d, ABB=%d, validacoes=%d/3\n", quantidade, crescente ? "crescente" : "decrescente", alturaRN, alturaABB, validacoes);
    fflush(stdout);
    if (validacoes != 3 || binaria)
        exit(EXIT_FAILURE);
}

int main(void)
{
    FILE *arquivo = fopen("resultados.csv", "w");
    if (!arquivo)
        return 1;
    fputs("n,ordem,altura_rn,altura_abb,insercao_rn_us,insercao_abb_us,busca_rn_us,busca_abb_us,remocao_rn_us,remocao_abb_us,rotacoes,rotacoes_por_insercao,validacoes_ok,validacoes_total\n", arquivo);
    int tamanhos[] = {1000, 10000, 100000};
    for (int i = 0; i < 3; i++)
        for (int crescente = 1; crescente >= 0; crescente--)
            executarExperimento(tamanhos[i], crescente, arquivo);
    return fclose(arquivo) != 0;
}
