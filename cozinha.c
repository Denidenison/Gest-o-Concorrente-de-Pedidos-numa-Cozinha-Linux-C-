#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cozinha.h"


//Lê todos os argumentos passados pelo usuário
void ler_argumentos(char *argv[],char **nome_ficheiro, int* num_cozinheiros,int* capacidade_fila,int* num_fogoes){
	*nome_ficheiro= argv[1];
	*num_cozinheiros= atoi(argv[2]);
	*capacidade_fila= atoi(argv[3]);
	*num_fogoes= atoi(argv[4]);
}

//Lê do ficheiro e manda um pedido pra fora
Pedido* ler_ficheiro(FILE *f) {
    Pedido *pedido= malloc(sizeof(Pedido));
    if (fscanf(f, "%d;%49[^;];%d", &pedido->id_pedido, pedido->prato, &pedido->tempo_confecao) == 3) {
    	printf("Pedido lido \n")
    }
    else{
    	printf("\n Pedido inválido ou terminou");
	}
    return pedido;
}

int main(int argc, char *argv[]) {
	if(argc!=5){
		printf("Numero de argumentos errado");
		return 0;
	}
	
	char* nome_ficheiro;
	int num_cozinheiros;
	int capacidade_fila;
	int num_fogoes;
	
	ler_argumentos(argv, &nome_ficheiro, &num_cozinheiros, &capacidade_fila, &num_fogoes);

	FILE* f= fopen(nome_ficheiro,"r");
	if (f == NULL) {
    perror("Erro ao abrir o ficheiro");
    	return 1;
	}
	
	fclose(f);
	return 0;
}
