#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "relatorios.h"

static long qtd_comparacoes = 0;
static long qtd_trocas = 0;

static int comparar_criterio(PedidoEntrega a, PedidoEntrega b, int criterio) {
    ++qtd_comparacoes;
    if (criterio == POR_CODIGO) {
        return (a.cod_rastreio > b.cod_rastreio) - (a.cod_rastreio < b.cod_rastreio);
    }
    if (criterio == POR_VALOR) {
        return (a.valor > b.valor) - (a.valor < b.valor);
    }
    return 0;
}

void insertion_sort(PedidoEntrega dados[], int n, int criterio) {
    if (dados == NULL || n <= 1) {
        return;
    }

    for (int i = 1; i < n; ++i) {
        PedidoEntrega chave = dados[i];
        int j = i - 1;

        while (j >= 0 && comparar_criterio(dados[j], chave, criterio) > 0) {
            dados[j + 1] = dados[j];
            ++qtd_trocas;
            --j;
        }
        dados[j + 1] = chave;
    }
}

static void intercalar(PedidoEntrega dados[], int inicio, int meio, int fim, int criterio) {
    int tam = fim - inicio + 1;
    PedidoEntrega *temp = malloc(tam * sizeof(PedidoEntrega));
    if (temp == NULL) {
        printf("Erro de alocacao de memoria no Merge Sort.\n");
        return;
    }

    int i = inicio;
    int j = meio + 1;
    int k = 0;

    while (i <= meio && j <= fim) {
        if (comparar_criterio(dados[i], dados[j], criterio) <= 0) {
            temp[k++] = dados[i++];
        } else {
            temp[k++] = dados[j++];
        }
        ++qtd_trocas;
    }

    while (i <= meio) {
        temp[k++] = dados[i++];
        ++qtd_trocas;
    }

    while (j <= fim) {
        temp[k++] = dados[j++];
        ++qtd_trocas;
    }

    memcpy(&dados[inicio], temp, tam * sizeof(PedidoEntrega));
    free(temp);
}

