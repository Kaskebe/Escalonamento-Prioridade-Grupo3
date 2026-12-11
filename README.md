# Escalonamento por prioridade não preemptivo

## 1. Identificação do trabalho

| Item | Informação |
| --- | --- |
| Instituição | Instituto Federal do Acre (IFAC), Campus Rio Branco |
| Curso | Tecnologia em Sistemas para Internet, 2º período |
| Disciplina | Estrutura de Dados |
| Professor | Jonas Pontes |
| Grupo 3 | Thierry, Sandro, Kalebe e Matheus Barreto |

## 2. Introdução

Vários processos podem precisar da CPU ao mesmo tempo. O escalonamento define qual deles pode usar a CPU a seguir. A regra de escolha influencia a ordem de execução e o tempo que cada processo espera.

## 3. Objetivo

Simular o escalonamento por prioridade não preemptivo em uma única CPU. O programa recebe os dados pelo terminal e mostra a ordem de execução, os tempos de cada processo e as métricas gerais.

## 4. Fundamentação teórica

- **Processo** é um programa em execução. No simulador, cada processo tem um instante de chegada, uma duração e uma prioridade.
- **Escalonamento** é a escolha do próximo processo a ocupar a CPU. Um processo está pronto quando já chegou e ainda precisa executar.
- **Escalonamento por prioridade** dá preferência ao processo pronto com maior prioridade. Neste programa, o menor valor numérico representa a maior prioridade.
- **Escalonamento preemptivo** permite interromper um processo em execução para que outro assuma a CPU. No **escalonamento não preemptivo**, usado neste trabalho, o processo que começa mantém a CPU até terminar.

## 5. Compilação e execução

Execute os comandos na raiz do repositório, onde ficam os arquivos `main.c` e `escalonador.c`.

### Linux com GCC

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c escalonador.c -o simulador
./simulador
```

### Windows com GCC do MinGW-w64

Use o PowerShell com o GCC disponível no terminal.

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c escalonador.c -o simulador.exe
.\simulador.exe
```

### Dados de entrada

Primeiro, informe a quantidade de processos. Em seguida, digite a chegada, a duração e a prioridade de cada processo quando o programa solicitar. Os IDs P1, P2 e assim por diante seguem a ordem de cadastro.

| Dado | Valores aceitos |
| --- | --- |
| Quantidade de processos | 1 a 100 |
| Tempo de chegada | 0 a 9.999 |
| Duração | 1 a 9.999 |
| Prioridade | 0 a 9.999 |

Cada valor deve ser um inteiro decimal de até cinco caracteres, contando um eventual sinal. Se algum valor for inválido, o programa exibe uma mensagem e encerra o cadastro.

## 6. Organização do código

| Arquivo | Responsabilidade |
| --- | --- |
| `main.c` | Lê e valida a entrada, cadastra os processos e chama a simulação. |
| `escalonador.c` | Seleciona os processos, calcula os tempos e exibe os resultados. |
| `escalonador.h` | Define o tipo `Processo` e declara as funções usadas pelo `main.c`. |
| `exemplo_execucao.txt` | Guarda o registro de uma execução do simulador. |
| `diagrama_gantt.png` | Mostra os intervalos de execução do exemplo. |
| `.gitignore` | Orienta o Git a ignorar os executáveis gerados pela compilação. |
| `README.md` | Explica o projeto, a execução e o funcionamento do algoritmo. |

| Função | Finalidade |
| --- | --- |
| `main()` | Recebe os dados, atribui os IDs e chama `escalonar()` e `exibirResultados()`. |
| `lerValor()` | Mostra a pergunta, lê um inteiro e verifica se ele está no intervalo permitido. |
| `temPreferencia()` | Compara dois processos prontos usando prioridade, chegada e ID. |
| `escalonar()` | Controla o relógio, escolhe os processos e registra os tempos. Retorna o tempo total da simulação. |
| `exibirResultados()` | Mostra a tabela por processo, calcula as médias e apresenta a vazão. |

