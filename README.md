# Trabalho final — Árvore Rubro-Negra em C

Implementação em C11, usando somente a biblioteca padrão. Os nomes próprios das funções e variáveis estão em português, sem acentos para facilitar a compilação (exceto o ponto de entrada obrigatório `main` e funções da biblioteca padrão).

## Compilar e executar (Linux)

```sh
make
./programa
make testar
make medir
```

Sem Makefile: `gcc -std=c11 -Wall -Wextra -Wpedantic main.c arvore_rubro_negra.c persistencia.c -o programa`.

Os três executáveis têm pontos de entrada separados: não compile todos os arquivos .c em um único executável.

## Menu e demonstração

Insira 20, 10 e 30 usando a opção 1. Use as opções 4 e 5 para visualizar a árvore, 6 e 7 para consultar extremos e altura, 8 para verificar as propriedades. Salve com a opção 9 em `arvore.bin`, remova 20 com a opção 3 e recupere o estado anterior com a opção 10. A opção 0 libera a memória.

## Estruturas e decisões

- `No`: chave, cor, filho esquerdo, filho direito e pai.
- `Arvore`: raiz e contador de rotações.
- `NULL` é tratado como preto; a árvore vazia é válida.
- Altura em arestas: árvore vazia = -1; folha real = 0.
- Chave -1 reservada pelo formato binário; demais inteiros permitidos.
- Inserção: nó vermelho; tio vermelho implica recoloração; tio preto implica rotações conforme linha ou triângulo. Raiz sempre preta.
- Remoção: substituição por filho ou sucessor em ordem; se a cor removida era preta, corrigir a deficiência de preto usando o irmão e os sobrinhos. Os quatro casos são comentados no código, incluindo os casos espelhados.
- Busca, inserção e remoção: O(log n) na rubro-negra; ABB comum pode degenerar em O(n). Contagem, percursos, validação e persistência: O(n).

## Persistência

`serializarArvore` visita raiz, esquerda, direita. Cada nó real escreve dois `int` (chave e cor); cada NULL escreve apenas o inteiro -1. Exemplo: 20 preto, 10 e 30 vermelhos gera a sequência lógica `20 1 10 0 -1 -1 30 0 -1 -1`. Os valores são gravados em bytes via `fwrite`, não como texto. A leitura usa `fread` e reconstrói os nós, passando o pai como argumento. A árvore antiga só é substituída quando a leitura e a validação têm sucesso. O formato usa representação nativa de int, portanto não garante compatibilidade entre arquiteturas diferentes.

## Testes e experimentos

`make testar` verifica operações básicas, 50.000 operações aleatórias, persistência de 10.000 nós (forma, chaves, cores, altura e ponteiros de pai), arquivo truncado e árvore vazia.

`make medir` gera `resultados.csv` para N=1.000, 10.000 e 100.000, em ordem crescente e decrescente. Mede tempo de CPU médio em microssegundos por operação usando `clock()`. Inserções e buscas na ordem indicada; remoções na ordem inversa, igualmente nas duas árvores. Validação após cada fase, fora do intervalo cronometrado. Rotação média = rotações de inserção / N. A ABB usa operações iterativas para não estourar a pilha. A execução de N=100.000 pode ser bastante demorada devido à complexidade quadrática da sequência ordenada na ABB. Os tempos variam conforme hardware, compilador e carga do ambiente.


