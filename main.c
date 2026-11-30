#include "heap.h"
#include "entidades.h"
#include <stdio.h>
#include <stdlib.h>
#include "heap.h"
#include "pedido.h"


int main() {

    Heap *heap = malloc(sizeof(Heap));
    if(heap == NULL) perror("Error:");

    inicializar_heap(heap, 1);
    menu(&heap);


    return 0;
}
