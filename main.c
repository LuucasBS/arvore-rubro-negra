#include "arvore_rubro_negra.h"
#include "persistencia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

static int lerLinha(char *texto, size_t tamanho)
{
    if (!fgets(texto, (int)tamanho, stdin))
        return 0;
    char *quebra = strchr(texto, '\n');
    if (quebra)
        *quebra = '\0';
    else if (!feof(stdin))
    {
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF)
        {
        }
        return -1;
    }
    return 1;
}
static int lerInteiro(const char *mensagem, int *valor)
{
    char texto[128];
    for (;;)
    {
        printf("%s", mensagem);
        fflush(stdout);
        int leitura = lerLinha(texto, sizeof texto);
        if (!leitura)
            return 0;
        if (leitura > 0)
        {
            char *fim;
            errno = 0;
            long numero = strtol(texto, &fim, 10);
            if (fim != texto && errno == 0 && numero >= INT_MIN && numero <= INT_MAX)
            {
                while (isspace((unsigned char)*fim))
                    fim++;
                if (!*fim)
                {
                    *valor = (int)numero;
                    return 1;
                }
            }
        }
        puts("Digite um numero inteiro valido.");
    }
}

static void exibirMenu(void)
{
    puts("\n===== ARVORE RUBRO-NEGRA =====\n1. Inserir chave\n2. Buscar chave\n3. Remover chave\n4. Exibir em-ordem\n5. Exibir arvore (indentada)\n6. Minimo e Maximo\n7. Altura e numero de nos\n8. Verificar propriedades\n9. Salvar em arquivo binario\n10. Carregar de arquivo binario\n0. Sair\n==============================");
}

int main(void)
{
    Arvore arvore = {0};
    int opcao, chave;
    char nomeArquivo[512];
    for (;;)
    {
        exibirMenu();
        if (!lerInteiro("Escolha uma opcao: ", &opcao) || opcao == 0)
            break;
        if (opcao >= 1 && opcao <= 3 && !lerInteiro("Chave: ", &chave))
            break;
        switch (opcao)
        {
        case 1:
        {
            int resultado = inserirChave(&arvore, chave);
            puts(resultado == 1 ? "Chave inserida." : resultado == 0 ? "Chave ja existe."
                                                  : resultado == -2  ? "Chave -1 reservada para persistencia."
                                                                     : "Memoria insuficiente.");
            break;
        }
        case 2:
            puts(buscarChave(arvore.raiz, chave) ? "Chave encontrada." : "Chave nao encontrada.");
            break;
        case 3:
            puts(removerChave(&arvore, chave) ? "Chave removida." : "Chave nao encontrada.");
            break;
        case 4:
            if (!arvore.raiz)
                puts("Arvore vazia.");
            else
            {
                exibirEmOrdem(arvore.raiz);
                puts("");
            }
            break;
        case 5:
            if (!arvore.raiz)
                puts("Arvore vazia.");
            else
                exibirArvore(arvore.raiz, 0);
            break;
        case 6:
            if (!arvore.raiz)
                puts("Arvore vazia.");
            else
                printf("Minimo: %d | Maximo: %d\n", encontrarMenor(arvore.raiz)->chave, encontrarMaior(arvore.raiz)->chave);
            break;
        case 7:
            printf("Altura: %d | Numero de nos: %zu\n", calcularAltura(arvore.raiz), contarNos(arvore.raiz));
            break;
        case 8:
            puts(verificarPropriedades(arvore.raiz) ? "Arvore valida: as cinco propriedades sao satisfeitas." : "Arvore invalida.");
            break;
        case 9:
        case 10:
        {
            printf("Nome do arquivo: ");
            fflush(stdout);
            int leitura = lerLinha(nomeArquivo, sizeof nomeArquivo);
            if (!leitura)
                goto encerrar;
            if (leitura < 0 || !*nomeArquivo)
            {
                puts("Nome invalido.");
                break;
            }
            int sucesso = opcao == 9 ? salvarArvore(&arvore, nomeArquivo) : carregarArvore(&arvore, nomeArquivo);
            puts(sucesso ? (opcao == 9 ? "Arvore salva." : "Arvore carregada.") : "Falha na operacao com o arquivo.");
            break;
        }
        default:
            puts("Opcao invalida.");
        }
    }

encerrar:
    liberarArvore(arvore.raiz);
    return 0;
}
