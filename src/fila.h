/**
 * @file fila.h
 * @brief TAD Fila (FIFO) de pacientes.
 *
 * Implementacao: vetor circular alocado dinamicamente, que dobra de
 * capacidade quando fica cheio. O tipo Fila e opaco: a aplicacao so enxerga
 * ponteiros e usa exclusivamente as funcoes abaixo.
 *
 * Complexidades: criar/destruir O(1)/O(1), enfileirar O(1) amortizado,
 * desenfileirar O(1), frente O(1), tamanho O(1).
 */
#ifndef FILA_H
#define FILA_H

#include <stddef.h>
#include "paciente.h"

/** Tipo opaco da fila. */
typedef struct fila Fila;

/** Codigos de retorno das operacoes da fila. */
typedef enum {
    FILA_OK = 0,
    FILA_ERRO_ARG,      /**< Argumento invalido (ex.: ponteiro NULL). */
    FILA_ERRO_MEMORIA,  /**< Falha de alocacao. */
    FILA_ERRO_VAZIA     /**< Operacao invalida em fila vazia. */
} StatusFila;

/**
 * Cria uma fila vazia.
 * @param capacidade_inicial capacidade inicial (0 usa um valor padrao).
 * @return nova fila, ou NULL se faltar memoria.
 */
Fila *fila_criar(size_t capacidade_inicial);

/** Libera a fila e todos os recursos associados. Aceita NULL. */
void fila_destruir(Fila *f);

/** Insere um paciente no fim da fila (cresce automaticamente se necessario). */
StatusFila fila_enfileirar(Fila *f, Paciente p);

/** Remove o paciente da frente; se @p saida != NULL, copia o removido para ela. */
StatusFila fila_desenfileirar(Fila *f, Paciente *saida);

/** Copia o paciente da frente para @p saida sem remove-lo. */
StatusFila fila_frente(const Fila *f, Paciente *saida);

/** Numero de pacientes na fila. */
size_t fila_tamanho(const Fila *f);

/** Retorna 1 se a fila estiver vazia (ou for NULL), 0 caso contrario. */
int fila_vazia(const Fila *f);

#endif
