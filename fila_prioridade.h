#ifndef FILA_PRIORIDADE_H
#define FILA_PRIORIDADE_H

#include "processo.h"
#include <stdbool.h>

typedef struct NoFila NoFila;

typedef struct {
    NoFila *inicio;
} FilaPrioridade;

bool inserirNaFila(FilaPrioridade *fila, Processo *processo);
Processo *retirarDaFila(FilaPrioridade *fila);
void liberarFila(FilaPrioridade *fila);

#endif
