/**
 * @file clinica.h
 * @brief Camada de aplicacao: regras de negocio do atendimento com triagem.
 *
 * Fluxo do paciente:
 *   1. Chega na recepcao            -> entra na FILA (ordem de chegada).
 *   2. Passa pela triagem           -> recebe uma cor de prioridade e entra na
 *                                      LISTA de espera, ordenada por
 *                                      (prioridade, ordem de chegada).
 *   3. Medico chama o proximo       -> sai do INICIO da lista.
 *   Extras: desistencia e reclassificacao (paciente piorou), que mexem no
 *   MEIO da lista e por isso usam o ITERADOR.
 *
 * Este modulo usa as estruturas apenas pelas APIs publicas (fila.h e lista.h).
 */
#ifndef CLINICA_H
#define CLINICA_H

#include <stdio.h>
#include <stddef.h>
#include "paciente.h"

typedef struct clinica Clinica;

typedef enum {
    CLINICA_OK = 0,
    CLINICA_ERRO_ARG,
    CLINICA_ERRO_MEMORIA,
    CLINICA_ERRO_VAZIA,       /**< Nao ha paciente para a operacao pedida. */
    CLINICA_NAO_ENCONTRADO    /**< Nenhum paciente com o id informado. */
} StatusClinica;

/** Cria a clinica (recepcao e lista de espera vazias). NULL se faltar memoria. */
Clinica *clinica_criar(void);

/** Libera tudo. Aceita NULL. */
void clinica_destruir(Clinica *c);

/** Registra a chegada de um paciente na recepcao; devolve o id gerado em @p id_saida (pode ser NULL). */
StatusClinica clinica_registrar_chegada(Clinica *c, const char *nome, int idade,
                                        const char *queixa, int *id_saida);

/** Consulta (sem remover) quem e o proximo a ser triado. */
StatusClinica clinica_proximo_da_recepcao(const Clinica *c, Paciente *saida);

/** Tria o primeiro da recepcao: define a prioridade e o coloca na lista de espera. */
StatusClinica clinica_triar_proximo(Clinica *c, Prioridade prioridade, Paciente *triado);

/** Chama para consulta o paciente de maior prioridade (mais antigo em caso de empate). */
StatusClinica clinica_chamar_proximo(Clinica *c, Paciente *chamado);

/** Remove da espera um paciente que desistiu. */
StatusClinica clinica_registrar_desistencia(Clinica *c, int id, Paciente *removido);

/** Muda a prioridade de quem ja esta aguardando (ex.: o quadro piorou). */
StatusClinica clinica_reclassificar(Clinica *c, int id, Prioridade nova);

/** Imprime a lista de espera em ordem de atendimento. */
void clinica_imprimir_espera(Clinica *c, FILE *out);

size_t        clinica_tamanho_recepcao(const Clinica *c);
size_t        clinica_tamanho_espera(const Clinica *c);
unsigned long clinica_total_atendidos(const Clinica *c);

#endif
