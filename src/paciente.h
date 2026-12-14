/**
 * @file paciente.h
 * @brief Tipo de dado "Paciente" armazenado pelas estruturas (Fila e Lista).
 *
 * Este header define apenas o dado transportado pelos TADs; nao faz parte
 * de nenhuma estrutura de dados.
 */
#ifndef PACIENTE_H
#define PACIENTE_H

#define PACIENTE_NOME_MAX   64
#define PACIENTE_QUEIXA_MAX 128

/** Niveis de prioridade (inspirado no Protocolo de Manchester). Menor valor = mais urgente. */
typedef enum {
    PRIORIDADE_INDEFINIDA = 0, /**< Ainda nao passou pela triagem. */
    PRIORIDADE_VERMELHO   = 1, /**< Emergencia. */
    PRIORIDADE_LARANJA    = 2, /**< Muito urgente. */
    PRIORIDADE_AMARELO    = 3, /**< Urgente. */
    PRIORIDADE_VERDE      = 4, /**< Pouco urgente. */
    PRIORIDADE_AZUL       = 5  /**< Nao urgente. */
} Prioridade;

/** Dados de um paciente. */
typedef struct {
    int           id;                          /**< Identificador unico. */
    char          nome[PACIENTE_NOME_MAX];     /**< Nome completo. */
    int           idade;                       /**< Idade em anos. */
    char          queixa[PACIENTE_QUEIXA_MAX]; /**< Motivo da consulta. */
    Prioridade    prioridade;                  /**< Definida na triagem. */
    unsigned long chegada;                     /**< Ordem de chegada (desempate FIFO). */
} Paciente;

/** Retorna o nome legivel da prioridade (ex.: "VERMELHO"). */
const char *prioridade_nome(Prioridade p);

/** Retorna 1 se p for uma prioridade valida para triagem (1..5), 0 caso contrario. */
int prioridade_valida(int p);

#endif
