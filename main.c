#include "escalonador.h"
#include <ctype.h>
#include <stdio.h>

#define MAX_PROCESSOS 100
#define MAX_VALOR 9999

static int lerValor(const char rotulo[], int minimo, int maximo)
{
    int valor;
    printf("%s [%d a %d]: ", rotulo, minimo, maximo);
    // O limite de cinco caracteres evita estouro ao ler um inteiro.
    if (scanf("%5d", &valor) == 1 && valor >= minimo && valor <= maximo) {
        int separador = getchar();
        if (separador == EOF || isspace(separador)) {
            return valor;
        }
    }
    printf("Entrada inválida. Cadastro encerrado.\n");
    return -1;
}

int main(void)
{
    static Processo processos[MAX_PROCESSOS];
    printf("Escalonamento por prioridade não preemptivo\n");

    int quantidade = lerValor("Quantidade de processos", 1, MAX_PROCESSOS);
    if (quantidade == -1) {
        return 1;
    }

    for (int i = 0; i < quantidade; i++) {
        printf("\nProcesso P%d\n", i + 1);
        processos[i].id = i + 1;
        processos[i].chegada = lerValor("Tempo de chegada", 0, MAX_VALOR);
        if (processos[i].chegada == -1) {
            return 1;
        }
        processos[i].duracao = lerValor("Duração", 1, MAX_VALOR);
        if (processos[i].duracao == -1) {
            return 1;
        }
        processos[i].prioridade = lerValor("Prioridade (menor valor primeiro)", 0, MAX_VALOR);
        if (processos[i].prioridade == -1) {
            return 1;
        }
        processos[i].tempoRestante = processos[i].duracao;
    }

    int tempoTotal = escalonar(processos, quantidade);
    exibirResultados(processos, quantidade, tempoTotal);
    return 0;
}
