/*
 * main.c - Menu principal e controle do programa
 *
 * Fluxo: carregar arquivo (op.1) > buscar/ordenar (op.2/3) > log (op.4)
 *        > tabela comparativa (op.5) > sair (op.6).
 */

#include "arquivo.h"
#include "busca.h"
#include "log.h"
#include "ordenacao.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>  /* QueryPerformanceCounter para timer de alta resolucao */

#define NUM_ARQUIVOS 12

/* os 12 arquivos de teste, na pasta arquivos_teste/ */
char *arquivos_teste[NUM_ARQUIVOS] = {
  "arquivos_teste/crescente_1000.txt",
  "arquivos_teste/crescente_10000.txt",
  "arquivos_teste/crescente_100000.txt",
  "arquivos_teste/crescente_1000000.txt",
  "arquivos_teste/decrescente_1000.txt",
  "arquivos_teste/decrescente_10000.txt",
  "arquivos_teste/decrescente_100000.txt",
  "arquivos_teste/decrescente_1000000.txt",
  "arquivos_teste/desordenado_1000.txt",
  "arquivos_teste/desordenado_10000.txt",
  "arquivos_teste/desordenado_100000.txt",
  "arquivos_teste/desordenado_1000000.txt"
};

/* descarta os caracteres que sobram no buffer de entrada apos um scanf.
   Eh necessario porque scanf deixa o '\n' no buffer, o que faria a proxima
   leitura de char (como 's'/'n') capturar esse '\n' em vez da resposta real */
void limpar_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

/* Submenu de busca: busca linear e binaria no vetor carregado.
   Pra cada busca, repete 10000 vezes e calcula a media para ter precisao. */
