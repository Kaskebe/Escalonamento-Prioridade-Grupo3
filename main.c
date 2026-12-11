#include "escalonador.h"
#include "metricas.h"
#include "processo.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    puts("Escalonamento por prioridade não preemptivo");

    size_t quantidade;
    Processo *processos = cadastrarProcessos(&quantidade);
    if (processos == NULL) {
        return EXIT_FAILURE;
    }

    exibirProcessos(processos, quantidade);

    Simulacao simulacao = {0};
    if (!simularEscalonamento(processos, quantidade, &simulacao)) {
        fputs("Memória insuficiente para executar a simulação.\n", stderr);
        free(processos);
        return EXIT_FAILURE;
    }

    exibirResultados(processos, quantidade, &simulacao);
    liberarSimulacao(&simulacao);
    free(processos);
    return EXIT_SUCCESS;
}