## 7. Decisões de projeto

| Decisão | Motivo |
| --- | --- |
| Linguagem C | Permite praticar vetores, estruturas e funções usando a biblioteca padrão da linguagem. |
| Interface pelo terminal | Permite cadastrar processos e conferir a tabela com os recursos padrão de C. |
| Vetor estático | Reserva espaço fixo para os processos e permite acessar cada registro pelo índice. |
| Estrutura `Processo` | Reúne os dados de entrada e os resultados de um processo em um só registro. |
| Limite de 100 processos | Define uma capacidade suficiente para os exemplos didáticos e mantém simples o armazenamento. |
| Busca sequencial | Facilita acompanhar a escolha ao percorrer um vetor de até 100 processos. |
| Divisão em módulos | Separa o cadastro e a chamada das funções, em `main.c`, da seleção e dos resultados, em `escalonador.c`. |

## 8. Estruturas de dados utilizadas

A estrutura `Processo`, definida com `struct`, tem os seguintes campos do tipo `int`.

| Campo | Significado |
| --- | --- |
| `id` | Número atribuído conforme a ordem de cadastro. |
| `chegada` | Instante em que o processo fica disponível. |
| `duracao` | Tempo de CPU necessário para terminar. |
| `prioridade` | Valor que define a preferência na seleção. |
| `tempoRestante` | Começa igual à duração e fica em zero após a conclusão. |
| `inicio` | Instante em que o processo começa a executar. |
| `termino` | Instante em que o processo termina. |
| `retorno` | Tempo entre a chegada e o término. |
| `espera` | Tempo que o processo aguarda pela CPU. |
| `resposta` | Tempo entre a chegada e o início da execução. |

O vetor estático tem 100 posições e mantém os registros na ordem de cadastro. O programa percorre apenas as posições preenchidas. O índice do processo escolhido permite selecionar e atualizar seu registro sem mudar a ordem dos dados.

## 9. Funcionamento do algoritmo

1. O programa cadastra os processos e inicializa o relógio em zero.
2. A cada decisão, percorre o vetor procurando processos com chegada menor ou igual ao relógio e tempo restante maior que zero.
3. Entre os processos prontos, escolhe o de maior prioridade, aplicando os critérios de desempate quando necessário.
4. Registra o início e avança o relógio pela duração inteira do processo. Ao concluir, registra o término e zera o tempo restante.
5. Calcula os tempos de retorno, espera e resposta do processo concluído.
6. Repete a seleção até que todos os processos terminem.
7. Mostra a tabela de resultados, as médias, o tempo total e a vazão. A ordem de execução é registrada à medida que os processos terminam.

Se há processos pendentes, mas nenhum está pronto, a CPU fica ociosa. O relógio avança diretamente até a próxima chegada, e a busca é repetida.

## 10. Critérios de desempate

A escolha segue esta ordem entre os processos prontos.

1. **Prioridade.** Vence o menor valor numérico.
2. **Chegada.** Com prioridades iguais, vence quem chegou primeiro.
3. **Identificador.** Com prioridade e chegada iguais, vence o menor ID, atribuído a quem foi cadastrado primeiro entre os empatados.

## 11. Métricas de desempenho

Seja `n` a quantidade de processos. Os tempos são medidos em unidades de tempo da simulação.

| Métrica | Significado | Fórmula |
| --- | --- | --- |
| Tempo de conclusão (CT, *Completion Time*) | Instante em que o processo termina. | Início + duração |
| Tempo de retorno (TAT, *Turnaround Time*) | Tempo total desde a chegada até o término. | CT − chegada |
| Tempo de espera (WT, *Waiting Time*) | Tempo que o processo aguarda pela CPU. | TAT − duração |
| Tempo de resposta (RT, *Response Time*) | Tempo até o processo começar a executar. | Início − chegada |
| Tempo médio de espera | Espera média dos processos. | Soma dos valores de WT ÷ `n` |
| Tempo médio de retorno | Retorno médio dos processos. | Soma dos valores de TAT ÷ `n` |
| Tempo médio de resposta | Resposta média dos processos. | Soma dos valores de RT ÷ `n` |
| Vazão (*throughput*) | Processos concluídos por unidade de tempo. | Processos concluídos ÷ tempo total |

