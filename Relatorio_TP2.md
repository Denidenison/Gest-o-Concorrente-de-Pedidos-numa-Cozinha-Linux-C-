# Trabalho Prático de Sistemas Operativos
## Gestão Concorrente de Pedidos numa Cozinha (Linux, C)

**Universidade Politécnica de Portalegre — Escola Superior de Tecnologia, Gestão e Design**  
**Sistemas Operativos**  

* [26374] — [Cleidilson Pires]
* [26268] — [Denilson Miguel]


## 1. Introdução e Objetivo
Implementar em Linux usando C, um programa com várias threads que simule uma cozinha de
restaurante. Os pedidos são colocados numa fila partilhada e preparados por threads cozinheiro. Os
pratos prontos são enviados para um painel de balcão, que é um processo separado, através de uma fila
de mensagens.


## 2. Compilação e Execução
### 2.1. Compilação
Para compilar os executáveis (`cozinha`, `painel`), utilize o compilador `gcc` com suporte para *POSIX Threads* (`-pthread`):

gcc -Wall -Wextra -pthread cozinha.c -o cozinha
gcc -Wall -Wextra painel.c -o painel

### 2.2. Execução
O processo `painel` deve ser lançado antes ou em paralelo com o processo `cozinha`:

# Terminal 1 — Iniciar o painel de balcão
./painel

# Terminal 2 — Iniciar a cozinha
# ./cozinha <ficheiro_pedidos> <num_cozinheiros> <capacidade_fila> <num_fogoes>
Exemplo: ./cozinha pedidos.txt 3 5 2


## 3. Arquitetura do Sistema

O sistema divide-se em processos independentes que comunicam através de mecanismos IPC System V, enquanto o processamento interno da cozinha é paralelizado com *POSIX Threads*:

1. **`cozinha`**
   Rececionista: Lê os pedidos do ficheiro de texto (`id_pedido;prato;tempo_confecao_ms`) e insere-os numa fila circular partilhada de capacidade `k`.
   Cozinheiro: `M` concorrentes que retiram pedidos da fila circular, reservam um dos `F` fogões disponíveis, simulam a confeção com `usleep()` e enviam os pratos concluídos para a fila de mensagens.
2. **`painel`**
   Processo autónomo que aguarda mensagens na fila System V através de `msgrcv()`, apresenta cada prato pronto com o respetivo número de pedido e hora de conclusão, e encerra ao receber a mensagem de fim de serviço.


## 4. Primitivas de Sincronização e Comunicação

Para cumprir os requisitos de concorrência sem espera ativa e garantir a integridade dos dados partilhados, foram selecionadas as seguintes primitivas:

* **Exclusão Mútua na Fila Circular (`pthread_mutex_t`):** Protege o acesso aos índices de escrita (`in`) e leitura (`out`) do buffer circular, bem como os contadores globais e o controlo de terminação (`fim_producao`), evitando corrupção de memória entre o rececionista e os cozinheiros.
* **Controlo de Capacidade da Fila (`sem_t`):**
  * `sem_vagas`: Inicializado com a capacidade `K` da fila. Faz o rececionista bloquear passivamente caso a fila esteja cheia.
  * `sem_ocupados`: Inicializado a `0`. Faz os cozinheiros aguardarem sem consumo de CPU enquanto não houver pedidos disponíveis (incluindo o mecanismo de desbloqueio ordenado no fim do serviço).
* **Gestão de Recursos Físicos (`sem_t sem_fogoes`):** Semáforo contador inicializado com o número de fogões `F`. Garante que no máximo `F` pratos são confecionados em simultâneo.
* **Comunicação Inter-Processos (`msgget`, `msgsnd`, `msgrcv`, `msgctl`):** Fila de mensagens System V criada com chave comum e permissões `0600`. Utiliza uma estrutura com `long mtype` (`1` para prato pronto, `2` para fim de serviço) seguida dos dados do pedido e marca temporal.
* **Gestão e Limpeza de Recursos:** No encerramento, o processo principal aguarda a conclusão de todas as *threads* (`pthread_join`), destrói todos os mutexes e semáforos (`pthread_mutex_destroy`, `sem_destroy`) e remove a fila de mensagens do kernel com `msgctl(msqid, IPC_RMID, NULL)`.

## 5. Resultados dos Testes e Validação

### Teste 1: Carga Normal (`./cozinha pedidos.txt 3 5 2`)
* **Objetivo:** Validar o fluxo completo com 3 cozinheiros, fila de capacidade 5 e 2 fogões.
* **Resultado Observado** 



### Teste 2: Fila Cheia (`./cozinha pedidos.txt 2 1 1`)
* **Objetivo:** Confirmar que a thread rececionista bloqueia sem espera ativa quando a fila atinge a capacidade máxima (`K = 1`) perante cozinheiros ocupados.
* **Resultado Observado** 



### Teste 3: Limitação de Fogões (`./cozinha pedidos.txt 4 5 1`)
* **Objetivo:** Garantir que, com múltiplos cozinheiros (`M = 4`) e apenas `1` fogão, nunca existem dois pratos a ser confecionados simultaneamente.
* **Resultado Observado:** 



### Teste 4: Ausência de Recursos Residuais (`ipcs -q`)
* **Objetivo:** Verificar que a fila de mensagens System V é devidamente eliminada após o término da execução.
* **Resultado Observado:**
  


## 6. Dificuldades Encontradas e Conclusão
* **Dificuldades**
Sincronização do encerramento limpo das threads consumidoras quando o rececionista termina de ler o ficheiro, garantindo que todos os pedidos pendentes na fila são processados antes de enviar a mensagem de fim de serviço ao painel.
* **Conclusão**
O sistema desenvolvido demonstra a eficácia da combinação entre POSIX Threads para processos paralelos e filas de mensagens System V para comunicação inter-processo em Linux, assegurando sincronização determinística e gestão rigorosa de recursos do sistema operativo.