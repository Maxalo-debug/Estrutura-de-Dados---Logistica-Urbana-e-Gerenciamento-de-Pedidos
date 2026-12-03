#include "entidades.h"
#include  "heap.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


void inserir_pedido(Heap* heap, PedidoEntrega pedido) {
    if (heap->tamanho >= heap->capacidade) {
        int nc = heap->capacidade * 2;
        PedidoEntrega* temp = realloc(heap->dados, nc * sizeof(PedidoEntrega));
        if (temp == NULL) {
            perror("Error");
            exit(1);
        }
        heap->dados = temp;
        heap->capacidade = nc;
    }

    heap->tamanho++;
    int i = heap->tamanho - 1;
    heap->dados[i] = pedido;

    int pai = 0;
    while (i > 0) {
        pai = (i -1)/2;
        if (heap->dados[i].prioridade > heap->dados[pai].prioridade) {
            PedidoEntrega temp = heap->dados[pai];
            heap->dados[pai] = pedido;
            heap->dados[i] = temp;
            i = pai;
            continue;
        }
        if (heap->dados[i].prioridade == heap->dados[pai].prioridade) {
            if (pedido.ordem_chegada < heap->dados[pai].ordem_chegada) {
                PedidoEntrega temp = heap->dados[pai];
                heap->dados[pai] = heap->dados[i];
                heap->dados[i] = temp;
                i = pai;
                continue;
            }

        }
        break;
    }
}


int inicializar_heap(Heap* heap, int capacidade){
    heap->capacidade = capacidade;
    heap->dados = malloc(heap->capacidade * sizeof(PedidoEntrega));
    if (heap->dados == NULL) {
        return 1;
    }
    
    heap->tamanho = 0;
    return 0;
}

int liberar_heap(Heap** heap){
    if(heap == NULL || *heap == NULL) return 1;
    free((*heap)->dados);
    (*heap)->dados = NULL;
    free(*heap);

    *heap = NULL;
    return 0;
}

PedidoEntrega* consultar_pedido(Heap* heap){
    if (heap->tamanho == 0) return NULL;

    return &heap->dados[0];;

}
bool remover_pedido(Heap* heap, PedidoEntrega* p){
    if (heap->tamanho == 0) return 1;
    *p = heap->dados[0];
    heap->dados[0] = heap->dados[heap->tamanho - 1];
    heap->tamanho--;
    int i = 0;
        
    while (true) {
        int esq = 2 * i + 1;
        int dir = 2 * i + 2;
        int maior = i;

        if (esq < heap->tamanho && heap->dados[esq].prioridade == heap->dados[maior].prioridade) {
            if (heap->dados[esq].ordem_chegada < heap->dados[maior].ordem_chegada) {
                maior = esq;
            }
        }

        if (esq < heap->tamanho &&
            heap->dados[esq].prioridade > heap->dados[maior].prioridade) {
                maior = esq;
        }



        if (dir < heap->tamanho && heap->dados[dir].prioridade == heap->dados[maior].prioridade) {
            if (heap->dados[dir].ordem_chegada < heap->dados[maior].ordem_chegada) {
                maior = dir;
            }
        }

        if (dir < heap->tamanho && heap->dados[dir].prioridade > heap->dados[maior].prioridade ) {
            maior = dir;
        }

        if (maior == i) {
            break;
        }
        PedidoEntrega temp = heap->dados[maior];
        heap->dados[maior] = heap->dados[i];
        heap->dados[i] = temp;
        i = maior;
    }
    return 0;
}

void exibir_pedidos(Heap* heap){
    printf("====================================\n");
    printf("         PEDIDOS PENDENTES\n");
    printf("====================================\n");

    for(int i = 0; i < heap->tamanho; i++) {
        printar_pedido(heap->dados[i]);
    }

}

void printar_pedido(PedidoEntrega pedido) {
    printf("[Codigo de rasntreio:%d, Prioridade:%d, "
           "Ordem de chegada:%lu, Peso:%f, Id de Destino:%d, "
           "Valor:%f]\n", pedido.cod_rastreio, pedido.prioridade, pedido.ordem_chegada,
           pedido.peso, pedido.id_destino, pedido.valor);
}