void menu_busca(int *vetor, int tamanho) {
  int opcao, elemento;
  LARGE_INTEGER freq, inicio, fim;
  double tempo;

  QueryPerformanceFrequency(&freq);

  do {
    printf("\n=== Submenu de Busca ===\n");
    printf("1. Busca Linear\n");
    printf("2. Busca Binaria\n");
    printf("3. Voltar\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    limpar_buffer();

    if (opcao == 3)
      break;

    if (opcao < 1 || opcao > 2) {
      printf("Opcao invalida.\n");
      continue;
    }

    printf("Digite o elemento a buscar: ");
    scanf("%d", &elemento);
    limpar_buffer();

    if (opcao == 1) {
      int i, pos;

      QueryPerformanceCounter(&inicio);
      for (i = 0; i < 10000; i++)
        busca_linear(vetor, tamanho, elemento);
      QueryPerformanceCounter(&fim);
      tempo = (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart / 10000;

      pos = busca_linear(vetor, tamanho, elemento);
      if (pos >= 0)
        printf("Elemento %d encontrado na posicao %d.\n", elemento, pos);
      else
        printf("Elemento %d nao encontrado.\n", elemento);
      printf("Tempo: %.9f s\n", tempo);

    } else {
      int i, pos;
      char resposta;

      /* busca binaria exige vetor ordenado, se nao estiver, oferecer ordenacao */
      if (!verificar_ordenacao(vetor, tamanho)) {
        printf("O vetor nao esta ordenado.\n");
        printf("Deseja ordenar agora com Quick Sort para prosseguir? (s/n): ");
        scanf("%c", &resposta);
        limpar_buffer();
        if (resposta == 's' || resposta == 'S') {
          quick_sort(vetor, tamanho);
          printf("Vetor ordenado.\n");
        } else {
          printf("Busca Binaria cancelada.\n");
          continue;
        }
      }

      QueryPerformanceCounter(&inicio);
      for (i = 0; i < 10000; i++)
        busca_binaria(vetor, tamanho, elemento);
      QueryPerformanceCounter(&fim);
      tempo = (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart / 10000;

      pos = busca_binaria(vetor, tamanho, elemento);
      if (pos >= 0)
        printf("Elemento %d encontrado na posicao %d.\n", elemento, pos);
      else
        printf("Elemento %d nao encontrado.\n", elemento);
      printf("Tempo: %.9f s\n", tempo);
    }

  } while (1);
}

/* Submenu de ordenacao: executa o algoritmo escolhido sobre uma COPIA do vetor,
   pergunta se quer salvar e atualiza o vetor principal com o resultado. */
void menu_ordenacao(int *vetor, int tamanho) {
  int opcao, k;
  int *copia;
  char nome_arquivo[256];
  char resposta;

  do {
    printf("\n=== Submenu de Ordenacao ===\n");
    printf("1. Insertion Sort\n");
    printf("2. Bubble Sort\n");
    printf("3. Selection Sort\n");
    printf("4. Merge Sort\n");
    printf("5. Quick Sort\n");
    printf("6. Introsort (EXTRA)\n");
    printf("7. Voltar\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    limpar_buffer();

    if (opcao == 7)
      break;

    if (opcao < 1 || opcao > 6) {
      printf("Opcao invalida.\n");
      continue;
    }

    copia = copiar_vetor(vetor, tamanho);
    if (copia == NULL) {
      printf("Erro ao copiar vetor.\n");
      continue;
    }

    switch (opcao) {
    case 1:
      printf("Executando Insertion Sort...\n");
      insertion_sort(copia, tamanho);
      break;
    case 2:
      printf("Executando Bubble Sort...\n");
      bubble_sort(copia, tamanho);
      break;
    case 3:
      printf("Executando Selection Sort...\n");
      selection_sort(copia, tamanho);
      break;
    case 4:
      printf("Executando Merge Sort...\n");
      merge_sort(copia, tamanho);
      break;
    case 5:
      printf("Executando Quick Sort...\n");
      quick_sort(copia, tamanho);
      break;
    case 6:
      printf("Executando Introsort (EXTRA)...\n");
      introsort(copia, tamanho);
      break;
    }

    printf("Ordenacao concluida!\n");

    printf("Deseja salvar o vetor ordenado em um arquivo? (s/n): ");
    scanf("%c", &resposta);
    limpar_buffer();

    if (resposta == 's' || resposta == 'S') {
      printf("Digite o nome do arquivo de saida: ");
      scanf("%s", nome_arquivo);
      limpar_buffer();

      if (salvar_vetor(nome_arquivo, copia, tamanho) == 0)
        printf("Vetor salvo em '%s'.\n", nome_arquivo);
      else
        printf("Erro ao salvar o vetor.\n");
    }

    for (k = 0; k < tamanho; k++)
      vetor[k] = copia[k];
    free(copia);

  } while (1);
}

int main() {
  int *vetor = NULL;
  int tamanho = 0;
  int carregado = 0; /* 1 apos carregar um arquivo com sucesso */
  int rodou = 0;     /* 1 apos executar uma busca ou ordenacao, habilita o log */
  int opcao;
  char nome_arquivo[256];

  printf("==========================================\n");
  printf("   TCD - Algoritmos de Busca e Ordenacao  \n");
  printf("==========================================\n");

  do {
    printf("\n--- Menu Principal ---\n");
    printf("1. Carregar arquivo de dados\n");
    printf("2. Buscar elemento (linear ou binaria)\n");
    printf("3. Ordenar dados (Insert., Bubble, Selection, Merge, Quick, Introsort)\n");
    printf("4. Gerar relatorio (Log)\n");
    printf("5. Gerar tabela comparativa (12 arquivos)\n");
    printf("6. Sair\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    limpar_buffer();

    switch (opcao) {
    case 1:
      if (vetor != NULL) {
        free(vetor);
        vetor = NULL;
        tamanho = 0;
      }
      printf("Digite o nome do arquivo (na pasta corrente): ");
      scanf("%s", nome_arquivo);
      limpar_buffer();

      if (carregar_arquivo(nome_arquivo, &vetor, &tamanho) == 0) {
        printf("Arquivo '%s' carregado com sucesso! (%d elementos)\n", nome_arquivo, tamanho);
        carregado = 1;
        rodou = 0;
      } else {
        printf("Erro ao carregar o arquivo '%s'.\n", nome_arquivo);
        carregado = 0;
      }
      break;

    case 2:
      if (!carregado) {
        printf("Carregue um arquivo primeiro (opcao 1).\n");
        break;
      }
      menu_busca(vetor, tamanho);
      rodou = 1;
      break;

    case 3:
      if (!carregado) {
        printf("Carregue um arquivo primeiro (opcao 1).\n");
        break;
      }
      menu_ordenacao(vetor, tamanho);
      rodou = 1;
      break;

    case 4:
      if (!rodou) {
        printf("Execute algum algoritmo antes de gerar o relatorio.\n");
        break;
      }
      printf("Gerando relatorio...\n");
      gerar_log(vetor, tamanho, "log.txt");
      printf("Relatorio salvo em 'log.txt'.\n");
      break;

    case 5:
      /* nao depende do vetor carregado: cada arquivo da lista eh lido do disco */
      printf("Gerando tabela com %d arquivos (pode demorar muito)...\n", NUM_ARQUIVOS);
      gerar_tabela_comparativa(arquivos_teste, NUM_ARQUIVOS, "tabela_comparativa.csv");
      break;

    case 6:
      printf("Encerrando o programa...\n");
      break;

    default:
      printf("Opcao invalida. Tente novamente.\n");
      break;
    }

  } while (opcao != 6);

  if (vetor != NULL) {
    free(vetor);
    vetor = NULL;
  }

  printf("Ate logo!\n");
  return 0;
}