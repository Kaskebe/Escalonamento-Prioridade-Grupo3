#ifndef ESCALONADOR_H
#define ESCALONADOR_H

#include "processo.h"
#include <stdbool.h>

typedef struct {
    long long inicio;
    long long conclusao;
} Resultado;

typedef struct {
    long long inicio;
    long long fim;
    int idProcesso; /* Zero representa CPU ociosa. */
} Intervalo;

typedef struct {
    Resultado *resultados;
    Intervalo *intervalos;
    size_t quantidadeIntervalos;
    long long tempoTotal;
} Simulacao;

/* Requer um vetor cadastrado e uma Simulacao inicializada com {0}. */
bool simularEscalonamento(Processo *processos, size_t quantidade, Simulacao *simulacao);
void liberarSimulacao(Simulacao *simulacao);

#endif
