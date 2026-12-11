# Escalonamento por prioridade não preemptivo

Trabalho de Estrutura de Dados do Instituto Federal do Acre (IFAC), Campus Rio Branco. Curso de Tecnologia em Sistemas para Internet, 2º período.

**Professor** Jonas Pontes

**Grupo 3** Thierry, Sandro, Kalebe e Matheus Barreto

O simulador recebe os dados dos processos pelo terminal e mostra a ordem em que eles ocupam a CPU, junto com as métricas da simulação.

## Como executar

No Linux, use GCC na raiz do projeto.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c escalonador.c -o simulador
./simulador
```

No Windows, com GCC do MinGW-w64 disponível, use o PowerShell.

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c escalonador.c -o simulador.exe
.\simulador.exe
```

Digite a quantidade de processos e, para cada um, informe chegada, duração e prioridade. Os IDs seguem a ordem de cadastro. O programa aceita de 1 a 100 processos, chegada e prioridade de 0 a 9.999 e duração de 1 a 9.999. Cada valor é um inteiro decimal de até cinco caracteres, contando um eventual sinal. Uma entrada inválida encerra o cadastro com uma mensagem.

## Organização e algoritmo

| Arquivo | Função |
| --- | --- |
| `main.c` | Lê os dados e chama a simulação e a apresentação dos resultados. |
| `escalonador.c` | Seleciona os processos, calcula as métricas e mostra a ordem e a tabela. |
| `escalonador.h` | Define a estrutura `Processo` e declara as funções do escalonador. |
| [exemplo_execucao.txt](exemplo_execucao.txt) | Registro de uma execução real. |
| [diagrama_gantt.png](diagrama_gantt.png) | Diagrama de Gantt do exemplo. |

O vetor estático tem espaço para 100 processos. Ele mantém os registros na ordem de cadastro, facilita o acesso por índice e é simples de percorrer. Cada registro guarda os dados de entrada e os resultados daquele processo. O tempo restante começa igual à duração e passa a zero após a conclusão.

1. O relógio começa em zero. A cada escolha, um laço percorre o vetor e considera os processos que já chegaram e ainda têm tempo restante.
2. O menor número de prioridade vence. No empate, vence a chegada mais antiga. Se as chegadas também forem iguais, vence o menor ID.
3. O processo escolhido executa até terminar. O relógio avança a duração inteira, e as métricas são registradas.
4. Quando a CPU fica ociosa, o relógio avança até a próxima chegada. A simulação acaba quando todos os processos foram concluídos.

## Métricas

| Métrica | Cálculo |
| --- | --- |
| CT, tempo de conclusão | Instante em que o processo termina. |
| TAT, tempo de retorno | CT − chegada. |
| WT, tempo de espera | TAT − duração. |
| RT, tempo de resposta | Início − chegada. |
| Médias de espera, retorno e resposta | Soma de cada métrica dividida pela quantidade de processos. |
| Vazão (*throughput*) | Processos concluídos divididos pelo tempo total, do instante zero até o último CT, incluindo a ociosidade. |

## Exemplo

P1 chega no instante 0 e executa até 4. Nesse intervalo chegam P2 e P3. No instante 4, P3 tem a maior prioridade e passa à frente de P2. A ordem é **P1 → P3 → P2**. As médias de espera, retorno e resposta são 2,3333, 5,3333 e 2,3333. A vazão é 3 ÷ 9, ou 0,3333 processo por unidade de tempo. [Registro da execução](exemplo_execucao.txt)

![Gantt do exemplo com P1 de 0 a 4, P3 de 4 a 6 e P2 de 6 a 9.](diagrama_gantt.png)

## Testes e limitações

A compilação com GCC no Linux passou com os avisos tratados como erros. Foram conferidos manualmente os seguintes casos.

| Caso | Resultado conferido |
| --- | --- |
| Um processo de duração 5 | Conclusão em 5, espera e resposta iguais a zero. |
| Prioridades diferentes e chegadas durante uma execução | P1 terminou antes de P3 assumir a CPU. Ordem, métricas e vazão conferiram com o exemplo. |
| Mesma prioridade e cadastro fora da ordem de chegada | O processo que chegou antes entrou primeiro entre os disponíveis. |
| Mesma prioridade e chegada | O menor ID venceu o empate. |
| Ociosidade inicial e entre processos | A CPU ficou ociosa de 0 a 3 e de 5 a 10. A vazão foi 3 ÷ 15 = 0,2000. |
| Entradas inválidas e limites | Campos inválidos encerraram o cadastro. O cadastro aceitou 100 processos com os valores máximos permitidos. |

O modelo usa uma CPU, prioridades fixas, tempos inteiros e custo zero de troca de processo. O Gantt em imagem ilustra a execução de exemplo.
