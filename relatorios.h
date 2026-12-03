#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "entidades.h"
#include "historico.h"
#include "bst.h"
#include "heap.h"

#define POR_CODIGO 1
#define POR_VALOR 2

#define INSERTION_SORT 1
#define MERGE_SORT 2

/*
 * Funcao: insertion_sort
 * Complexidade Temporal: O(n^2) pior caso
 * Descricao: Ordena os pedidos pelo criterio escolhido,
 * utilizando o algoritmo Insertion Sort (RF11).
 */
void insertion_sort(PedidoEntrega dados[], int n, int criterio);


/*
 * Funcao: merge_sort
 * Complexidade Temporal: O(n log n) pior caso
 * Descricao: Ordena os pedidos pelo criterio escolhido,
 * utilizando o algoritmo Merge Sort (RF11).
 * Retorna 1 em caso de sucesso ou 0 em caso de falha na alocacao auxiliar.
 */
int merge_sort(PedidoEntrega dados[], int inicio, int fim, int criterio);


/*
 * Funcao: gerar_relatorio
 * Complexidade Temporal: O(n^2) pior caso com Insertion Sort / O(n log n) com Merge Sort
 * Descricao: Gera um relatorio dos pedidos processados,
 * ordenando uma copia do historico por codigo de
 * rastreio ou valor, sem alterar os dados originais (RF11).
 */
void gerar_relatorio(Historico *h, int criterio, int algoritmo);


/*
 * Funcao: comparar_algoritmos
 * Complexidade Temporal: O(N^2) pior caso em funcao do volume maximo N (N = 100, 1000, 10000)
 * Descricao: Compara o desempenho do Insertion Sort e
 * Merge Sort utilizando copias identicas dos pedidos,
 * contabilizando tempo, comparacoes e movimentacoes para
 * N = 100, 1000 e 10000 elementos (RF12).
 */
void comparar_algoritmos(Historico *h);


/*
 * Funcao: carga_inicial
 * Complexidade Temporal: O(p(P + p) + q(H + M + log(H + q))) pior caso
 * (onde P = pontos previos, H = pendentes no heap, M = itens no historico,
 * p = novos pontos, q = novos pedidos; em estruturas vazias: O(p^2 + q^2)).
 * Descricao: Cadastra automaticamente pontos de entrega
 * e pedidos aleatorios com codigos de rastreio unicos e ordem FIFO global
 * na BST e no Heap para testes de estresse (RF13).
 */
void carga_inicial(NoBST **raiz, Heap *heap, Historico *historico,
                   unsigned long *ordem_atual, int qtd_pontos, int qtd_pedidos);


#endif