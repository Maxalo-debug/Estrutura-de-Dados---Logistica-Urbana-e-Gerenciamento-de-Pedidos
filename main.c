#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entidades.h"
#include "bst.h"
#include "heap.h"
#include "historico.h"
#include "relatorios.h"

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void ler_linha(char *dest, int tam) {
    if (fgets(dest, tam, stdin) != NULL) {
        dest[strcspn(dest, "\n")] = '\0';
    }
}

static int tem_pedido_pendente_destino(const Heap *heap, int id_destino) {
    for (int i = 0; i < heap->tamanho; i++) {
        if (heap->dados[i].id_destino == id_destino) {
            return 1;
        }
    }
    return 0;
}

static void exibir_menu(void) {
    printf("\n=== CITYROUTE C ===\n");
    printf("1. Cadastrar ponto de entrega\n");
    printf("2. Buscar ponto de entrega\n");
    printf("3. Listar pontos em ordem\n");
    printf("4. Remover ponto de entrega\n");
    printf("5. Cadastrar pedido de entrega\n");
    printf("6. Consultar proximo pedido\n");
    printf("7. Despachar proximo pedido\n");
    printf("8. Listar pedidos pendentes\n");
    printf("9. Consultar historico de entregas\n");
    printf("10. Buscar pedido no historico\n");
    printf("11. Gerar relatorio ordenado do historico\n");
    printf("12. Comparar algoritmos de ordenacao\n");
    printf("13. Carga inicial automatizada\n");
    printf("0. Sair\n");
    printf("Opcao: ");
}

int main(void) {
    NoBST *raiz = NULL;
    Heap *heap = malloc(sizeof(Heap));
    Historico historico;
    unsigned long ordem_atual = 0;
    int opcao = -1;

    if (heap == NULL || inicializar_heap(heap, 16) != 0) {
        free(heap);
        printf("Erro ao inicializar fila de prioridade.\n");
        return 1;
    }
    inicializar_historico(&historico);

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

            if (tem_pedido_pendente_destino(heap, id)) {
                printf("Nao e possivel remover: existem pedidos pendentes para este destino.\n");
            } else {
                raiz = remover_ponto(raiz, id, &removido);
                if (removido) {
                    printf("Ponto removido com sucesso.\n");
                } else {
                    printf("Ponto nao encontrado.\n");
                }
            }

        } else if (opcao == 5) {
            PedidoEntrega ped;

            printf("Codigo de rastreio: ");
            if (scanf("%d", &ped.cod_rastreio) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }

            printf("ID do ponto de destino: ");
            if (scanf("%d", &ped.id_destino) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }

            if (buscar_ponto(raiz, ped.id_destino) == NULL) {
                limpar_buffer();
                printf("Erro: ponto de destino nao existe na BST.\n");
                continue;
            }

            printf("Prioridade (3-Expressa, 2-VIP, 1-Convencional): ");
            if (scanf("%d", &ped.prioridade) != 1 || ped.prioridade < 1 || ped.prioridade > 3) {
                limpar_buffer();
                printf("Erro: prioridade invalida.\n");
                continue;
            }

            printf("Peso (kg): ");
            if (scanf("%f", &ped.peso) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }

            printf("Valor (R$): ");
            if (scanf("%f", &ped.valor) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            ped.ordem_chegada = ++ordem_atual;
            inserir_pedido(heap, ped);
            printf("Pedido inserido na fila (Ordem #%lu).\n", ped.ordem_chegada);

        } else if (opcao == 6) {
            PedidoEntrega *topo = consultar_pedido(heap);
            if (topo != NULL) {
                printf("Proximo -> Cod: %d | Prioridade: %d | Destino: %d | Ordem: #%lu\n",
                       topo->cod_rastreio,
                       topo->prioridade,
                       topo->id_destino,
                       topo->ordem_chegada);
            } else {
                printf("Fila de pedidos vazia.\n");
            }

        } else if (opcao == 7) {
            PedidoEntrega despachado;
            if (remover_pedido(heap, &despachado) == 0) {
                registrar_pedido(&historico, despachado);
                printf("Pedido %d despachado e registrado no historico.\n", despachado.cod_rastreio);
            } else {
                printf("Nenhum pedido pendente para despachar.\n");
            }

        } else if (opcao == 8) {
            exibir_pedidos(heap);

        } else if (opcao == 9) {
            consultar_historico(&historico);

        } else if (opcao == 10) {
            int cod;
            printf("Codigo de rastreio: ");
            if (scanf("%d", &cod) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();

            PedidoEntrega *item = buscar_pedido_historico(&historico, cod);
            if (item != NULL) {
                printf("Historico -> Cod: %d | Prioridade: %d | Destino: %d | Valor: R$ %.2f\n",
                       item->cod_rastreio,
                       item->prioridade,
                       item->id_destino,
                       item->valor);
            } else {
                printf("Pedido nao encontrado no historico.\n");
            }

        } else if (opcao == 11) {
            int crit, alg;
            printf("Ordenar por (1-Codigo de rastreio, 2-Valor): ");
            if (scanf("%d", &crit) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            printf("Algoritmo (1-Insertion Sort, 2-Merge Sort): ");
            if (scanf("%d", &alg) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();
            gerar_relatorio(&historico, crit, alg);

        } else if (opcao == 12) {
            comparar_algoritmos(&historico);

        } else if (opcao == 13) {
            int qp, qped;
            printf("Quantidade de pontos: ");
            if (scanf("%d", &qp) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            printf("Quantidade de pedidos: ");
            if (scanf("%d", &qped) != 1) {
                limpar_buffer();
                printf("Entrada invalida.\n");
                continue;
            }
            limpar_buffer();
            carga_inicial(&raiz, heap, qp, qped);

        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    }

    liberar_bst(raiz);
    if (heap != NULL) {
        free(heap->dados);
        heap->dados = NULL;
        liberar_heap(&heap);
    }
    liberar_historico(&historico);

    return 0;
}