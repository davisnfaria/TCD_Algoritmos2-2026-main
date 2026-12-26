/*
 * log.c - Geracao do relatorio de desempenho e da tabela comparativa.
 *
 * Cada algoritmo de ordenacao e executado EXECUCOES (5) vezes sobre uma copia
 * nova do vetor original. Em cada execucao so o tempo da chamada ao algoritmo
 * e medido. Os 5 tempos sao guardados individualmente e calcula-se a media.
 */

#include "log.h"
#include "busca.h"
#include "ordenacao.h"
#include "arquivo.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>  /* QueryPerformanceCounter: timer de alta resolucao */

#define EXECUCOES   5      /* execucoes por algoritmo de ordenacao (exigido pelo trabalho) */
#define REP_BUSCA   10000  /* repeticoes para medir as buscas */
#define NUM_ALGS    6      /* insertion, bubble, selection, merge, quick, introsort */

typedef void (*FuncaoOrdenacao)(int[], int);

/* mede UMA execucao: copia o vetor original e cronometra so a chamada ao algoritmo */
static double medir_uma_vez(FuncaoOrdenacao f, int *original, int tamanho) {
  LARGE_INTEGER freq, ini, fim;
  int *copia = copiar_vetor(original, tamanho);
  if (copia == NULL)
    return -1.0;

  QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&ini);
  f(copia, tamanho);
  QueryPerformanceCounter(&fim);

  free(copia);
  return (double)(fim.QuadPart - ini.QuadPart) / freq.QuadPart;
}

/* executa EXECUCOES vezes, guarda cada tempo em tempos[] e devolve a media */
static double medir_media(FuncaoOrdenacao f, int *original, int tamanho, double tempos[]) {
  double soma = 0.0;
  int i;

  for (i = 0; i < EXECUCOES; i++) {
    tempos[i] = medir_uma_vez(f, original, tamanho);
    soma += tempos[i];
  }
  return soma / EXECUCOES;
}

/* escreve no arquivo as execucoes individuais de um algoritmo e a media */
static void escrever_ordenacao(FILE *arq, char *nome, double tempos[], double media) {
  int i;

  fprintf(arq, "  %s:\n", nome);
  for (i = 0; i < EXECUCOES; i++)
    fprintf(arq, "      execucao %d: %.9f s (%.4f ms)\n", i + 1, tempos[i], tempos[i] * 1000.0);
  fprintf(arq, "      media      : %.9f s (%.4f ms)\n", media, media * 1000.0);
}

double medir_tempo_linear(int *vetor, int tamanho, int elemento) {
  int i;
  LARGE_INTEGER freq, inicio, fim;

  QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&inicio);
  for (i = 0; i < REP_BUSCA; i++)
    busca_linear(vetor, tamanho, elemento);
  QueryPerformanceCounter(&fim);

  return (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart / REP_BUSCA;
}

double medir_tempo_binaria(int *vetor_ord, int tamanho, int elemento) {
  int i;
  LARGE_INTEGER freq, inicio, fim;

  QueryPerformanceFrequency(&freq);
  QueryPerformanceCounter(&inicio);
  for (i = 0; i < REP_BUSCA; i++)
    busca_binaria(vetor_ord, tamanho, elemento);
  QueryPerformanceCounter(&fim);

  return (double)(fim.QuadPart - inicio.QuadPart) / freq.QuadPart / REP_BUSCA;
}

