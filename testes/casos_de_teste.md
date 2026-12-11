# Casos de teste

O verificador usa a interface normal do terminal. Nos casos concluídos, ele confere o cadastro, a ordem, todos os campos de cada linha de métricas, cada intervalo de Gantt, as três médias, o tempo total e a vazão. Consulte a [saída registrada](resultados.txt).

| Caso | Cobertura | Resultado esperado |
| --- | --- | --- |
| [Exemplo obrigatório](exemplo_obrigatorio.txt) | Prioridades diferentes, chegadas durante a execução e espera de processo mais prioritário | P1 → P3 → P2. CTs 4, 9 e 6 para P1, P2 e P3. Médias de espera, retorno e resposta de 2,3333, 5,3333 e 2,3333. Vazão de 0,3333. |
| [Processo único](processo_unico.txt) | Um processo com espera zero | P1 em `[0, 5)`. CT e TAT de 5, WT e RT de 0. Vazão de 0,2000. |
| [Empate por chegada](empate_chegada.txt) | Prioridades iguais, cadastro fora de ordem e chegadas durante uma execução | P2 → P3 → P4 → P1. P1 tem o menor ID, mas chegou por último. Média de espera de 3,0000. |
| [Empate por ID](empate_id.txt) | Prioridade e chegada iguais de P2 e P3, prioridade máxima de P4 | P4 → P2 → P3 → P1. Média de espera de 3,2500 e vazão de 0,5000. |
| [CPU ociosa](cpu_ociosa.txt) | Ociosidade de início e entre processos, além de chegada no instante do último término | Ociosidade em `[0, 3)` e `[5, 10)`. P2 termina e P3 começa no instante 14. Vazão de 3 ÷ 15 = 0,2000. |
| [Entradas inválidas](entradas_invalidas.txt) | Quantidade de zero, negativa e acima do limite, caracteres, número fracionário, linha vazia, estouro, linha longa e campos fora da faixa | 16 avisos. P1 é aceito com chegada 2, duração 4 e prioridade 0. A última linha válida termina em EOF. |
| [Valores-limite](valores_limite.txt) | Chegada e duração máximas, prioridade nos dois extremos e relógio acima de 32 bits | P2 → P1, término em 3.000.000.000, com vazão positiva em notação científica. |
| [Entrada interrompida](entrada_interrompida.txt) | EOF após preencher P1 e parte de P2 | Saída com erro e liberação do vetor de cadastro parcialmente preenchido. |
| Quantidade máxima, gerada pelo verificador | 1.000 processos com chegada e duração máximas e prioridade igual | Ordem crescente de ID, com CT final de 1.001.000.000.000. |
| Falhas de alocação, com o exemplo obrigatório | Falha forçada individualmente em cada uma das sete chamadas de `malloc` desse caminho | Código de erro, mensagem adequada e liberação do que já foi alocado. A sétima falha ocorre com um nó já na fila. |

## Reprodução no Linux

A suíte funcional requer GCC e Python 3. Execute a partir da raiz do repositório.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror main.c processo.c fila_prioridade.c escalonador.c metricas.c -o simulador
python3 testes/executar_testes.py ./simulador
```

A compilação a seguir habilita AddressSanitizer, LeakSanitizer e UndefinedBehaviorSanitizer. A opção `--wrap=malloc` do vinculador GNU habilita as sete injeções de falha com `falha_alocacao.c`. Esse código só é vinculado ao binário de teste.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -g -fno-omit-frame-pointer -fno-pie -no-pie \
    -fsanitize=address,undefined main.c processo.c fila_prioridade.c escalonador.c metricas.c \
    testes/falha_alocacao.c -Wl,--wrap=malloc -o simulador_asan
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 UBSAN_OPTIONS=halt_on_error=1 \
    python3 testes/executar_testes.py ./simulador_asan --falhas-alocacao
```
