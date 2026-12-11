# Escalonamento por prioridade não preemptivo

Trabalho de Estrutura de Dados do curso de Tecnologia em Sistemas para Internet, 2º período, no Instituto Federal do Acre (IFAC), Campus Rio Branco.

| Professor | Grupo 3 |
| --- | --- |
| Jonas Pontes | Thierry, Sandro, Kalebe e Matheus Barreto |

## Introdução e objetivo

O escalonador decide qual processo ocupa a CPU quando há mais de um processo esperando. No escalonamento por prioridade, cada processo tem uma prioridade associada. Neste projeto, números menores indicam prioridades maiores. A versão não preemptiva permite que o processo escolhido use a CPU até terminar. Uma chegada durante a execução só pode influenciar a escolha seguinte.

O simulador recebe os dados pelo terminal, reproduz essa política para uma CPU e mostra a ordem de execução, os intervalos de atividade e ociosidade e as métricas de cada processo e do conjunto.

## Compilação e execução

O simulador usa C11 e apenas bibliotecas padrão de C. Execute os comandos na raiz do projeto com GCC disponível.

### Linux

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c processo.c fila_prioridade.c escalonador.c metricas.c -o simulador
./simulador
```

Para reproduzir o exemplo obrigatório com um arquivo de entrada, execute `./simulador < testes/exemplo_obrigatorio.txt`.

### Windows

Use um GCC do MinGW-w64, como o distribuído pelo MSYS2, e deixe o diretório que contém `gcc.exe` no `PATH`. Execute estes comandos no PowerShell.

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c processo.c fila_prioridade.c escalonador.c metricas.c -o simulador.exe
.\simulador.exe
```

Em um terminal do Windows que exiba acentos incorretamente, execute `chcp 65001` antes de iniciar o simulador.

### Cadastro

Digite a quantidade de processos e, para cada um, informe chegada, duração e prioridade, uma informação por linha. O programa atribui os IDs a partir de P1 na ordem do cadastro e inicia a simulação ao receber o último campo válido.

| Campo | Intervalo aceito |
| --- | --- |
| Quantidade | 1 a 1.000 |
| Tempo de chegada | 0 a 1.000.000.000 |
| Duração | 1 a 1.000.000.000 |
| Prioridade | 0 a 1.000.000.000, com 0 como a maior prioridade |

O cadastro aceita inteiros decimais e espaços ao redor do número. Uma linha inválida, maior que 127 bytes ou fora do intervalo faz o programa pedir o mesmo campo novamente. O fim da entrada antes de completar o cadastro e a falta de memória encerram o programa com uma mensagem de erro e código de saída diferente de zero.

## Estrutura dos arquivos

| Caminho | Responsabilidade |
| --- | --- |
| `main.c` | Controla o cadastro, a simulação, a apresentação e a liberação dos vetores. |
| `processo.c` e `processo.h` | Definem a estrutura `Processo`, leem os dados e listam o cadastro. |
| `fila_prioridade.c` e `fila_prioridade.h` | Inserem processos prontos em ordem, retiram o primeiro e liberam os nós. |
| `escalonador.c` e `escalonador.h` | Gerenciam o relógio, as chegadas, os resultados e a linha do tempo. |
| `metricas.c` e `metricas.h` | Calculam e exibem as métricas, a ordem e o Gantt textual. |
| [exemplos/](exemplos/) | Transcrição da execução e Gantt em PNG. |
| [testes/](testes/) | Arquivos de entrada, verificador automático e evidências. |
| [MATERIAL_ESTUDO.md](MATERIAL_ESTUDO.md) | Guia de preparação para a avaliação individual. |
| [RELATORIO.md](RELATORIO.md) | Resumo da implementação e da revisão. |

## Estruturas e decisões de projeto

- O **vetor dinâmico de processos** tem tamanho definido durante o cadastro e guarda a ordem original dos IDs. Cada registro tem os campos `id`, `tempoChegada`, `duracao`, `prioridade` e `tempoRestante`. O tempo restante começa igual à duração e chega a zero quando o processo termina.
- O **vetor de ponteiros ordenado por chegada** permite consultar a próxima chegada sem percorrer todo o cadastro a cada escolha. A ordenação reorganiza os ponteiros e mantém os registros na ordem original.
- A **fila de prioridade** é uma lista encadeada ordenada que guarda ponteiros para os processos já disponíveis. Cada nó é criado na inserção e liberado na retirada. A busca da posição pode percorrer a fila, enquanto retirar o melhor processo exige apenas acessar o primeiro nó.
- O **vetor de resultados** guarda início e conclusão na mesma posição do processo no cadastro. O **vetor de intervalos** guarda a linha do tempo e tem espaço para até dois intervalos por processo, considerando uma execução e um possível trecho ocioso anterior.
- Os tempos acumulados e as somas das métricas usam `long long`. Com os limites adotados, o relógio fica em até 1.001.000.000.000 e a soma de uma métrica individual em até 1.001.000.000.000.000. As divisões usam `double`.

