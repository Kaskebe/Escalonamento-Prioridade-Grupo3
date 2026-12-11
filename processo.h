#ifndef PROCESSO_H
#define PROCESSO_H

#include <stddef.h>

typedef struct {
    int id;
    int tempoChegada;
    int duracao;
    int prioridade;
    int tempoRestante;
} Processo;

/* O chamador deve liberar o vetor retornado com free. */
Processo *cadastrarProcessos(size_t *quantidade);
void exibirProcessos(const Processo *processos, size_t quantidade);

#endif
