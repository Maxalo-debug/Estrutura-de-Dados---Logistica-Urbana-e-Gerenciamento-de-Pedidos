#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

NoBST* criar_no_bst(PontoEntrega ponto) {
    NoBST *novo = (NoBST*) malloc(sizeof(NoBST));
    if (novo == NULL) {
        return NULL;
    }
    novo->dado = ponto;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

NoBST* inserir_ponto(NoBST *raiz, PontoEntrega ponto, int *inserido) {
    if (raiz == NULL) {
        NoBST *novo = criar_no_bst(ponto);
        *inserido = (novo != NULL) ? 1 : 0;
        return novo;
    }

    if (ponto.id_ponto < raiz->dado.id_ponto) {
        raiz->esquerda = inserir_ponto(raiz->esquerda, ponto, inserido);
    } else if (ponto.id_ponto > raiz->dado.id_ponto) {
        raiz->direita = inserir_ponto(raiz->direita, ponto, inserido);
    } else {
        *inserido = 0;
    }

    return raiz;
}

NoBST* buscar_ponto(NoBST *raiz, int id_ponto) {
    if (raiz == NULL || raiz->dado.id_ponto == id_ponto) {
        return raiz;
    }

    if (id_ponto < raiz->dado.id_ponto) {
        return buscar_ponto(raiz->esquerda, id_ponto);
    }

    return buscar_ponto(raiz->direita, id_ponto);
}

void listar_pontos_em_ordem(NoBST *raiz) {
    if (raiz == NULL) {
        return;
    }

    listar_pontos_em_ordem(raiz->esquerda);
    printf("ID: %d | Local: %s | Lat: %.6f | Lon: %.6f\n",
           raiz->dado.id_ponto,
           raiz->dado.nome_local,
           raiz->dado.latitude,
           raiz->dado.longitude);
    listar_pontos_em_ordem(raiz->direita);
}

NoBST* encontrar_minimo_bst(NoBST *raiz) {
    if (raiz == NULL || raiz->esquerda == NULL) {
        return raiz;
    }
    return encontrar_minimo_bst(raiz->esquerda);
}

NoBST* remover_ponto(NoBST *raiz, int id_ponto, int *removido) {
    if (raiz == NULL) {
        return NULL;
    }

    if (id_ponto < raiz->dado.id_ponto) {
        raiz->esquerda = remover_ponto(raiz->esquerda, id_ponto, removido);
    } else if (id_ponto > raiz->dado.id_ponto) {
        raiz->direita = remover_ponto(raiz->direita, id_ponto, removido);
    } else {
        *removido = 1;

        if (raiz->esquerda == NULL && raiz->direita == NULL) {
            free(raiz);
            return NULL;
        }

        if (raiz->esquerda == NULL || raiz->direita == NULL) {
            NoBST *filho = (raiz->esquerda != NULL) ? raiz->esquerda : raiz->direita;
            free(raiz);
            return filho;
        }

        NoBST *sucessor = encontrar_minimo_bst(raiz->direita);
        raiz->dado = sucessor->dado;
        int dummy = 0;
        raiz->direita = remover_ponto(raiz->direita, sucessor->dado.id_ponto, &dummy);
    }

    return raiz;
}

void liberar_bst(NoBST *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberar_bst(raiz->esquerda);
    liberar_bst(raiz->direita);
    free(raiz);
}