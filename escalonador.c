#include "escalonador.h"

#include "fila_prioridade.h"
#include <stdlib.h>

static int compararChegadas(const void *a, const void *b)
{
    const Processo *primeiro = *(Processo *const *)a;
    const Processo *segundo = *(Processo *const *)b;

    if (primeiro->tempoChegada < segundo->tempoChegada) {
        return -1;
    }
    if (primeiro->tempoChegada > segundo->tempoChegada) {
        return 1;
    }
    return 0;
}

static void registrarIntervalo(Simulacao *simulacao, long long inicio,
                               long long fim, int idProcesso)
{
    simulacao->intervalos[simulacao->quantidadeIntervalos++] =
        (Intervalo){inicio, fim, idProcesso};
}

bool simularEscalonamento(Processo *processos, size_t quantidade, Simulacao *simulacao)
{
    Processo **chegadas = malloc(quantidade * sizeof *chegadas);
    simulacao->resultados = malloc(quantidade * sizeof *simulacao->resultados);

    /* Cada execução pode ser precedida por no máximo um período ocioso. */
    simulacao->intervalos = malloc(2 * quantidade * sizeof *simulacao->intervalos);
    if (chegadas == NULL || simulacao->resultados == NULL || simulacao->intervalos == NULL) {
        free(chegadas);
        liberarSimulacao(simulacao);
        return false;
    }

    for (size_t i = 0; i < quantidade; ++i) {
        chegadas[i] = &processos[i];
    }
    qsort(chegadas, quantidade, sizeof *chegadas, compararChegadas);

    FilaPrioridade fila = {0};
    size_t proximaChegada = 0;
    long long relogio = 0;
    for (size_t concluidos = 0; concluidos < quantidade; ++concluidos) {
        if (fila.inicio == NULL && chegadas[proximaChegada]->tempoChegada > relogio) {
            long long chegada = chegadas[proximaChegada]->tempoChegada;
            registrarIntervalo(simulacao, relogio, chegada, 0);
            relogio = chegada;
        }

        while (proximaChegada < quantidade && chegadas[proximaChegada]->tempoChegada <= relogio) {
            if (!inserirNaFila(&fila, chegadas[proximaChegada])) {
                liberarFila(&fila);
                free(chegadas);
                liberarSimulacao(simulacao);
                return false;
            }
            ++proximaChegada;
        }

        /* O processo retirado executa até o fim, mesmo se houver chegadas nesse intervalo. */
        Processo *atual = retirarDaFila(&fila);
        long long fim = relogio + atual->tempoRestante;
        simulacao->resultados[atual - processos] = (Resultado){relogio, fim};
        registrarIntervalo(simulacao, relogio, fim, atual->id);
        atual->tempoRestante = 0;
        relogio = fim;
    }

    simulacao->tempoTotal = relogio;
    free(chegadas);
    return true;
}

void liberarSimulacao(Simulacao *simulacao)
{
    free(simulacao->intervalos);
    free(simulacao->resultados);
    *simulacao = (Simulacao){0};
}
