#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include "relatorios.h"

static long qtd_comparacoes = 0;
static long qtd_movimentacoes = 0;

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

static int codigo_ja_usado(const Heap *heap, Historico *historico, int cod) {
    if (heap != NULL) {
        for (int i = 0; i < heap->tamanho; ++i) {
            if (heap->dados[i].cod_rastreio == cod) {
                return 1;
            }
        }
    }
    if (historico != NULL && buscar_pedido_historico(historico, cod) != NULL) {
        return 1;
    }
    return 0;
}

static int esta_ordenado(const PedidoEntrega dados[], int n, int criterio) {
    for (int i = 1; i < n; ++i) {
        if (criterio == POR_CODIGO && dados[i - 1].cod_rastreio > dados[i].cod_rastreio) {
            return 0;
        }
        if (criterio == POR_VALOR && dados[i - 1].valor > dados[i].valor) {
            return 0;
        }
    }
    return 1;
}

void insertion_sort(PedidoEntrega dados[], int n, int criterio) {
    if (dados == NULL || n <= 1) {
        return;
    }
    if (criterio != POR_CODIGO && criterio != POR_VALOR) {
        return;
    }

    for (int i = 1; i < n; ++i) {
        PedidoEntrega chave = dados[i];
        int j = i - 1;

        while (j >= 0 && comparar_criterio(dados[j], chave, criterio) > 0) {
            dados[j + 1] = dados[j];
            ++qtd_movimentacoes;
            --j;
        }
        dados[j + 1] = chave;
        ++qtd_movimentacoes;
    }
}

static void intercalar(PedidoEntrega dados[], PedidoEntrega temp[],
                       int inicio, int meio, int fim, int criterio) {
    int i = inicio;
    int j = meio + 1;
    int k = 0;
    int tam = fim - inicio + 1;

    while (i <= meio && j <= fim) {
        if (comparar_criterio(dados[i], dados[j], criterio) <= 0) {
            temp[k++] = dados[i++];
        } else {
            temp[k++] = dados[j++];
        }
        ++qtd_movimentacoes;
    }

    while (i <= meio) {
        temp[k++] = dados[i++];
        ++qtd_movimentacoes;
    }

    while (j <= fim) {
        temp[k++] = dados[j++];
        ++qtd_movimentacoes;
    }

    memcpy(&dados[inicio], temp, (size_t)tam * sizeof(PedidoEntrega));
    qtd_movimentacoes += tam;
}

static void merge_sort_rec(PedidoEntrega dados[], PedidoEntrega temp[],
                           int inicio, int fim, int criterio) {
    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;
    merge_sort_rec(dados, temp, inicio, meio, criterio);
    merge_sort_rec(dados, temp, meio + 1, fim, criterio);
    intercalar(dados, temp, inicio, meio, fim, criterio);
}

int merge_sort(PedidoEntrega dados[], int inicio, int fim, int criterio) {
    if (dados == NULL || inicio >= fim) {
        return 1;
    }
    if (criterio != POR_CODIGO && criterio != POR_VALOR) {
        return 0;
    }

    size_t tam = (size_t)(fim - inicio + 1);
    PedidoEntrega *temp = malloc(tam * sizeof(PedidoEntrega));
    if (temp == NULL) {
        printf("Erro de alocacao de memoria no Merge Sort.\n");
        return 0;
    }

    merge_sort_rec(dados, temp, inicio, fim, criterio);
    free(temp);
    return 1;
}

