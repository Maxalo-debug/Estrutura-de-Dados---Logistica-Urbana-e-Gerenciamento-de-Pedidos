#pragma once
#include "heap.h"


PedidoEntrega* getPedido();
void menu(Heap** heap);
// getInputFloat vai imprimir um prompt na tela e guardar um valor dado pelo usuario,
// que não pode ser menor que o lim_inferior nem maior que lim_superior.
// retornar um valor tipo float
int getInput(char* prompt, int lim_inferior, int lim_superior);
// getInputFloat vai imprimir um prompt na tela e guardar um valor dado pelo usuario.
// retornar um valor tipo float
float getInputFloat(char* prompt);
// a função getInputFloat vai imprimir um pedido na tela e vai receber qualquer número
// vai retornar um float

void mostrar_pedido(PedidoEntrega* p);
