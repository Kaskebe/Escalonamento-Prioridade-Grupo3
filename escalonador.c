#include "escalonador.h"
#include <stdio.h>

static int temPreferencia(Processo atual, Processo escolhido)
{
    if (atual.prioridade != escolhido.prioridade) {
        return atual.prioridade < escolhido.prioridade;
    }
    if (atual.chegada != escolhido.chegada) {
        return atual.chegada < escolhido.chegada;
    }
    return atual.id < escolhido.id;
}

int escalonar(Processo processos[], int quantidade)
{
    int relogio = 0;
    int concluidos = 0;
    printf("\nOrdem de execução: ");

    while (concluidos < quantidade) {
        int escolhido = -1;
        int proximaChegada = -1;

        for (int i = 0; i < quantidade; i++) {
            Processo atual = processos[i];
            if (atual.tempoRestante == 0) {
                continue;
            }
            if (atual.chegada > relogio) {
                if (proximaChegada == -1 || atual.chegada < proximaChegada) {
                    proximaChegada = atual.chegada;
                }
            } else if (escolhido == -1 || temPreferencia(atual, processos[escolhido])) {
                escolhido = i;
            }
        }

        if (escolhido == -1) {
            // A CPU está ociosa até a primeira chegada pendente.
            relogio = proximaChegada;
            continue;
        }

        // O processo escolhido ocupa a CPU até terminar.
        Processo atual = processos[escolhido];
        atual.inicio = relogio;
        relogio += atual.tempoRestante;
        atual.termino = relogio;
        atual.tempoRestante = 0;
        atual.retorno = atual.termino - atual.chegada;
        atual.espera = atual.retorno - atual.duracao;
        atual.resposta = atual.inicio - atual.chegada;
        processos[escolhido] = atual;

        if (concluidos > 0) {
            printf(" -> ");
        }
        printf("P%d", atual.id);
        concluidos++;
    }
    printf("\n");
    return relogio;
}

void exibirResultados(const Processo processos[], int quantidade, int tempoTotal)
{
    int somaEspera = 0, somaRetorno = 0, somaResposta = 0;
    printf("\n%-5s %7s %7s %10s %7s %7s %7s %7s %7s\n",
           "ID", "Chegada", "Duracao", "Prioridade", "Inicio", "CT", "TAT", "WT", "RT");
    for (int i = 0; i < quantidade; i++) {
        Processo atual = processos[i];
        printf("P%-4d %7d %7d %10d %7d %7d %7d %7d %7d\n",
               atual.id, atual.chegada, atual.duracao, atual.prioridade,
               atual.inicio, atual.termino, atual.retorno, atual.espera, atual.resposta);
        somaEspera += atual.espera;
        somaRetorno += atual.retorno;
        somaResposta += atual.resposta;
    }

    printf("\nTempo médio de espera: %.4f\n", (double)somaEspera / quantidade);
    printf("Tempo médio de retorno: %.4f\n", (double)somaRetorno / quantidade);
    printf("Tempo médio de resposta: %.4f\n", (double)somaResposta / quantidade);
    printf("Tempo total: %d\n", tempoTotal);
    printf("Vazão (Throughput): %.4f processo(s) por unidade de tempo\n",
           (double)quantidade / tempoTotal);
}
