/*
 * painel.c - Painel de balcão
 *
 * Uso: ./painel
 *
 * Liga-se (ou cria) a fila de mensagens System V com a chave comum KEY_MSG,
 * lê mensagens com msgrcv (bloqueante, sem espera ativa), imprime cada prato
 * pronto e termina ao receber a mensagem de fim de serviço (MSG_FIM).
 *
 * Pode ser lançado antes ou em paralelo com ./cozinha. A remoção da fila
 * (msgctl IPC_RMID) é da responsabilidade da cozinha.
 */
#define _GNU_SOURCE
#include "cozinha.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main(void)
{
    char hora[32], hora_conclusao[32];
    long total = 0;
    int  msqid;
    int  rc = EXIT_SUCCESS;

    msqid = msgget(KEY_MSG, IPC_CREAT | 0600);
    if (msqid == -1) {
        perror("msgget");
        return EXIT_FAILURE;
    }

    hora_atual(hora, sizeof hora);
    printf("[%s] PAINEL: pronto, a aguardar pratos...\n", hora);
    fflush(stdout);

    for (;;) {
        MsgPrato m;
        /* msgtyp = 0: lê a primeira mensagem da fila (ordem FIFO), seja
         * MSG_PRATO ou MSG_FIM. Como o fim de serviço é enviado depois de
         * todos os pratos, chega sempre em último lugar. */
        ssize_t n = msgrcv(msqid, &m, MSG_TAMANHO, 0, 0);

        if (n == -1) {
            if (errno == EINTR)
                continue;
            if (errno == EIDRM) {          /* cozinha removeu a fila (ex.: Ctrl-C) */
                fprintf(stderr, "PAINEL: a fila de mensagens foi removida.\n");
                rc = EXIT_FAILURE;
                break;
            }
            perror("msgrcv");
            rc = EXIT_FAILURE;
            break;
        }

        if (m.mtype == MSG_FIM) {
            hora_atual(hora, sizeof hora);
            printf("[%s] PAINEL: fim de serviço recebido. Pratos apresentados: %ld\n",
                   hora, total);
            fflush(stdout);
            break;
        }

        if (m.mtype == MSG_PRATO) {
            m.prato[MAX_PRATO - 1] = '\0';
            hora_atual(hora, sizeof hora);
            formatar_hora(&m.hora_conclusao, hora_conclusao, sizeof hora_conclusao);
            printf("[%s] PAINEL: pedido %d pronto -> %s (concluído às %s)\n",
                   hora, m.id_pedido, m.prato, hora_conclusao);
            fflush(stdout);
            total++;
        }
    }

    return rc;
}
