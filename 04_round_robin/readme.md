# Round Robin Scheduler

## Project Overview

O Round Robin Scheduler é um simulador de escalonamento de processos desenvolvido em C, utilizando o algoritmo de escalonamento Round Robin.

O objetivo do projeto é demonstrar como funciona o escalonamento de processos, como estruturas de dados podem ser aplicadas a conceitos de sistemas operacionais e como um escalonador gerencia a execução dos processos ao longo do tempo.

O simulador utiliza uma fila circular para gerenciar os processos e distribuir o tempo de CPU de acordo com um Time Quantum predefinido.

A implementação explora conceitos como alocação dinâmica de memória, manipulação de ponteiros, programação modular, filas e listas simplesmente encadeadas circulares.

## Architecture

- Arquitetura

![alt text](imgs/architecture.png)

- Responsabilidade dos módulos

![alt text](imgs/modules.png)

## How It Works

O Round Robin é um algoritmo de escalonamento baseado em compartilhamento de tempo (_time-sharing_), no qual cada processo recebe um intervalo máximo de execução na CPU, denominado Time Quantum.

Os processos são armazenados em uma fila e selecionados seguindo a política FIFO (_First In, First Out_).

Após cada turno de execução:

- Se o processo concluiu sua execução, ele é removido da fila e sua memória alocada é liberada.
- Caso contrário, ele retorna ao final da fila, aguardando seu próximo turno de execução.

Esse ciclo continua até que todos os processos tenham concluído sua execução.

## Data Structures

### Circular Queue

A política FIFO (_First In, First Out_) determina a ordem em que os processos são selecionados para execução. Uma fila é a estrutura de dados adequada para implementar esse comportamento.

A fila foi implementada utilizando uma lista simplesmente encadeada circular, na qual o último nó aponta novamente para o primeiro. Isso permite manter uma estrutura circular durante o gerenciamento da ordem de execução dos processos pendentes.

Cada nó é conectado por meio de um ponteiro `next`, que armazena a referência para o próximo nó da fila.

A fila possui três atributos principais:

- `head`: referência para o primeiro elemento.
- `tail`: referência para o último elemento.
- `size`: quantidade de elementos atualmente armazenados na fila.

### Process

Cada processo é representado por uma estrutura que contém os seguintes atributos:

- `id`: identificador único do processo.
- `burst_time`: tempo total de CPU necessário para a execução do processo.
- `remaining_time`: tempo de CPU restante para sua conclusão. Esse valor é atualizado após cada turno de execução.
- `next`: ponteiro para o próximo processo da fila.

## Execution Records and Reports

### Execution Records

Um registro de execução representa um único turno de execução de um processo.

Cada registro armazena:

- `start_time`: tempo simulado em que o turno de execução começa.
- `end_time`: tempo simulado em que o turno de execução termina.
- `duration`: quantidade de tempo de CPU consumida naquele turno.
- `process_id`: identificador do processo executado.

O escalonador mantém um relógio global simulado (`current_time`), que acumula o tempo de execução consumido pelos processos.

Esse relógio é utilizado para determinar os horários de início e término de cada registro de execução.

### Reports

O relatório reúne os registros de execução em ordem cronológica, seguindo a sequência em que os processos foram executados.

Também apresenta estatísticas da simulação, incluindo:

- Quantidade total de turnos de execução.
- Quantidade de processos concluídos.

Um processo pode gerar vários registros de execução caso necessite de mais de um turno para ser concluído.

![alt text](imgs/report.png)

## Technologies and Concepts

O projeto foi desenvolvido em C, utilizando GCC, com foco na aplicação prática de conceitos de programação de baixo nível e estruturas de dados.

A implementação explora alocação dinâmica de memória, manipulação de ponteiros, programação modular e gerenciamento de estruturas de dados por meio de uma fila circular implementada com lista simplesmente encadeada.

Também aplica conceitos de sistemas operacionais, como escalonamento de CPU, compartilhamento de tempo (_time-sharing_), política FIFO e algoritmo Round Robin.

## How to Run

### Pré-requisitos

- GCC (GNU Compiler Collection).

### Executando o projeto

1. Abra o diretório `04_round_robin` do projeto.
2. Acesse o diretório `src`.
3. Execute o seguinte comando no terminal:

```bash
gcc main.c circular_queue.c process_manager.c scheduler.c ./report/execution_record.c ./report/report.c -o ../output/main -lm && ../output/main
```

O comando compila os arquivos-fonte, gera o executável no diretório `output` e inicia o simulador.
