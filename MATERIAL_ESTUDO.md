# Guia de estudo para a avaliação individual

## Do cadastro à saída

| Etapa | Função principal | O que explicar na apresentação |
| --- | --- | --- |
| Cadastro | `cadastrarProcessos` | Recebe a quantidade, reserva o vetor com `malloc` e preenche chegada, duração e prioridade. `lerInteiro` lê a linha inteira e verifica a conversão e o intervalo. |
| Preparação | `simularEscalonamento` | Ordena um vetor de ponteiros por chegada. Cada ponteiro continua referenciando a posição original do processo. |
| Entrada na fila | `inserirNaFila` | Aloca o nó, encontra o primeiro elo após os processos que devem passar antes e ajusta os ponteiros para inserir o novo nó. |
| Escolha | `retirarDaFila` | Guarda o ponteiro para o processo da cabeça, avança o início da fila e libera o nó. |
| Execução | `simularEscalonamento` | Avança o relógio pela duração inteira, grava início e conclusão e marca `tempoRestante` como zero. |
| Apresentação | `exibirResultados` | Calcula métricas por processo, divide as somas pela quantidade e divide o total concluído pelo último CT para a vazão. |
| Encerramento | `liberarSimulacao` e `free` | Liberam os vetores de resultados, intervalos e processos. O vetor de chegadas é liberado pelo escalonador. |

Na inserção, `NoFila **elo` guarda o endereço de um ponteiro da lista. Ele começa em `&fila->inicio` e avança para `&(*elo)->proximo`. Depois de posicionar `elo`, `novo->proximo = *elo` preserva o restante da lista e `*elo = novo` liga o novo nó. As mesmas duas atribuições servem para inserir na cabeça, no meio ou no fim.

## Rastreamento do exemplo do enunciado

| Relógio | Fila após registrar as chegadas, em ordem de retirada | Decisão |
| ---: | --- | --- |
| 0 | P1 | P1 executa até 4. |
| 4 | P3, P2 | P3 executa até 6. |
| 6 | P2 | P2 executa até 9. |
| 9 | Vazia | Os três processos estão concluídos. |

P2 chegou no instante 1 e começou no instante 6. Seu RT é 5. O CT é 9, o TAT é 8 e o WT é 5. Para praticar, calcule P3 e confira o resultado na [transcrição](exemplos/exemplo_execucao.txt).

## Perguntas que podem aparecer

1. **Por que P1 executa primeiro se P3 tem prioridade maior?** No instante zero, apenas P1 está disponível. P3 chega no instante 2, durante a execução de P1.
2. **O que acontece se dois processos tiverem a mesma prioridade?** Entre os disponíveis, vence quem chegou primeiro. Se também chegarem juntos, vence o menor ID.
3. **Quando um processo que chega exatamente no fim da execução anterior pode ser escolhido?** Na decisão seguinte. A condição de entrada é `tempoChegada <= relogio`.
4. **Como a CPU passa por um intervalo ocioso?** Se a fila está vazia e a próxima chegada está no futuro, o escalonador registra a ociosidade e avança diretamente até essa chegada.
5. **Por que WT e RT são iguais nesta simulação?** O processo só espera antes da primeira execução. Do início ao fim, ele ocupa a CPU continuamente.
6. **Como a ociosidade afeta a vazão?** Ela aumenta o tempo total desde zero. No caso `cpu_ociosa`, são três processos concluídos em quinze unidades, com vazão de 0,2000.
7. **Por que a fila guarda ponteiros para processos?** Cada nó referencia um registro do vetor. Ao retirar o nó, o processo continua acessível no vetor até o fim da simulação.
8. **Qual é o custo da fila?** Inserir custa até O(n), pois pode ser necessário percorrer os nós. A cabeça guarda o próximo processo e sai em O(1).
9. **O que ocorre se faltar memória durante a inserção?** O escalonador libera os nós que restaram, o vetor de chegadas e os vetores de saída. O controle retorna ao `main`, que libera o cadastro e sinaliza o erro.
10. **Por que usar `long long` e `double`?** O relógio e as somas podem ultrapassar o limite de um `int` de 32 bits. A divisão em `double` preserva a parte fracionária.

Para fazer um rastreamento à mão, use [o caso de empate por ID](testes/empate_id.txt). Monte a fila no instante zero e calcule CT, TAT, WT e RT de cada processo antes de conferir o [resultado esperado](testes/casos_de_teste.md).
