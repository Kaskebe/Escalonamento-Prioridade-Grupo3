#include "processo.h"

#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum {
    LIMITE_PROCESSOS = 1000,
    LIMITE_VALOR = 1000000000
};

/* Lê a linha inteira para que uma entrada inválida não afete o próximo campo. */
static bool lerInteiro(const char *rotulo, int minimo, int maximo, int *valor)
{
    char linha[128];

    for (;;) {
        printf("%s [%d a %d]: ", rotulo, minimo, maximo);
        fflush(stdout);

        size_t tamanho = 0;
        bool linhaInvalida = false;
        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            if (tamanho == sizeof linha - 1 || caractere == '\0') {
                linhaInvalida = true;
            } else {
                linha[tamanho++] = (char)caractere;
            }
        }

        if (ferror(stdin) || (caractere == EOF && tamanho == 0 && !linhaInvalida)) {
            fputs("Entrada encerrada antes de concluir o cadastro.\n", stderr);
            return false;
        }

        linha[tamanho] = '\0';
        errno = 0;
        char *fim;
        long numero = strtol(linha, &fim, 10);
        if (!linhaInvalida && fim != linha && errno == 0) {
            while (isspace((unsigned char)*fim)) {
                ++fim;
            }
            if (*fim == '\0' && numero >= minimo && numero <= maximo) {
                *valor = (int)numero;
                return true;
            }
        }

        puts("Entrada inválida. Digite um número inteiro no intervalo indicado.");
    }
}

Processo *cadastrarProcessos(size_t *quantidade)
{
    int total;
    if (!lerInteiro("Quantidade de processos", 1, LIMITE_PROCESSOS, &total)) {
        return NULL;
    }

    *quantidade = (size_t)total;
    Processo *processos = malloc(*quantidade * sizeof *processos);
    if (processos == NULL) {
        fputs("Memória insuficiente para cadastrar os processos.\n", stderr);
        return NULL;
    }

    for (size_t i = 0; i < *quantidade; ++i) {
        Processo *processo = &processos[i];
        processo->id = (int)i + 1;
        printf("\nProcesso P%d\n", processo->id);
        if (!lerInteiro("Tempo de chegada", 0, LIMITE_VALOR, &processo->tempoChegada) ||
            !lerInteiro("Duração", 1, LIMITE_VALOR, &processo->duracao) ||
            !lerInteiro("Prioridade (menor valor atende primeiro)", 0, LIMITE_VALOR,
                        &processo->prioridade)) {
            free(processos);
            return NULL;
        }
        processo->tempoRestante = processo->duracao;
    }
    return processos;
}

void exibirProcessos(const Processo *processos, size_t quantidade)
{
    puts("\nProcessos cadastrados");
    printf("%-6s %10s %10s %10s\n", "ID", "Chegada", "Duracao", "Prioridade");
    for (size_t i = 0; i < quantidade; ++i) {
        printf("P%-5d %10d %10d %10d\n", processos[i].id, processos[i].tempoChegada,
               processos[i].duracao, processos[i].prioridade);
    }
}
