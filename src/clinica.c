#include <stdlib.h>
#include <string.h>
#include "clinica.h"
#include "fila.h"
#include "lista.h"

struct clinica {
    Fila         *recepcao;      /* aguardando triagem (FIFO)               */
    Lista        *espera;        /* aguardando medico (ordem de prioridade) */
    int           proximo_id;
    unsigned long contador_chegada;
    unsigned long atendidos;
};

/* ------------------------- funcoes auxiliares ------------------------- */

/* Retorna 1 se 'a' deve ser atendido antes de 'b'. */
static int atende_antes(const Paciente *a, const Paciente *b) {
    if (a->prioridade != b->prioridade) return a->prioridade < b->prioridade;
    return a->chegada < b->chegada;
}

/* Insere mantendo a lista ordenada: percorre com o iterador ate achar o
 * primeiro paciente que deve ser atendido depois de 'p' e insere antes dele. */
static StatusClinica inserir_ordenado(Lista *espera, Paciente p) {
    ListaIter *it = lista_iter_criar(espera);
    if (it == NULL) return CLINICA_ERRO_MEMORIA;
    while (!lista_iter_fim(it) && !atende_antes(&p, lista_iter_atual(it)))
        lista_iter_proximo(it);
    StatusLista s = lista_iter_inserir_antes(it, p);
    lista_iter_destruir(it);
    return s == LISTA_OK ? CLINICA_OK : CLINICA_ERRO_MEMORIA;
}

/* ------------------------------- API ---------------------------------- */

Clinica *clinica_criar(void) {
    Clinica *c = malloc(sizeof *c);
    if (c == NULL) return NULL;
    c->recepcao = fila_criar(0);
    c->espera = lista_criar();
    if (c->recepcao == NULL || c->espera == NULL) {
        fila_destruir(c->recepcao);
        lista_destruir(c->espera);
        free(c);
        return NULL;
    }
    c->proximo_id = 1;
    c->contador_chegada = 0;
    c->atendidos = 0;
    return c;
}

void clinica_destruir(Clinica *c) {
    if (c == NULL) return;
    fila_destruir(c->recepcao);
    lista_destruir(c->espera);
    free(c);
}

StatusClinica clinica_registrar_chegada(Clinica *c, const char *nome, int idade,
                                        const char *queixa, int *id_saida) {
    if (c == NULL || nome == NULL || nome[0] == '\0' || idade < 0 || idade > 130)
        return CLINICA_ERRO_ARG;

    Paciente p;
    memset(&p, 0, sizeof p);
    p.id = c->proximo_id;
    snprintf(p.nome, sizeof p.nome, "%s", nome);
    snprintf(p.queixa, sizeof p.queixa, "%s", queixa != NULL ? queixa : "");
    p.idade = idade;
    p.prioridade = PRIORIDADE_INDEFINIDA;
    p.chegada = c->contador_chegada;

    if (fila_enfileirar(c->recepcao, p) != FILA_OK) return CLINICA_ERRO_MEMORIA;
    c->proximo_id++;
    c->contador_chegada++;
    if (id_saida != NULL) *id_saida = p.id;
    return CLINICA_OK;
}

StatusClinica clinica_proximo_da_recepcao(const Clinica *c, Paciente *saida) {
    if (c == NULL || saida == NULL) return CLINICA_ERRO_ARG;
    return fila_frente(c->recepcao, saida) == FILA_OK ? CLINICA_OK : CLINICA_ERRO_VAZIA;
}

StatusClinica clinica_triar_proximo(Clinica *c, Prioridade prioridade, Paciente *triado) {
    if (c == NULL || !prioridade_valida(prioridade)) return CLINICA_ERRO_ARG;

    Paciente p;
    if (fila_frente(c->recepcao, &p) != FILA_OK) return CLINICA_ERRO_VAZIA;

    p.prioridade = prioridade;
    /* Primeiro insere na lista; so depois tira da fila. Se faltar memoria,
     * o paciente continua na recepcao e nada se perde. */
    StatusClinica s = inserir_ordenado(c->espera, p);
    if (s != CLINICA_OK) return s;
    fila_desenfileirar(c->recepcao, NULL);

    if (triado != NULL) *triado = p;
    return CLINICA_OK;
}

