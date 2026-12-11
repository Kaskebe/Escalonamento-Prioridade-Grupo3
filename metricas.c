#include "metricas.h"

#include <stdio.h>

static void exibirOrdem(const Simulacao *simulacao)
{
    fputs("\nOrdem de execução:", stdout);
    const char *separador = " ";
    for (size_t i = 0; i < simulacao->quantidadeIntervalos; ++i) {
        int id = simulacao->intervalos[i].idProcesso;
        if (id != 0) {
            printf("%sP%d", separador, id);
            separador = " -> ";
        }
    }
    putchar('\n');
}

static void exibirGantt(const Simulacao *simulacao)
{
    puts("\nDiagrama de Gantt (intervalos [início, fim))");
    for (size_t i = 0; i < simulacao->quantidadeIntervalos; ++i) {
        const Intervalo *intervalo = &simulacao->intervalos[i];
        if (intervalo->idProcesso == 0) {
            fputs("| CPU ociosa ", stdout);
        } else {
            printf("| P%d ", intervalo->idProcesso);
        }
        printf("[%lld, %lld) ", intervalo->inicio, intervalo->fim);

        if ((i + 1) % 4 == 0 || i + 1 == simulacao->quantidadeIntervalos) {
            puts("|");
        }
    }
}

void exibirResultados(const Processo *processos, size_t quantidade,
                       const Simulacao *simulacao)
{
    long long somaRetorno = 0;
    long long somaEspera = 0;
    long long somaResposta = 0;

    exibirOrdem(simulacao);
    puts("\nMétricas individuais");
    printf("%-6s %10s %10s %10s %13s %13s %13s %13s %13s\n",
           "ID", "Chegada", "Duracao", "Prioridade", "Inicio", "CT", "TAT", "WT", "RT");
    for (size_t i = 0; i < quantidade; ++i) {
        const Processo *processo = &processos[i];
        const Resultado *resultado = &simulacao->resultados[i];

        long long retorno = resultado->conclusao - processo->tempoChegada;
        long long espera = retorno - processo->duracao;
        long long resposta = resultado->inicio - processo->tempoChegada;
        somaRetorno += retorno;
        somaEspera += espera;
        somaResposta += resposta;

        printf("P%-5d %10d %10d %10d %13lld %13lld %13lld %13lld %13lld\n",
               processo->id, processo->tempoChegada, processo->duracao, processo->prioridade,
               resultado->inicio, resultado->conclusao, retorno, espera, resposta);
    }

    puts("\nMétricas gerais");
    printf("Tempo médio de espera: %.4f\n", (double)somaEspera / (double)quantidade);
    printf("Tempo médio de retorno: %.4f\n", (double)somaRetorno / (double)quantidade);
    printf("Tempo médio de resposta: %.4f\n", (double)somaResposta / (double)quantidade);
    printf("Tempo total da simulação: %lld\n", simulacao->tempoTotal);

    double vazao = (double)quantidade / (double)simulacao->tempoTotal;
    fputs("Vazão (Throughput): ", stdout);
    /* Preserva taxas positivas que seriam exibidas como zero com quatro casas. */
    printf(vazao < 0.00005 ? "%.12g" : "%.4f", vazao);
    puts(" processo(s) por unidade de tempo");

    exibirGantt(simulacao);
}
