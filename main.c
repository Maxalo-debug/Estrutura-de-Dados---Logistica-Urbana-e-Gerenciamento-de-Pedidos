#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include "entidades.h"
#include "bst.h"
#include "heap.h"
#include "historico.h"
#include "relatorios.h"

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static int ler_linha(char *dest, int tam) {
    if (fgets(dest, tam, stdin) == NULL) {
        dest[0] = '\0';
        return 0;
    }
    size_t len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';
    } else {
        limpar_buffer();
    }
    return 1;
}

static int tem_pedido_pendente_destino(const Heap *heap, int id_destino) {
    for (int i = 0; i < heap->tamanho; i++) {
        if (heap->dados[i].id_destino == id_destino) {
            return 1;
        }
    }
    return 0;
}

static int codigo_rastreio_existe(const Heap *heap, Historico *historico, int cod_rastreio) {
    for (int i = 0; i < heap->tamanho; i++) {
        if (heap->dados[i].cod_rastreio == cod_rastreio) {
            return 1;
        }
    }
    if (buscar_pedido_historico(historico, cod_rastreio) != NULL) {
        return 1;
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

    srand((unsigned int)time(NULL));

    if (heap == NULL || inicializar_heap(heap, 16) != 0) {
        free(heap);
        printf("Erro ao inicializar fila de prioridade.\n");
        return 1;
    }
    inicializar_historico(&historico);

    while (opcao != 0) {
        exibir_menu();
        int lido = scanf("%d", &opcao);
        if (lido == EOF) {
            printf("\nEntrada encerrada.\n");
            break;
        }
        if (lido != 1) {
            limpar_buffer();
            opcao = -1;
            printf("Opcao invalida.\n");
            continue;
        }
        limpar_buffer();

        if (opcao == 1) {
            PontoEntrega p;
            int inserido = 0;

            printf("ID do ponto: ");
            lido = scanf("%d", &p.id_ponto);
            if (lido == EOF) break;
            if (lido != 1 || p.id_ponto <= 0) {
                limpar_buffer();
                printf("Entrada invalida. Informe um ID inteiro positivo.\n");
                continue;
            }
            limpar_buffer();

            printf("Nome do local: ");
            if (!ler_linha(p.nome_local, (int)sizeof(p.nome_local))) {
                break;
            }
            if (p.nome_local[0] == '\0') {
                printf("Erro: nome do local nao pode ser vazio.\n");
                continue;
            }

            printf("Latitude (-90 a 90): ");
            lido = scanf("%lf", &p.latitude);
            if (lido == EOF) break;
            if (lido != 1 || !isfinite(p.latitude) || p.latitude < -90.0 || p.latitude > 90.0) {
                limpar_buffer();
                printf("Entrada invalida. Latitude deve estar entre -90 e 90.\n");
                continue;
            }

            printf("Longitude (-180 a 180): ");
            lido = scanf("%lf", &p.longitude);
            if (lido == EOF) break;
            if (lido != 1 || !isfinite(p.longitude) || p.longitude < -180.0 || p.longitude > 180.0) {
                limpar_buffer();
                printf("Entrada invalida. Longitude deve estar entre -180 e 180.\n");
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
            lido = scanf("%d", &id);
            if (lido == EOF) break;
            if (lido != 1) {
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
            lido = scanf("%d", &id);
            if (lido == EOF) break;
            if (lido != 1) {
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
            lido = scanf("%d", &ped.cod_rastreio);
            if (lido == EOF) break;
            if (lido != 1 || ped.cod_rastreio <= 0) {
                limpar_buffer();
                printf("Entrada invalida. Informe um codigo inteiro positivo.\n");
                continue;
            }

            if (codigo_rastreio_existe(heap, &historico, ped.cod_rastreio)) {
                limpar_buffer();
                printf("Erro: codigo de rastreio ja cadastrado.\n");
                continue;
            }

            printf("ID do ponto de destino: ");
            lido = scanf("%d", &ped.id_destino);
            if (lido == EOF) break;
            if (lido != 1) {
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
            lido = scanf("%d", &ped.prioridade);
            if (lido == EOF) break;
            if (lido != 1 || ped.prioridade < 1 || ped.prioridade > 3) {
                limpar_buffer();
                printf("Erro: prioridade invalida.\n");
                continue;
            }

            printf("Peso (kg): ");
            lido = scanf("%f", &ped.peso);
            if (lido == EOF) break;
            if (lido != 1 || !isfinite(ped.peso) || ped.peso <= 0.0f) {
                limpar_buffer();
                printf("Entrada invalida. O peso deve ser maior que zero.\n");
                continue;
            }

            printf("Valor (R$): ");
            lido = scanf("%f", &ped.valor);
            if (lido == EOF) break;
            if (lido != 1 || !isfinite(ped.valor) || ped.valor < 0.0f) {
                limpar_buffer();
                printf("Entrada invalida. O valor nao pode ser negativo.\n");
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
            PedidoEntrega *topo = consultar_pedido(heap);
            if (topo == NULL) {
                printf("Nenhum pedido pendente para despachar.\n");
            } else if (!registrar_pedido(&historico, *topo)) {
                printf("Falha ao registrar no historico. Pedido mantido na fila.\n");
            } else {
                PedidoEntrega despachado;
                remover_pedido(heap, &despachado);
                printf("Pedido %d despachado e registrado no historico.\n", despachado.cod_rastreio);
            }

        } else if (opcao == 8) {
            exibir_pedidos(heap);

        } else if (opcao == 9) {
            consultar_historico(&historico);

        } else if (opcao == 10) {
            int cod;
            printf("Codigo de rastreio: ");
            lido = scanf("%d", &cod);
            if (lido == EOF) break;
            if (lido != 1) {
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
            lido = scanf("%d", &crit);
            if (lido == EOF) break;
            if (lido != 1 || (crit != POR_CODIGO && crit != POR_VALOR)) {
                limpar_buffer();
                printf("Erro: criterio de ordenacao invalido.\n");
                continue;
            }

            printf("Algoritmo (1-Insertion Sort, 2-Merge Sort): ");
            lido = scanf("%d", &alg);
            if (lido == EOF) break;
            if (lido != 1 || (alg != INSERTION_SORT && alg != MERGE_SORT)) {
                limpar_buffer();
                printf("Erro: algoritmo de ordenacao invalido.\n");
                continue;
            }
            limpar_buffer();
            gerar_relatorio(&historico, crit, alg);

        } else if (opcao == 12) {
            comparar_algoritmos(&historico);

        } else if (opcao == 13) {
            int qp, qped;
            printf("Quantidade de pontos: ");
            lido = scanf("%d", &qp);
            if (lido == EOF) break;
            if (lido != 1 || qp <= 0) {
                limpar_buffer();
                printf("Erro: informe uma quantidade positiva de pontos.\n");
                continue;
            }

            printf("Quantidade de pedidos: ");
            lido = scanf("%d", &qped);
            if (lido == EOF) break;
            if (lido != 1 || qped < 0) {
                limpar_buffer();
                printf("Erro: informe uma quantidade nao negativa de pedidos.\n");
                continue;
            }
            limpar_buffer();
            carga_inicial(&raiz, heap, &historico, &ordem_atual, qp, qped);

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