#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entidades.h"
#include "bst.h"

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void ler_linha(char *dest, int tam) {
    if (fgets(dest, tam, stdin) != NULL) {
        dest[strcspn(dest, "\n")] = '\0';
    }
}

static void exibir_menu(void) {
    printf("\n=== CITYROUTE C (ENTREGA PARCIAL - MODULO 1) ===\n");
    printf("1. Cadastrar ponto de entrega\n");
    printf("2. Buscar ponto de entrega\n");
    printf("3. Listar pontos em ordem\n");
    printf("4. Remover ponto de entrega\n");
    printf("0. Sair\n");
    printf("Opcao: ");
}

int main(void) {
    NoBST *raiz = NULL;
    int opcao = -1;

    while (opcao != 0) {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            opcao = -1;
            continue;
        }
        limpar_buffer();

        if (opcao == 1) {
            PontoEntrega p;
            int inserido = 0;

            printf("ID do ponto: ");
            if (scanf("%d", &p.id_ponto) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            printf("Nome do local: ");
            ler_linha(p.nome_local, sizeof(p.nome_local));

            printf("Latitude: ");
            if (scanf("%f", &p.latitude) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }

            printf("Longitude: ");
            if (scanf("%f", &p.longitude) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            raiz = inserir_ponto(raiz, p, &inserido);
            if (inserido) {
                printf("Ponto cadastrado com sucesso.\n");
            } else {
                printf("Erro: ID ja cadastrado ou falha de memoria.\n");
            }

        } else if (opcao == 2) {
            int id;
            printf("ID do ponto: ");
            if (scanf("%d", &id) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            NoBST *res = buscar_ponto(raiz, id);
            if (res != NULL) {
                printf("Encontrado -> ID: %d | Local: %s | Lat: %.6f | Lon: %.6f\n",
                       res->dado.id_ponto,
                       res->dado.nome_local,
                       res->dado.latitude,
                       res->dado.longitude);
            } else {
                printf("Ponto nao encontrado.\n");
            }

        } else if (opcao == 3) {
            if (raiz == NULL) {
                printf("Nenhum ponto cadastrado.\n");
            } else {
                listar_pontos_em_ordem(raiz);
            }

        } else if (opcao == 4) {
            int id;
            int removido = 0;

            printf("ID do ponto a remover: ");
            if (scanf("%d", &id) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            raiz = remover_ponto(raiz, id, &removido);
            if (removido) {
                printf("Ponto removido com sucesso.\n");
            } else {
                printf("Ponto nao encontrado.\n");
            }

        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    }

    liberar_bst(raiz);
    return 0;
}
