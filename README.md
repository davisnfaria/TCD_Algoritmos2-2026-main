# TCD - Algoritmos de Busca e Ordenação

Trabalho de Conclusão de Disciplina - Algoritmos II

## Descrição

Programa em C que carrega uma lista de números inteiros de um arquivo de texto
e permite ao usuário realizar buscas (linear e binária) e ordenações com seis
algoritmos diferentes (Insertion, Bubble, Selection, Merge, Quick e Introsort).
O programa também gera o relatório de desempenho `log.txt` e a tabela comparativa
`tabela_comparativa.csv`, com as médias de 5 execuções de cada algoritmo para os
12 arquivos de teste.

## Arquivos do Projeto

```
TCD_Alg2/
├── main.c                  -> menu principal e controle do programa
├── arquivo.c/.h            -> carrega e salva arquivos de dados
├── busca.c/.h              -> busca linear e binária
├── ordenacao.c/.h          -> insertion, bubble, selection, merge, quick e introsort
├── log.c/.h                -> gera o relatório log.txt e a tabela comparativa
├── utils.c/.h              -> funções auxiliares (copiar vetor, verificar ordenação)
├── arquivos_teste/         -> os 12 arquivos de teste (crescente, decrescente e desordenado)
├── dados.txt               -> arquivo de exemplo para testar o programa
├── log.txt                 -> gerado pela opção 4
├── tabela_comparativa.csv  -> gerado pela opção 5
└── README.md
```

## Como Compilar

**Este projeto usa a biblioteca `windows.h` para medir o tempo com alta
precisão. Por isso, ele só compila e roda no Windows, com o GCC (MinGW).**

No PowerShell ou CMD, dentro da pasta do projeto:

```
gcc -o tcd.exe main.c arquivo.c busca.c ordenacao.c log.c utils.c -Wall
```

## Como Executar

```
.\tcd.exe
```

Para a opção 5 funcionar, a pasta `arquivos_teste/` precisa estar na mesma pasta
do `tcd.exe`.

## Como Usar

### Fluxo completo de uma sessão

O exemplo abaixo usa `dados.txt` (20 elementos), cobrindo as principais
funcionalidades do programa.

```
==========================================
   TCD - Algoritmos de Busca e Ordenacao
==========================================

--- Menu Principal ---
1. Carregar arquivo de dados
2. Buscar elemento (linear ou binaria)
3. Ordenar dados (Insert., Bubble, Selection, Merge, Quick, Introsort)
4. Gerar relatorio (Log)
5. Gerar tabela comparativa (12 arquivos)
6. Sair
Escolha: 1
Digite o nome do arquivo (na pasta corrente): dados.txt
Arquivo 'dados.txt' carregado com sucesso! (20 elementos)

--- Menu Principal ---
...
Escolha: 2

=== Submenu de Busca ===
1. Busca Linear
2. Busca Binaria
3. Voltar
Escolha: 1
Digite o elemento a buscar: 42
Elemento 42 encontrado na posicao 0.
Tempo: 0.000000012 s

=== Submenu de Busca ===
...
Escolha: 2
Digite o elemento a buscar: 42
O vetor nao esta ordenado.
Deseja ordenar agora com Quick Sort para prosseguir? (s/n): s
Vetor ordenado.
Elemento 42 encontrado na posicao 10.
Tempo: 0.000000004 s

=== Submenu de Busca ===
...
Escolha: 3

--- Menu Principal ---
...
Escolha: 3

=== Submenu de Ordenacao ===
1. Insertion Sort
2. Bubble Sort
3. Selection Sort
4. Merge Sort
5. Quick Sort
6. Introsort (EXTRA)
7. Voltar
Escolha: 6
Executando Introsort (EXTRA)...
Ordenacao concluida!
Deseja salvar o vetor ordenado em um arquivo? (s/n): s
Digite o nome do arquivo de saida: saida_ordenada.txt
Vetor salvo em 'saida_ordenada.txt'.

=== Submenu de Ordenacao ===
...
Escolha: 7

--- Menu Principal ---
...
Escolha: 4
Gerando relatorio...
Medindo Insertion Sort...
Medindo Bubble Sort...
Medindo Selection Sort...
Medindo Merge Sort...
Medindo Quick Sort...
Medindo Introsort...
Medindo Busca Linear...
Medindo Busca Binaria...
Relatorio salvo em 'log.txt'.

--- Menu Principal ---
...
Escolha: 5
Gerando tabela com 12 arquivos (pode demorar muito)...
Tabela salva em tabela_comparativa.csv

--- Menu Principal ---
...
Escolha: 6
Encerrando o programa...
Ate logo!
```

