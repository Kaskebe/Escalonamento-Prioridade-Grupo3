#ifndef ESCALONADOR_H
#define ESCALONADOR_H

typedef struct {
    int id;
    int chegada;
    int duracao;
    int prioridade;
    int tempoRestante;
    int inicio;
    int termino;
    int retorno;
    int espera;
    int resposta;
} Processo;

int escalonar(Processo processos[], int quantidade);
void exibirResultados(const Processo processos[], int quantidade, int tempoTotal);

#endif
