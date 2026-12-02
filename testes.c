#include "arvore_rubro_negra.h"
#include "persistencia.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <time.h>

static void testarOperacoes(void)
{
    Arvore arvore = {0};
    int chaves[] = {50, 20, 70, 10, 30, 60, 80, 25, 27, 26, INT_MIN, INT_MAX, -2};
    assert(verificarPropriedades(arvore.raiz));
    for (size_t i = 0; i < sizeof chaves / sizeof *chaves; i++)
    {
        assert(inserirChave(&arvore, chaves[i]) == 1);
        assert(verificarPropriedades(arvore.raiz));
    }
    assert(inserirChave(&arvore, 50) == 0);
    assert(inserirChave(&arvore, -1) == -2);
    assert(encontrarMenor(arvore.raiz)->chave == INT_MIN);
    assert(encontrarMaior(arvore.raiz)->chave == INT_MAX);
    assert(contarNos(arvore.raiz) == sizeof chaves / sizeof *chaves);
    for (size_t i = 0; i < sizeof chaves / sizeof *chaves; i++)
    {
        assert(buscarChave(arvore.raiz, chaves[i]));
        assert(removerChave(&arvore, chaves[i]));
        assert(!buscarChave(arvore.raiz, chaves[i]));
        assert(verificarPropriedades(arvore.raiz));
    }
    assert(!arvore.raiz && !removerChave(&arvore, 50));
    puts("OK: operacoes basicas e extremos de int.");
}
static void testarAleatorio(void)
{
    Arvore arvore = {0};
    int presentes[1000] = {0};
    srand(42);
    for (int i = 0; i < 50000; i++)
    {
        int chave = rand() % 1000;
        if (rand() % 2)
        {
            assert(inserirChave(&arvore, chave) == !presentes[chave]);
            presentes[chave] = 1;
        }
        else
        {
            assert(removerChave(&arvore, chave) == presentes[chave]);
            presentes[chave] = 0;
        }
        assert(verificarPropriedades(arvore.raiz));
        assert((buscarChave(arvore.raiz, chave) != NULL) == presentes[chave]);
        if (i % 100 == 0)
            for (int j = 0; j < 1000; j++)
                assert((buscarChave(arvore.raiz, j) != NULL) == presentes[j]);
    }
    liberarArvore(arvore.raiz);
    puts("OK: 50.000 operacoes aleatorias com validacao.");
}
static void testarPersistencia(void)
{
    Arvore original = {0}, copia = {0};
    const char *arquivo = "teste_arvore_temporario.bin";
    for (int i = 0; i < 10000; i++)
        assert(inserirChave(&original, i) == 1);
    assert(salvarArvore(&original, arquivo));
    assert(carregarArvore(&copia, arquivo));
    assert(compararArvores(original.raiz, copia.raiz));
    assert(verificarPropriedades(copia.raiz));
    assert(calcularAltura(original.raiz) == calcularAltura(copia.raiz));
    FILE *invalido = fopen(arquivo, "wb");
    assert(invalido);
    int chave = 123;
    assert(fwrite(&chave, sizeof chave, 1, invalido) == 1);
    fclose(invalido);
    assert(!carregarArvore(&copia, arquivo));
    assert(compararArvores(original.raiz, copia.raiz));
    liberarArvore(original.raiz);
    liberarArvore(copia.raiz);
    original = (Arvore){0};
    copia = (Arvore){0};
    assert(salvarArvore(&original, arquivo));
    assert(carregarArvore(&copia, arquivo));
    assert(!copia.raiz);
    remove(arquivo);
    puts("OK: persistencia de 10.000 nos, arquivo truncado e arvore vazia.");
}
int main(void)
{
    testarOperacoes();
    testarAleatorio();
    testarPersistencia();
    puts("Todos os testes passaram.");
    return 0;
}
