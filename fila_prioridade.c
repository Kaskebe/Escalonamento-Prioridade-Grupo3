#include "fila_prioridade.h"

#include <stdlib.h>

struct NoFila {
    Processo *processo;
    NoFila *proximo;
};

static bool precede(const Processo *a, const Processo *b)
{
    if (a->prioridade != b->prioridade) {
        return a->prioridade < b->prioridade;
    }
    if (a->tempoChegada != b->tempoChegada) {
        return a->tempoChegada < b->tempoChegada;
    }
    return a->id < b->id;
}

bool inserirNaFila(FilaPrioridade *fila, Processo *processo)
{
    NoFila *novo = malloc(sizeof *novo);
    if (novo == NULL) {
        return false;
    }

    /* elo aponta para o campo que precisará apontar para o novo nó. */
    NoFila **elo = &fila->inicio;
    while (*elo != NULL && precede((*elo)->processo, processo)) {
        elo = &(*elo)->proximo;
    }

    novo->processo = processo;
    novo->proximo = *elo;
    *elo = novo;
    return true;
}

Processo *retirarDaFila(FilaPrioridade *fila)
{
    NoFila *primeiro = fila->inicio;
    if (primeiro == NULL) {
        return NULL;
    }

    Processo *processo = primeiro->processo;
    fila->inicio = primeiro->proximo;
    free(primeiro);
    return processo;
}

void liberarFila(FilaPrioridade *fila)
{
    while (fila->inicio != NULL) {
        retirarDaFila(fila);
    }
}
