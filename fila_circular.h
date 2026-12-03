#ifndef FILA_CIRCULAR_H
#define FILA_CIRCULAR_H
#include"cozinha.h"
void inicializar_fila(int capacidade);
void inserir_pedido(Fila_circular *fila, Pedido pedido);
Pedido* retirar_pedido(Fila_circular *fila);

#endif