O tempo total vai do instante zero até a última conclusão e inclui os períodos de ociosidade. O tempo de espera é igual ao tempo de resposta porque toda a espera ocorre antes de o processo começar. Depois disso, ele usa a CPU até terminar.

## 12. Exemplo de execução

P1 chega no instante 0 e executa até 4. Nesse intervalo chegam P2 e P3. Quando a CPU fica livre, P3 tem maior prioridade que P2 e executa primeiro. A ordem é **P1 → P3 → P2**.

| Processo | Chegada | Duração | Prioridade | Início | CT | TAT | WT | RT |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| P1 | 0 | 4 | 3 | 0 | 4 | 4 | 0 | 0 |
| P2 | 1 | 3 | 2 | 6 | 9 | 8 | 5 | 5 |
| P3 | 2 | 2 | 1 | 4 | 6 | 4 | 2 | 2 |

| Indicador | Resultado |
| --- | ---: |
| Tempo médio de espera | 2,3333 |
| Tempo médio de retorno | 5,3333 |
| Tempo médio de resposta | 2,3333 |
| Tempo total | 9 |
| Vazão | 0,3333 processo por unidade de tempo |

A vazão do exemplo é calculada dividindo os 3 processos concluídos pelo tempo total de 9 unidades. [Registro da execução](exemplo_execucao.txt)

## 13. Diagrama de Gantt

Cada bloco mostra qual processo ocupa a CPU durante um intervalo. Os números nas divisões indicam os instantes de início e fim. Da esquerda para a direita, P1 executa de 0 a 4, P3 de 4 a 6 e P2 de 6 a 9.

![Gantt do exemplo com P1 de 0 a 4, P3 de 4 a 6 e P2 de 6 a 9.](diagrama_gantt.png)

## 14. Complexidade do algoritmo

Para cada um dos `n` processos concluídos, o laço de seleção pode percorrer as `n` posições preenchidas. Por isso, o tempo do algoritmo é `O(n²)` no pior caso. As buscas para avançar o relógio durante a ociosidade também percorrem o vetor e podem ocorrer até `n` vezes.

## 15. Testes e limitações

A compilação com GCC no Linux passou com os avisos tratados como erros. Foram conferidos manualmente os seguintes casos.

| Caso | Resultado conferido |
| --- | --- |
| Um processo de duração 5 | Conclusão em 5, espera e resposta iguais a zero. |
| Prioridades diferentes e chegadas durante uma execução | P1 terminou antes de P3 assumir a CPU. Ordem, métricas e vazão conferiram com o exemplo. |
| Mesma prioridade e cadastro fora da ordem de chegada | O processo que chegou antes entrou primeiro entre os disponíveis. |
| Mesma prioridade e chegada | O menor ID venceu o empate. |
| Ociosidade inicial e entre processos | A CPU ficou ociosa de 0 a 3 e de 5 a 10. A vazão foi 3 ÷ 15 = 0,2000. |
| Entradas inválidas e limites | Campos inválidos encerraram o cadastro. O cadastro aceitou 100 processos com os valores máximos permitidos. |

O simulador usa uma única CPU, prioridades fixas e tempos inteiros. A troca de um processo por outro tem custo zero no modelo.

## 16. Conclusão

O simulador mostra como a chegada e a prioridade influenciam a ordem de execução e o tempo de espera. O projeto aplica vetores, estruturas e funções da disciplina de Estrutura de Dados para organizar os processos e acompanhar os resultados.
