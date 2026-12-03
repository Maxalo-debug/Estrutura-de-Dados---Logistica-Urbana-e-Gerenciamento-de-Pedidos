#include <stdio.h>
#include <stdlib.h>
#include "historico.h"

void inicializar_historico(Historico *h) {
    if (h == NULL) {
        return;
    }
    h->inicio = NULL;
    h->fim = NULL;
}

int registrar_pedido(Historico *h, PedidoEntrega pedido) {
    if (h == NULL) {
        return 0;
    }
    NoHistorico *novo = malloc(sizeof(NoHistorico));
    if (novo == NULL) {
        printf("Erro de alocacao ao registrar pedido no historico.\n");
        return 0;
    }
    novo->pedido = pedido;
    novo->proximo = NULL;
    if (h->inicio == NULL) {
        h->inicio = novo;
        h->fim = novo;
        return 1;
    }
    h->fim->proximo = novo;
    h->fim = novo;
    return 1;
}

void consultar_historico(Historico *h) {
    if (h == NULL || h->inicio == NULL) {
        printf("Historico vazio\n");
        return;
    }
    NoHistorico *atual = h->inicio;
    while (atual != NULL) {
        printf("Codigo: %d | Prioridade: %d | Ordem: %lu | Peso: %.2f | Destino: %d | Valor: %.2f\n",
               atual->pedido.cod_rastreio,
               atual->pedido.prioridade,
               atual->pedido.ordem_chegada,
               atual->pedido.peso,
               atual->pedido.id_destino,
               atual->pedido.valor);
        atual = atual->proximo;
    }
}

PedidoEntrega *buscar_pedido_historico(Historico *h, int cod_rastreio) {
    if (h == NULL) {
        return NULL;
    }
    NoHistorico *atual = h->inicio;
    while (atual != NULL) {
        if (atual->pedido.cod_rastreio == cod_rastreio) {
            return &atual->pedido;
        }
        atual = atual->proximo;
    }
    return NULL;
}

void liberar_historico(Historico *h) {
    if (h == NULL) {
        return;
    }
    NoHistorico *atual = h->inicio;
    while (atual != NULL) {
        NoHistorico *prox = atual->proximo;
        free(atual);
        atual = prox;
    }
    h->inicio = NULL;
    h->fim = NULL;
}