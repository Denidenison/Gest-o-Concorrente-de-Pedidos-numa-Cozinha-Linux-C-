#include<stdio.h>
#include<stdlib.h>
#include "fila_circular.h"
#include "cozinha.h"
#include <semaphore.h>
#include <pthread.h>

typedef struct node{
    Pedido *pedido;
    struct node* next;
} No;
typedef struct {
    No *inicio;
    No *fim;
    int quantidade;
    int capacidade;

    pthread_mutex_t mutex;
    sem_t vazio;
    sem_t pedidos_disponiveis;
    
} Fila_circular;

Fila_circular* inicializar_fila(int capacidade){
	Fila_circular *fila_circ= malloc(sizeof(Fila_circular));
	fila_circ->inicio= NULL;
	fila_circ->fim= NULL;
	fila_circ->quantidade=0;
	fila_circ->capacidade= capacidade;
	pthread_mutex_init(&fila_circ->mutex, NULL);
	sem_init(&fila_circ->vazio, 0, capacidade);
	sem_init(&fila_circ->pedidos_disponiveis, 0, 0);
	return fila_circ;
}
No* criar_node(Pedido *pedido){
	No *no= malloc(sizeof(No));
	no->pedido= pedido;
	no->next= NULL;
	return no;
}

void inserir_pedido(Fila_circular *fila, Pedido *pedido){
	sem_wait(fila->vazio);
	pthread_mutex_lock(&fila->mutex);
	No *no= criar_node(pedido);
	
	if (fila->quantidade == 0) {
	    fila->inicio = no;
	    fila->fim = no;
	    no->next = no;
	}
	else {	
	    fila->fim->next = no;
	    no->next = fila->inicio;
	    fila->fim = no;
	}
	fila->quantidade++;
	
	pthread_mutex_unlock(&fila->mutex);
	sem_post(&fila->pedidos_disponiveis);
}

Pedido* retirar_pedido(Fila_circular *fila) {

    sem_wait(&fila->cheio);
    pthread_mutex_lock(&fila->mutex);
    No *no = fila->inicio;

    if (fila->quantidade == 1) {
        fila->inicio = NULL;
        fila->fim = NULL;
    }
    else {
        fila->inicio = fila->inicio->next;
        fila->fim->next = fila->inicio;
    }

    fila->quantidade--;

    Pedido *pedido_retirado = no->pedido;
    free(no);
    pthread_mutex_unlock(&fila->mutex);
    sem_post(&fila->vazio);
    
    return pedido_retirado;
}
