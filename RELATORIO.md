# Relatório de implementação e revisão

**IFAC, Campus Rio Branco · Estrutura de Dados · Grupo 3**

O trabalho implementa em C11 o escalonamento por prioridade não preemptivo para uma CPU. O cadastro usa um vetor dinâmico de processos, e a seleção usa uma fila de prioridade encadeada contendo os processos já disponíveis. O programa mostra cadastro, ordem, métricas e Gantt textual.

## Revisão pelos critérios da disciplina

| Critério | Conferência realizada |
| --- | --- |
| Algoritmo | A ordem do exemplo foi P1 → P3 → P2. Foram conferidos os desempates, a espera de chegadas prioritárias durante uma execução e os avanços do relógio na ociosidade. |
| Estruturas de dados | Foram verificados a ordenação das chegadas por meio de ponteiros, as inserções e retiradas na fila e o uso dos vetores para resultados e intervalos. |
| Métricas | O exemplo conferiu CTs 4, 9 e 6, somas de espera e resposta iguais a 7, soma de retorno igual a 16 e vazão igual a 3 ÷ 9. O caso ocioso confirmou a inclusão de toda a ociosidade na vazão. |
| Organização | Cadastro, fila, escalonamento e métricas têm módulos próprios, com o fluxo principal em `main.c`. |
| Documentação e apresentação | O README contém instruções para Linux e Windows, a transcrição real, as fórmulas e o PNG. O guia de estudo descreve o fluxo do código e reúne perguntas para a avaliação individual. |

## Checklist técnico

- [x] Compilação com GCC em C11, com avisos tratados como erros.
- [x] Nove casos funcionais executados, incluindo os limites de cadastro e de relógio.
- [x] Nove casos repetidos sob sanitizadores e sete falhas de alocação forçadas, sem erros de memória, vazamentos ou comportamento indefinido reportados.
- [x] Métricas do exemplo conferidas manualmente e pelo verificador.
- [x] Transcrição de uma sessão real e diagrama PNG com limites 0, 4, 6 e 9 conferidos.
- [x] Documentação de compilação, casos de teste e material de estudo incluídos.

A validação ocorreu no Linux. A implementação usa prioridade fixa, uma CPU e tempos inteiros dentro dos limites definidos no [README](README.md). A [saída registrada](testes/resultados.txt) contém o resultado dos testes executados.