### Observações importantes

- **Opção 1** deve ser executada antes das opções 2 e 3.
- **Opção 4** só está disponível após executar pelo menos uma busca ou ordenação.
- **Opção 5** não depende do arquivo carregado: lê os 12 arquivos de `arquivos_teste/`
  diretamente. Ela pode levar muitas horas, porque os algoritmos quadráticos
  (Bubble, Insertion e Selection) são lentos nos arquivos de 1.000.000 elementos.
- **Opção 6** libera toda a memória alocada e encerra.
- Se tentar usar busca binária em vetor desordenado, o programa oferece ordenar
  na hora. Se recusar, a busca é cancelada.
- Após cada ordenação, o programa pergunta se deseja salvar o vetor em arquivo.
- Os arquivos `log.txt` e `tabela_comparativa.csv` são sobrescritos a cada vez que
  as opções 4 e 5 são executadas.

### Detalhes de cada opção

**Opção 1 - Carregar arquivo de dados**
Informe o nome do arquivo, com o caminho a partir da pasta do programa (por
exemplo, `arquivos_teste/desordenado_1000.txt`). Cada linha do arquivo deve
conter um número inteiro. O vetor é alocado dinamicamente conforme o arquivo é lido.

**Opção 2 - Buscar elemento**
Submenu com Busca Linear (funciona em qualquer vetor) e Busca Binária (exige
vetor ordenado). O tempo é exibido com 9 casas decimais e é a média de 10.000
repetições da busca.

**Opção 3 - Ordenar dados**
Submenu com os 6 algoritmos. Cada ordenação é feita sobre uma cópia, e o vetor
principal só é atualizado com o resultado. A opção de salvar em arquivo é
oferecida após cada ordenação.

**Opção 4 - Gerar relatório**
Para cada algoritmo de ordenação, executa 5 vezes sobre uma cópia do vetor
original, anota o tempo de cada execução e registra a média aritmética em
`log.txt`. Também registra as médias das buscas e a justificativa do algoritmo extra.

**Opção 5 - Gerar tabela comparativa**
Lê cada um dos 12 arquivos de `arquivos_teste/`, executa cada algoritmo de
ordenação 5 vezes e grava em `tabela_comparativa.csv` uma linha por arquivo,
com a média de cada algoritmo. O CSV usa ponto e vírgula como separador e
abre diretamente no Excel.

**Opção 6 - Sair**
Libera toda a memória alocada e encerra.

## Formato do Arquivo de Entrada

Um número inteiro por linha, sem cabeçalho:

```
42
17
89
5
73
```

## Algoritmo Extra - Introsort

O algoritmo extra escolhido foi o **Introsort**.

Ele combina três algoritmos para garantir bom desempenho em qualquer situação:
- usa **Insertion Sort** para subarrays pequenos (menos de 16 elementos);
- usa **Quick Sort** com pivô no meio para o caso geral;
- cai para **Heap Sort** se a recursão ficar muito funda (evita O(n²)).

A profundidade máxima permitida é `2 * floor(log2(n))`. Por usar o elemento
do meio como pivô, ele se sai bem mesmo em vetores já ordenados, ao contrário
do Quick Sort clássico com pivô no final, que degenera nesses casos.
É o algoritmo que o C++ usa internamente no `std::sort()`.

## Tabela Comparativa de Desempenho

Média aritmética de 5 execuções por algoritmo, em segundos. Os valores são
gerados pela opção 5 em `tabela_comparativa.csv`.

Ambiente de teste: _preencher com CPU, memória e sistema operacional_

| Arquivo | Insertion | Bubble | Selection | Merge | Quick | Introsort |
|---------|-----------|--------|-----------|-------|-------|-----------|
| crescente_1000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| crescente_10000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| crescente_100000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| crescente_1000000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| decrescente_1000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| decrescente_10000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| decrescente_100000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| decrescente_1000000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| desordenado_1000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| desordenado_10000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| desordenado_100000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |
| desordenado_1000000.txt | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ | _preencher_ |

## Feito Por

- Davi Faria