/* relatorio completo (opcao 4): tempos de cada execucao, medias e buscas */
void gerar_log(int *vetor, int tamanho, char *nome_arquivo) {
  FILE *arq;
  double tempos_insertion[EXECUCOES], tempos_bubble[EXECUCOES];
  double tempos_selection[EXECUCOES], tempos_merge[EXECUCOES];
  double tempos_quick[EXECUCOES], tempos_intro[EXECUCOES];
  double t_insertion, t_bubble, t_selection, t_merge, t_quick, t_intro;
  double t_linear, t_binaria;
  int *vetor_ord;
  int elemento, pos_linear, pos_binaria;
  time_t agora;
  struct tm *tm_info;
  char data_hora[64];

  time(&agora);
  tm_info = localtime(&agora);
  strftime(data_hora, sizeof(data_hora), "%d/%m/%Y %H:%M:%S", tm_info);

  vetor_ord = copiar_vetor(vetor, tamanho);
  if (vetor_ord == NULL) {
    printf("Erro ao alocar memoria para o log.\n");
    return;
  }
  quick_sort(vetor_ord, tamanho);

  elemento = vetor[tamanho / 2];
  pos_linear = busca_linear(vetor, tamanho, elemento);
  pos_binaria = busca_binaria(vetor_ord, tamanho, elemento);

  printf("Medindo Insertion Sort...\n");
  t_insertion = medir_media(insertion_sort, vetor, tamanho, tempos_insertion);
  printf("Medindo Bubble Sort...\n");
  t_bubble = medir_media(bubble_sort, vetor, tamanho, tempos_bubble);
  printf("Medindo Selection Sort...\n");
  t_selection = medir_media(selection_sort, vetor, tamanho, tempos_selection);
  printf("Medindo Merge Sort...\n");
  t_merge = medir_media(merge_sort, vetor, tamanho, tempos_merge);
  printf("Medindo Quick Sort...\n");
  t_quick = medir_media(quick_sort, vetor, tamanho, tempos_quick);
  printf("Medindo Introsort...\n");
  t_intro = medir_media(introsort, vetor, tamanho, tempos_intro);

  printf("Medindo Busca Linear...\n");
  t_linear = medir_tempo_linear(vetor, tamanho, elemento);
  printf("Medindo Busca Binaria...\n");
  t_binaria = medir_tempo_binaria(vetor_ord, tamanho, elemento);

  free(vetor_ord);

  arq = fopen(nome_arquivo, "w");
  if (arq == NULL) {
    printf("Erro ao criar %s\n", nome_arquivo);
    return;
  }

  fprintf(arq, "=== Relatorio de Desempenho ===\n");
  fprintf(arq, "Data/Hora         : %s\n", data_hora);
  fprintf(arq, "Tamanho do vetor  : %d elementos\n", tamanho);
  fprintf(arq, "Execucoes         : %d por algoritmo de ordenacao (media aritmetica)\n", EXECUCOES);
  fprintf(arq, "Elemento buscado  : %d\n\n", elemento);

  fprintf(arq, "-------------------------------\n");
  fprintf(arq, "Ordenacao (tempos de cada execucao e media):\n");
  fprintf(arq, "-------------------------------\n");
  escrever_ordenacao(arq, "Insertion Sort", tempos_insertion, t_insertion);
  escrever_ordenacao(arq, "Bubble Sort", tempos_bubble, t_bubble);
  escrever_ordenacao(arq, "Selection Sort", tempos_selection, t_selection);
  escrever_ordenacao(arq, "Merge Sort", tempos_merge, t_merge);
  escrever_ordenacao(arq, "Quick Sort", tempos_quick, t_quick);
  escrever_ordenacao(arq, "Introsort [EXTRA]", tempos_intro, t_intro);

  fprintf(arq, "\n-------------------------------\n");
  fprintf(arq, "Busca (tempo medio, elemento: %d):\n", elemento);
  fprintf(arq, "-------------------------------\n");
  fprintf(arq, "  Busca Linear  : %.9f s (%.4f ms)  ->  ", t_linear, t_linear * 1000.0);
  if (pos_linear >= 0)
    fprintf(arq, "encontrado na posicao %d (vetor original)\n", pos_linear);
  else
    fprintf(arq, "nao encontrado\n");
  fprintf(arq, "  Busca Binaria : %.9f s (%.4f ms)  ->  ", t_binaria, t_binaria * 1000.0);
  if (pos_binaria >= 0)
    fprintf(arq, "encontrado na posicao %d (vetor ordenado)\n", pos_binaria);
  else
    fprintf(arq, "nao encontrado\n");

  fclose(arq);
}

/* tabela comparativa (opcao 5): uma linha por arquivo, uma coluna por algoritmo,
   com a media de EXECUCOES execucoes. CSV separado por ponto e virgula. */
void gerar_tabela_comparativa(char *arquivos[], int qtd, char *saida) {
  FILE *f;
  int i, a, tamanho;
  int *vetor;
  double tempos[EXECUCOES];
  double medias[NUM_ALGS];
  FuncaoOrdenacao algs[NUM_ALGS] = {insertion_sort, bubble_sort, selection_sort,
                                    merge_sort, quick_sort, introsort};
  char *nomes[NUM_ALGS] = {"Insertion", "Bubble", "Selection", "Merge", "Quick", "Introsort"};

  f = fopen(saida, "w");
  if (f == NULL) {
    printf("Erro ao criar %s\n", saida);
    return;
  }

  fprintf(f, "Arquivo;Elementos");
  for (a = 0; a < NUM_ALGS; a++)
    fprintf(f, ";%s (s)", nomes[a]);
  fprintf(f, "\n");

  for (i = 0; i < qtd; i++) {
    if (carregar_arquivo(arquivos[i], &vetor, &tamanho) != 0) {
      printf("Erro ao carregar %s\n", arquivos[i]);
      continue;
    }
    printf("Processando %s...\n", arquivos[i]);

    for (a = 0; a < NUM_ALGS; a++)
      medias[a] = medir_media(algs[a], vetor, tamanho, tempos);

    fprintf(f, "%s;%d", arquivos[i], tamanho);
    for (a = 0; a < NUM_ALGS; a++)
      fprintf(f, ";%.9f", medias[a]);
    fprintf(f, "\n");

    free(vetor);
  }

  fclose(f);
  printf("Tabela salva em %s\n", saida);
}