## Funcionamento do algoritmo

1. Comece o relógio em zero e ordene os ponteiros por chegada.
2. Se a fila estiver vazia e a próxima chegada estiver no futuro, registre o intervalo ocioso e avance o relógio até essa chegada.
3. Insira na fila todos os processos ainda não inseridos com chegada menor ou igual ao relógio. A inserção compara, nesta ordem, prioridade numérica, tempo de chegada e ID. Em todos os critérios, o menor valor vem primeiro.
4. Retire a cabeça da fila. Registre o início, some o tempo restante ao relógio, registre a conclusão e zere o tempo restante do processo.
5. Repita até concluir todos os processos. As chegadas durante uma execução entram na próxima decisão junto com quem já aguardava.

O vetor ordenado fornece a próxima chegada em tempo constante. A lista tem retirada em O(1) e inserção em O(n) no pior caso, resultando em até O(n²) para as inserções. As estruturas do simulador usam O(n) de memória.

## Métricas

| Métrica | Fórmula ou definição |
| --- | --- |
| Início | Instante em que o processo começa a executar. |
| CT, *Completion Time* | Instante em que o processo termina. |
| TAT, *Turnaround Time* | CT − chegada. |
| WT, *Waiting Time* | TAT − duração. |
| RT, *Response Time* | Início − chegada. |
| Tempo médio de espera | Soma de WT ÷ quantidade de processos. |
| Tempo médio de retorno | Soma de TAT ÷ quantidade de processos. |
| Tempo médio de resposta | Soma de RT ÷ quantidade de processos. |
| Vazão, *Throughput* | Quantidade de processos concluídos ÷ tempo total. |

O tempo total é medido **do instante zero até o último CT** e inclui toda a ociosidade inicial e entre processos. A vazão é dada em processos por unidade de tempo. O terminal usa ponto decimal. Exibe quatro casas nas médias e na vazão, com mais precisão quando quatro casas arredondariam a vazão para zero.

## Exemplo real de execução

O [registro do terminal](exemplos/exemplo_execucao.txt) mostra que P1 inicia no instante 0. Quando P1 termina no instante 4, P2 e P3 já estão prontos. P3 tem prioridade 1 e executa em seguida. P2 começa no instante 6. A ordem obtida foi **P1 → P3 → P2**.

| ID | Chegada | Duração | Prioridade | Início | CT | TAT | WT | RT |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| P1 | 0 | 4 | 3 | 0 | 4 | 4 | 0 | 0 |
| P2 | 1 | 3 | 2 | 6 | 9 | 8 | 5 | 5 |
| P3 | 2 | 2 | 1 | 4 | 6 | 4 | 2 | 2 |

Para P2, por exemplo, TAT = 9 − 1 = 8, WT = 8 − 3 = 5 e RT = 6 − 1 = 5. No conjunto, as médias de espera e resposta são 7 ÷ 3 = **2,3333**, a média de retorno é 16 ÷ 3 = **5,3333** e a vazão é 3 ÷ 9 = **0,3333** processo por unidade de tempo. Os resultados conferem com os valores esperados no enunciado.

```text
| P1 [0, 4) | P3 [4, 6) | P2 [6, 9) |
```

![Gantt do exemplo. P1 de 0 a 4, P3 de 4 a 6 e P2 de 6 a 9.](exemplos/diagrama_gantt.png)

## Testes realizados

No Linux, o programa foi compilado com GCC, C11 e os avisos tratados como erros. Os nove casos funcionais conferem a ordem, os intervalos, as métricas, as entradas inválidas e os limites do cadastro. A versão com AddressSanitizer, LeakSanitizer e UndefinedBehaviorSanitizer repetiu a suíte e passou por sete falhas de alocação forçadas.

O [roteiro de testes](testes/casos_de_teste.md) detalha as entradas, os resultados esperados e os comandos de reprodução. A [saída real da suíte](testes/resultados.txt) registra as verificações aprovadas.

## Limitações

O simulador usa uma CPU, duração conhecida, prioridade fixa e tempos inteiros. O modelo considera nulo o custo da troca de processos. Com prioridades fixas, uma sequência contínua de chegadas mais prioritárias poderia prolongar a espera de um processo menos prioritário. No cadastro finito do simulador, todos os processos terminam. A verificação automatizada foi executada no Linux.

## Conclusão

A fila ordenada permite aplicar a prioridade a cada escolha entre processos que já chegaram. Os registros de início e conclusão permitem conferir diretamente as métricas com a linha do tempo, inclusive quando a CPU fica ociosa.
