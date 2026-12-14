#include <stdint.h>
#include <stdlib.h>
#include "fila.h"

#define CAPACIDADE_PADRAO 4

struct fila {
    Paciente *dados;     /* vetor circular */
    size_t    inicio;    /* indice do primeiro elemento */
    size_t    tamanho;   /* quantidade de elementos */
    size_t    capacidade;
};

/* Dobra a capacidade, "desenrolando" o vetor circular. Retorna 1 se ok. */
static int fila_crescer(Fila *f) {
    if (f->capacidade > SIZE_MAX / 2 / sizeof(Paciente)) return 0;
    size_t nova = f->capacidade * 2;
    Paciente *novo = malloc(nova * sizeof *novo);
    if (novo == NULL) return 0;
    for (size_t i = 0; i < f->tamanho; i++)
        novo[i] = f->dados[(f->inicio + i) % f->capacidade];
    free(f->dados);
    f->dados = novo;
    f->inicio = 0;
    f->capacidade = nova;
    return 1;
}

Fila *fila_criar(size_t capacidade_inicial) {
    if (capacidade_inicial == 0) capacidade_inicial = CAPACIDADE_PADRAO;
    if (capacidade_inicial > SIZE_MAX / sizeof(Paciente)) return NULL;
    Fila *f = malloc(sizeof *f);
    if (f == NULL) return NULL;
    f->dados = malloc(capacidade_inicial * sizeof *f->dados);
    if (f->dados == NULL) {
        free(f);
        return NULL;
    }
    f->inicio = 0;
    f->tamanho = 0;
    f->capacidade = capacidade_inicial;
    return f;
}

void fila_destruir(Fila *f) {
    if (f == NULL) return;
    free(f->dados);
    free(f);
}

StatusFila fila_enfileirar(Fila *f, Paciente p) {
    if (f == NULL) return FILA_ERRO_ARG;
    if (f->tamanho == f->capacidade && !fila_crescer(f)) return FILA_ERRO_MEMORIA;
    f->dados[(f->inicio + f->tamanho) % f->capacidade] = p;
    f->tamanho++;
    return FILA_OK;
}

StatusFila fila_desenfileirar(Fila *f, Paciente *saida) {
    if (f == NULL) return FILA_ERRO_ARG;
    if (f->tamanho == 0) return FILA_ERRO_VAZIA;
    if (saida != NULL) *saida = f->dados[f->inicio];
    f->inicio = (f->inicio + 1) % f->capacidade;
    f->tamanho--;
    return FILA_OK;
}

StatusFila fila_frente(const Fila *f, Paciente *saida) {
    if (f == NULL || saida == NULL) return FILA_ERRO_ARG;
    if (f->tamanho == 0) return FILA_ERRO_VAZIA;
    *saida = f->dados[f->inicio];
    return FILA_OK;
}

size_t fila_tamanho(const Fila *f) {
    return f == NULL ? 0 : f->tamanho;
}

int fila_vazia(const Fila *f) {
    return f == NULL || f->tamanho == 0;
}
