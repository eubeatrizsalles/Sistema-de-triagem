/**
 * @file lista.h
 * @brief TAD Lista de pacientes (duplamente encadeada, circular, com no sentinela).
 *
 * A lista e NAO ordenada: a API oferece insercao/remocao nas extremidades.
 * Operacoes em posicoes intermediarias (inserir no meio, remover um elemento
 * especifico) sao feitas exclusivamente por meio do iterador ListaIter.
 *
 * Complexidades: inserir/remover/consultar nas extremidades O(1);
 * iterador: criar/proximo/atual/inserir_antes/remover O(1); percorrer a lista O(n).
 */
#ifndef LISTA_H
#define LISTA_H

#include <stddef.h>
#include "paciente.h"

/** Tipo opaco da lista. */
typedef struct lista Lista;

/** Tipo opaco do iterador. */
typedef struct lista_iter ListaIter;

/** Codigos de retorno das operacoes da lista. */
typedef enum {
    LISTA_OK = 0,
    LISTA_ERRO_ARG,      /**< Argumento invalido (ex.: ponteiro NULL). */
    LISTA_ERRO_MEMORIA,  /**< Falha de alocacao. */
    LISTA_ERRO_VAZIA,    /**< Operacao invalida em lista vazia. */
    LISTA_ERRO_FIM       /**< Iterador ja passou do ultimo elemento. */
} StatusLista;

/* ------------------------------ Lista ------------------------------ */

/** Cria uma lista vazia. Retorna NULL se faltar memoria. */
Lista *lista_criar(void);

/** Libera a lista e todos os seus nos. Aceita NULL. */
void lista_destruir(Lista *l);

/** Insere no inicio da lista. */
StatusLista lista_inserir_inicio(Lista *l, Paciente p);

/** Insere no fim da lista. */
StatusLista lista_inserir_fim(Lista *l, Paciente p);

/** Remove o primeiro elemento; se @p saida != NULL, copia o removido. */
StatusLista lista_remover_inicio(Lista *l, Paciente *saida);

/** Remove o ultimo elemento; se @p saida != NULL, copia o removido. */
StatusLista lista_remover_fim(Lista *l, Paciente *saida);

/** Copia o primeiro elemento para @p saida sem remove-lo. */
StatusLista lista_consultar_inicio(const Lista *l, Paciente *saida);

/** Copia o ultimo elemento para @p saida sem remove-lo. */
StatusLista lista_consultar_fim(const Lista *l, Paciente *saida);

/** Numero de elementos. */
size_t lista_tamanho(const Lista *l);

/** Retorna 1 se a lista estiver vazia (ou for NULL), 0 caso contrario. */
int lista_vazia(const Lista *l);

/* ----------------------------- Iterador ---------------------------- */
/*
 * O iterador comeca no primeiro elemento e avanca ate "passar do fim".
 * ATENCAO: alterar a lista por fora do iterador (funcoes de insercao/remocao
 * da lista) enquanto um iterador esta em uso pode invalidar o iterador.
 */

/** Cria um iterador posicionado no primeiro elemento. NULL se faltar memoria. */
ListaIter *lista_iter_criar(Lista *l);

/** Libera o iterador (nao altera a lista). Aceita NULL. */
void lista_iter_destruir(ListaIter *it);

/** Retorna 1 se o iterador ja passou do ultimo elemento, 0 caso contrario. */
int lista_iter_fim(const ListaIter *it);

/**
 * Elemento atual (somente leitura), ou NULL se o iterador estiver no fim.
 * O ponteiro e valido ate o proximo avanco/remocao.
 */
const Paciente *lista_iter_atual(const ListaIter *it);

/** Avanca para o proximo elemento (sem efeito se ja estiver no fim). */
void lista_iter_proximo(ListaIter *it);

/**
 * Insere @p p imediatamente ANTES do elemento atual.
 * Se o iterador estiver no fim, insere no fim da lista.
 * O iterador continua apontando para o mesmo elemento de antes.
 */
StatusLista lista_iter_inserir_antes(ListaIter *it, Paciente p);

/**
 * Remove o elemento atual (copiando-o para @p saida, se != NULL) e
 * avanca o iterador para o proximo. LISTA_ERRO_FIM se nao ha elemento atual.
 */
StatusLista lista_iter_remover(ListaIter *it, Paciente *saida);

#endif
