#include <stdlib.h>
#include "lista.h"

/* No duplamente encadeado. */
typedef struct no {
    Paciente   dado;
    struct no *ant;
    struct no *prox;
} No;

struct lista {
    No    *sentinela; /* sentinela->prox = primeiro; sentinela->ant = ultimo */
    size_t tamanho;
};

struct lista_iter {
    Lista *lista;
    No    *atual;     /* == lista->sentinela quando o iterador esta no fim */
};

/* ------------------------- funcoes auxiliares ------------------------- */

/* Insere um novo no imediatamente antes de 'ref'. */
static StatusLista inserir_antes_de(Lista *l, No *ref, Paciente p) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL) return LISTA_ERRO_MEMORIA;
    novo->dado = p;
    novo->prox = ref;
    novo->ant = ref->ant;
    ref->ant->prox = novo;
    ref->ant = novo;
    l->tamanho++;
    return LISTA_OK;
}

/* Desencadeia e libera o no 'n' (nunca o sentinela). */
static void remover_no(Lista *l, No *n) {
    n->ant->prox = n->prox;
    n->prox->ant = n->ant;
    free(n);
    l->tamanho--;
}

/* ------------------------------- Lista ------------------------------- */

Lista *lista_criar(void) {
    Lista *l = malloc(sizeof *l);
    if (l == NULL) return NULL;
    l->sentinela = malloc(sizeof *l->sentinela);
    if (l->sentinela == NULL) {
        free(l);
        return NULL;
    }
    l->sentinela->prox = l->sentinela; /* circular: aponta para si mesmo */
    l->sentinela->ant = l->sentinela;
    l->tamanho = 0;
    return l;
}

void lista_destruir(Lista *l) {
    if (l == NULL) return;
    No *n = l->sentinela->prox;
    while (n != l->sentinela) {
        No *prox = n->prox;
        free(n);
        n = prox;
    }
    free(l->sentinela);
    free(l);
}

StatusLista lista_inserir_inicio(Lista *l, Paciente p) {
    if (l == NULL) return LISTA_ERRO_ARG;
    return inserir_antes_de(l, l->sentinela->prox, p);
}

StatusLista lista_inserir_fim(Lista *l, Paciente p) {
    if (l == NULL) return LISTA_ERRO_ARG;
    return inserir_antes_de(l, l->sentinela, p);
}

StatusLista lista_remover_inicio(Lista *l, Paciente *saida) {
    if (l == NULL) return LISTA_ERRO_ARG;
    if (l->tamanho == 0) return LISTA_ERRO_VAZIA;
    No *n = l->sentinela->prox;
    if (saida != NULL) *saida = n->dado;
    remover_no(l, n);
    return LISTA_OK;
}

StatusLista lista_remover_fim(Lista *l, Paciente *saida) {
    if (l == NULL) return LISTA_ERRO_ARG;
    if (l->tamanho == 0) return LISTA_ERRO_VAZIA;
    No *n = l->sentinela->ant;
    if (saida != NULL) *saida = n->dado;
    remover_no(l, n);
    return LISTA_OK;
}

StatusLista lista_consultar_inicio(const Lista *l, Paciente *saida) {
    if (l == NULL || saida == NULL) return LISTA_ERRO_ARG;
    if (l->tamanho == 0) return LISTA_ERRO_VAZIA;
    *saida = l->sentinela->prox->dado;
    return LISTA_OK;
}

StatusLista lista_consultar_fim(const Lista *l, Paciente *saida) {
    if (l == NULL || saida == NULL) return LISTA_ERRO_ARG;
    if (l->tamanho == 0) return LISTA_ERRO_VAZIA;
    *saida = l->sentinela->ant->dado;
    return LISTA_OK;
}

size_t lista_tamanho(const Lista *l) {
    return l == NULL ? 0 : l->tamanho;
}

int lista_vazia(const Lista *l) {
    return l == NULL || l->tamanho == 0;
}

/* ------------------------------ Iterador ------------------------------ */

ListaIter *lista_iter_criar(Lista *l) {
    if (l == NULL) return NULL;
    ListaIter *it = malloc(sizeof *it);
    if (it == NULL) return NULL;
    it->lista = l;
    it->atual = l->sentinela->prox;
    return it;
}

void lista_iter_destruir(ListaIter *it) {
    free(it);
}

int lista_iter_fim(const ListaIter *it) {
    return it == NULL || it->atual == it->lista->sentinela;
}

const Paciente *lista_iter_atual(const ListaIter *it) {
    if (lista_iter_fim(it)) return NULL;
    return &it->atual->dado;
}

void lista_iter_proximo(ListaIter *it) {
    if (lista_iter_fim(it)) return;
    it->atual = it->atual->prox;
}

StatusLista lista_iter_inserir_antes(ListaIter *it, Paciente p) {
    if (it == NULL) return LISTA_ERRO_ARG;
    return inserir_antes_de(it->lista, it->atual, p);
}

StatusLista lista_iter_remover(ListaIter *it, Paciente *saida) {
    if (it == NULL) return LISTA_ERRO_ARG;
    if (lista_iter_fim(it)) return LISTA_ERRO_FIM;
    No *removido = it->atual;
    if (saida != NULL) *saida = removido->dado;
    it->atual = removido->prox;
    remover_no(it->lista, removido);
    return LISTA_OK;
}