void merge_sort(PedidoEntrega dados[], int inicio, int fim, int criterio) {
    if (dados == NULL || inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;
    merge_sort(dados, inicio, meio, criterio);
    merge_sort(dados, meio + 1, fim, criterio);
    intercalar(dados, inicio, meio, fim, criterio);
}

void gerar_relatorio(Historico *h, int criterio, int algoritmo) {
    if (h == NULL || h->inicio == NULL) {
        printf("Historico vazio. Nenhum relatorio gerado.\n");
        return;
    }

    int n = 0;
    NoHistorico *atual = h->inicio;
    while (atual != NULL) {
        ++n;
        atual = atual->proximo;
    }

    PedidoEntrega *copia = malloc(n * sizeof(PedidoEntrega));
    if (copia == NULL) {
        printf("Erro de alocacao de memoria ao gerar relatorio.\n");
        return;
    }

    atual = h->inicio;
    for (int i = 0; i < n; ++i) {
        copia[i] = atual->pedido;
        atual = atual->proximo;
    }

    if (algoritmo == INSERTION_SORT) {
        insertion_sort(copia, n, criterio);
    } else if (algoritmo == MERGE_SORT) {
        merge_sort(copia, 0, n - 1, criterio);
    } else {
        printf("Algoritmo invalido.\n");
        free(copia);
        return;
    }

    printf("\n=== RELATORIO DE PEDIDOS PROCESSADOS ===\n");
    for (int i = 0; i < n; ++i) {
        printf("Codigo: %d | Prioridade: %d | Ordem: %lu | Peso: %.2f | Destino: %d | Valor: %.2f\n",
               copia[i].cod_rastreio,
               copia[i].prioridade,
               copia[i].ordem_chegada,
               copia[i].peso,
               copia[i].id_destino,
               copia[i].valor);
    }

    free(copia);
}

void comparar_algoritmos(Historico *h) {
    (void)h;
    int tamanhos[3] = {100, 1000, 10000};
    srand((unsigned int)time(NULL));

    printf("\n=== COMPARATIVO DE DESEMPENHO (INSERTION SORT vs MERGE SORT) ===\n");
    printf("%-8s | %-15s | %-12s | %-14s | %-14s\n",
           "N", "Algoritmo", "Tempo (ms)", "Comparacoes", "Movimentacoes");
    printf("------------------------------------------------------------------------\n");

    for (int t = 0; t < 3; ++t) {
        int n = tamanhos[t];
        PedidoEntrega *base = malloc(n * sizeof(PedidoEntrega));
        PedidoEntrega *v_ins = malloc(n * sizeof(PedidoEntrega));
        PedidoEntrega *v_merge = malloc(n * sizeof(PedidoEntrega));

        if (base == NULL || v_ins == NULL || v_merge == NULL) {
            printf("Erro de alocacao para N = %d.\n", n);
            free(base);
            free(v_ins);
            free(v_merge);
            return;
        }

        for (int i = 0; i < n; ++i) {
            base[i].cod_rastreio = (rand() % 100000) + 1;
            base[i].prioridade = (rand() % 3) + 1;
            base[i].ordem_chegada = (unsigned long)(i + 1);
            base[i].peso = ((rand() % 500) / 10.0f) + 0.5f;
            base[i].id_destino = (rand() % 100) + 1;
            base[i].valor = ((rand() % 10000) / 10.0f) + 10.0f;
        }

        memcpy(v_ins, base, n * sizeof(PedidoEntrega));
        memcpy(v_merge, base, n * sizeof(PedidoEntrega));

        qtd_comparacoes = 0;
        qtd_trocas = 0;
        clock_t ini_ins = clock();
        insertion_sort(v_ins, n, POR_CODIGO);
        clock_t fim_ins = clock();
        double tempo_ins = ((double)(fim_ins - ini_ins) / CLOCKS_PER_SEC) * 1000.0;
        long comp_ins = qtd_comparacoes;
        long trocas_ins = qtd_trocas;

        qtd_comparacoes = 0;
        qtd_trocas = 0;
        clock_t ini_merge = clock();
        merge_sort(v_merge, 0, n - 1, POR_CODIGO);
        clock_t fim_merge = clock();
        double tempo_merge = ((double)(fim_merge - ini_merge) / CLOCKS_PER_SEC) * 1000.0;
        long comp_merge = qtd_comparacoes;
        long trocas_merge = qtd_trocas;

        printf("%-8d | %-15s | %-12.4f | %-14ld | %-14ld\n",
               n, "Insertion Sort", tempo_ins, comp_ins, trocas_ins);
        printf("%-8d | %-15s | %-12.4f | %-14ld | %-14ld\n",
               n, "Merge Sort", tempo_merge, comp_merge, trocas_merge);
        printf("------------------------------------------------------------------------\n");

        free(base);
        free(v_ins);
        free(v_merge);
    }
}

void carga_inicial(NoBST **raiz, Heap *heap, int qtd_pontos, int qtd_pedidos) {
    if (raiz == NULL || heap == NULL || qtd_pontos <= 0) {
        return;
    }

    static unsigned long ordem_global = 1;
    srand((unsigned int)time(NULL));

    int *ids_validos = malloc(qtd_pontos * sizeof(int));
    if (ids_validos == NULL) {
        printf("Erro de alocacao na carga inicial.\n");
        return;
    }

    int total_pontos = 0;
    int tentativas = 0;
    int limite_tentativas = qtd_pontos * 10;

    while (total_pontos < qtd_pontos && tentativas < limite_tentativas) {
        ++tentativas;
        PontoEntrega p;
        p.id_ponto = (rand() % (qtd_pontos * 10)) + 1;
        snprintf(p.nome_local, sizeof(p.nome_local), "Ponto %d", p.id_ponto);
        p.latitude = -14.79f + ((rand() % 1000) / 10000.0f);
        p.longitude = -39.04f + ((rand() % 1000) / 10000.0f);

        int inserido = 0;
        *raiz = inserir_ponto(*raiz, p, &inserido);
        if (inserido) {
            ids_validos[total_pontos++] = p.id_ponto;
        }
    }

    if (total_pontos == 0) {
        free(ids_validos);
        return;
    }

    for (int i = 0; i < qtd_pedidos; ++i) {
        PedidoEntrega ped;
        ped.cod_rastreio = 1000 + i;
        ped.prioridade = (rand() % 3) + 1;
        ped.ordem_chegada = ordem_global++;
        ped.peso = ((rand() % 500) / 10.0f) + 0.5f;
        ped.id_destino = ids_validos[rand() % total_pontos];
        ped.valor = ((rand() % 10000) / 10.0f) + 10.0f;

        inserir_pedido(heap, ped);
    }

    free(ids_validos);
    printf("Carga inicial concluida: %d pontos e %d pedidos cadastrados.\n",
           total_pontos, qtd_pedidos);
}