StatusClinica clinica_chamar_proximo(Clinica *c, Paciente *chamado) {
    if (c == NULL) return CLINICA_ERRO_ARG;
    if (lista_remover_inicio(c->espera, chamado) != LISTA_OK) return CLINICA_ERRO_VAZIA;
    c->atendidos++;
    return CLINICA_OK;
}

StatusClinica clinica_registrar_desistencia(Clinica *c, int id, Paciente *removido) {
    if (c == NULL) return CLINICA_ERRO_ARG;
    ListaIter *it = lista_iter_criar(c->espera);
    if (it == NULL) return CLINICA_ERRO_MEMORIA;

    StatusClinica resultado = CLINICA_NAO_ENCONTRADO;
    while (!lista_iter_fim(it)) {
        if (lista_iter_atual(it)->id == id) {
            lista_iter_remover(it, removido);
            resultado = CLINICA_OK;
            break;
        }
        lista_iter_proximo(it);
    }
    lista_iter_destruir(it);
    return resultado;
}

StatusClinica clinica_reclassificar(Clinica *c, int id, Prioridade nova) {
    if (c == NULL || !prioridade_valida(nova)) return CLINICA_ERRO_ARG;

    /* 1) localiza o paciente */
    Paciente atual = {0};
    int achou = 0;
    ListaIter *it = lista_iter_criar(c->espera);
    if (it == NULL) return CLINICA_ERRO_MEMORIA;
    while (!lista_iter_fim(it) && !achou) {
        if (lista_iter_atual(it)->id == id) {
            atual = *lista_iter_atual(it);
            achou = 1;
        } else {
            lista_iter_proximo(it);
        }
    }
    if (!achou) {
        lista_iter_destruir(it);
        return CLINICA_NAO_ENCONTRADO;
    }
    if (atual.prioridade == nova) {
        lista_iter_destruir(it);
        return CLINICA_OK;
    }

    /* 2) insere a nova versao na posicao correta (se falhar, nada mudou) */
    lista_iter_destruir(it);
    Paciente novo = atual;
    novo.prioridade = nova;
    StatusClinica s = inserir_ordenado(c->espera, novo);
    if (s != CLINICA_OK) return s;

    /* 3) remove a versao antiga (mesmo id e prioridade antiga) */
    it = lista_iter_criar(c->espera);
    if (it == NULL) return CLINICA_ERRO_MEMORIA;
    while (!lista_iter_fim(it)) {
        const Paciente *p = lista_iter_atual(it);
        if (p->id == id && p->prioridade == atual.prioridade) {
            lista_iter_remover(it, NULL);
            break;
        }
        lista_iter_proximo(it);
    }
    lista_iter_destruir(it);
    return CLINICA_OK;
}

void clinica_imprimir_espera(Clinica *c, FILE *out) {
    if (c == NULL || out == NULL) return;
    ListaIter *it = lista_iter_criar(c->espera);
    if (it == NULL) return;
    if (lista_iter_fim(it)) fprintf(out, "  (lista de espera vazia)\n");
    for (int pos = 1; !lista_iter_fim(it); lista_iter_proximo(it), pos++) {
        const Paciente *p = lista_iter_atual(it);
        fprintf(out, "  %2d. [%-8s] #%d %s (%d anos) - %s\n", pos,
                prioridade_nome(p->prioridade), p->id, p->nome, p->idade, p->queixa);
    }
    lista_iter_destruir(it);
}

size_t clinica_tamanho_recepcao(const Clinica *c) {
    return c == NULL ? 0 : fila_tamanho(c->recepcao);
}

size_t clinica_tamanho_espera(const Clinica *c) {
    return c == NULL ? 0 : lista_tamanho(c->espera);
}

unsigned long clinica_total_atendidos(const Clinica *c) {
    return c == NULL ? 0 : c->atendidos;
}