void gerar_relatorio(Historico *h, int criterio, int algoritmo) {
    if (criterio != POR_CODIGO && criterio != POR_VALOR) {
        printf("Criterio de ordenacao invalido.\n");
        return;
    }
    if (algoritmo != INSERTION_SORT && algoritmo != MERGE_SORT) {
        printf("Algoritmo invalido.\n");
        return;
    }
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

    PedidoEntrega *copia = malloc((size_t)n * sizeof(PedidoEntrega));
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
    } else {
        if (!merge_sort(copia, 0, n - 1, criterio)) {
            printf("Falha ao ordenar relatorio com Merge Sort.\n");
            free(copia);
            return;
        }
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

    printf("\n=== COMPARATIVO DE DESEMPENHO (INSERTION SORT vs MERGE SORT) ===\n");
    printf("%-8s | %-15s | %-12s | %-14s | %-14s\n",
           "N", "Algoritmo", "Tempo (ms)", "Comparacoes", "Movimentacoes");
    printf("------------------------------------------------------------------------\n");

    for (int t = 0; t < 3; ++t) {
        int n = tamanhos[t];
        PedidoEntrega *base = malloc((size_t)n * sizeof(PedidoEntrega));
        PedidoEntrega *v_ins = malloc((size_t)n * sizeof(PedidoEntrega));
        PedidoEntrega *v_merge = malloc((size_t)n * sizeof(PedidoEntrega));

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

        memcpy(v_ins, base, (size_t)n * sizeof(PedidoEntrega));
        memcpy(v_merge, base, (size_t)n * sizeof(PedidoEntrega));

        qtd_comparacoes = 0;
        qtd_movimentacoes = 0;
        clock_t ini_ins = clock();
        insertion_sort(v_ins, n, POR_CODIGO);
        clock_t fim_ins = clock();
        double tempo_ins = ((double)(fim_ins - ini_ins) / CLOCKS_PER_SEC) * 1000.0;
        long comp_ins = qtd_comparacoes;
        long mov_ins = qtd_movimentacoes;

        qtd_comparacoes = 0;
        qtd_movimentacoes = 0;
        clock_t ini_merge = clock();
        int merge_ok = merge_sort(v_merge, 0, n - 1, POR_CODIGO);
        clock_t fim_merge = clock();
        double tempo_merge = ((double)(fim_merge - ini_merge) / CLOCKS_PER_SEC) * 1000.0;
        long comp_merge = qtd_comparacoes;
        long mov_merge = qtd_movimentacoes;

        if (!merge_ok || !esta_ordenado(v_ins, n, POR_CODIGO) || !esta_ordenado(v_merge, n, POR_CODIGO)) {
            printf("Erro durante a ordenacao para N = %d.\n", n);
            free(base);
            free(v_ins);
            free(v_merge);
            return;
        }

        printf("%-8d | %-15s | %-12.4f | %-14ld | %-14ld\n",
               n, "Insertion Sort", tempo_ins, comp_ins, mov_ins);
        printf("%-8d | %-15s | %-12.4f | %-14ld | %-14ld\n",
               n, "Merge Sort", tempo_merge, comp_merge, mov_merge);
        printf("------------------------------------------------------------------------\n");

        free(base);
        free(v_ins);
        free(v_merge);
    }
}

void carga_inicial(NoBST **raiz, Heap *heap, Historico *historico,
                   unsigned long *ordem_atual, int qtd_pontos, int qtd_pedidos) {
    if (raiz == NULL || heap == NULL || ordem_atual == NULL) {
        printf("Erro: estruturas invalidas para carga inicial.\n");
        return;
    }
    if (qtd_pontos <= 0 || qtd_pedidos < 0) {
        printf("Erro: informe quantidade positiva de pontos e nao negativa de pedidos.\n");
        return;
    }
    if (qtd_pontos > INT_MAX / 10) {
        printf("Erro: quantidade de pontos excede o limite suportado.\n");
        return;
    }

    static int proximo_cod = 1000;
    int *ids_validos = malloc((size_t)qtd_pontos * sizeof(int));
    if (ids_validos == NULL) {
        printf("Erro de alocacao na carga inicial.\n");
        return;
    }

    int total_pontos = 0;
    int tentativas = 0;
    int faixa_ids = qtd_pontos * 10;
    int limite_tentativas = qtd_pontos * 20;

    while (total_pontos < qtd_pontos && tentativas < limite_tentativas) {
        ++tentativas;
        PontoEntrega p;
        p.id_ponto = (rand() % faixa_ids) + 1;
        snprintf(p.nome_local, sizeof(p.nome_local), "Ponto %d", p.id_ponto);
        p.latitude = -14.79 + ((rand() % 1000) / 10000.0);
        p.longitude = -39.04 + ((rand() % 1000) / 10000.0);

        int inserido = 0;
        *raiz = inserir_ponto(*raiz, p, &inserido);
        if (inserido) {
            ids_validos[total_pontos++] = p.id_ponto;
        }
    }

    if (total_pontos == 0) {
        free(ids_validos);
        printf("Aviso: nenhum novo ponto foi cadastrado na carga inicial.\n");
        return;
    }

    int total_pedidos = 0;
    for (int i = 0; i < qtd_pedidos; ++i) {
        while (codigo_ja_usado(heap, historico, proximo_cod)) {
            if (proximo_cod == INT_MAX) {
                printf("Aviso: limite de codigos de rastreio atingido.\n");
                free(ids_validos);
                printf("Carga inicial parcial: %d/%d pontos e %d/%d pedidos cadastrados.\n",
                       total_pontos, qtd_pontos, total_pedidos, qtd_pedidos);
                return;
            }
            ++proximo_cod;
        }

        PedidoEntrega ped;
        ped.cod_rastreio = proximo_cod++;
        ped.prioridade = (rand() % 3) + 1;
        ped.ordem_chegada = ++(*ordem_atual);
        ped.peso = ((rand() % 500) / 10.0f) + 0.5f;
        ped.id_destino = ids_validos[rand() % total_pontos];
        ped.valor = ((rand() % 10000) / 10.0f) + 10.0f;

        inserir_pedido(heap, ped);
        ++total_pedidos;
    }

    free(ids_validos);
    if (total_pontos < qtd_pontos) {
        printf("Carga inicial parcial: %d/%d pontos e %d/%d pedidos cadastrados.\n",
               total_pontos, qtd_pontos, total_pedidos, qtd_pedidos);
    } else {
        printf("Carga inicial concluida: %d pontos e %d pedidos cadastrados.\n",
               total_pontos, total_pedidos);
    }
}