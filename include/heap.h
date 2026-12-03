#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>

#include "entidades.h"
#include "historico.h"

/*
 * Estrutura: Heap
 * Descricao: Fila de prioridade implementada como Heap Maximo em vetor
 * alocado dinamicamente. A maior prioridade logica (3 = Expressa) fica na raiz,
 * com desempate FIFO pelo menor valor de ordem_chegada.
 */
typedef struct {
    PedidoEntrega *dados;
    int tamanho;
    int capacidade;
} Heap;


/*
* Funcao: inicializar_heap
 * Complexidade Temporal: O(1) pior caso
 * Justificativa: Executa apenas uma alocacao dinamica (malloc) e atribuicoes
 * diretas de tamanho e capacidade.
 * Descricao: Inicializa o Heap com tamanho zero e aloca dinamicamente o vetor de pedidos conforme a capacidade informada
 * Retorna 0 em caso de sucesso ou 1 em caso de falha na alocacao.
*/
int inicializar_heap(Heap* heap, int capacidade);


/*
* Função: liberar_heap
* Complexidade Temporal: O(1) pior caso
* Descrição: Libera a memoria alocada dinamicamente
* para o vetor de pedidos do Heap, evitando
* vazamentos de memoria.
* retorna: 1 se deu algo errado e 0 se deu certo.
*/
  
int liberar_heap(Heap** heap);
/*
* Função: inserir_pedido
* Complexidade Temporal: O(log n) pior caso
* Descrição: Insere um novo pedido no Heap, reorganizando
* os elementos para manter a propriedade de prioridade.
*/
void inserir_pedido(Heap* heap, PedidoEntrega pedido);


/*
* Função: consultar_pedido
* Complexidade Temporal: O(1) pior caso
* Descricao: Consulta o pedido de maior prioridade,
* localizado na raiz do Heap, sem remove-lo.
* Retorna um ponteiro para o pedido ou NULL caso o Heap esteja vazio.
*/
PedidoEntrega* consultar_pedido(Heap* heap);

/*
* Função: remover_pedido
* Complexidade Temporal: O(log n) pior caso
* Descrição: Remove o pedido de maior prioridade da raiz
* do Heap e reorganiza os elementos restantes.
* Retorna 1 se o heap estiver vazio e 0 se a remoção ocorreu com sucesso
*/


bool remover_pedido(Heap* heap, PedidoEntrega* p);


/*
* Função: exibir_pedidos
* Complexidade Temporal: O(n) pior caso
* Descrição: Percorre e exibe todos os pedidos pendentes
* armazenados no Heap, considerando sua estrutura interna.
* Retorna void
*/
void exibir_pedidos(Heap* heap);

/*
* Função: printar_pedido
* Complexidade Temporal: O(1) pior caso,
* Descrição: vai printar no terminal os pedidos em formato [Codigo de rastreio:***, Prioridade:***, Ordem de chegada: ***...]
* em uma unica linha pra ser usado na funcao exibir_pedidos e conseguir ver varios pedidos em sequencia
* do histórico de operações.
* Retorna void
*/

void printar_pedido(PedidoEntrega pedido);


#endif