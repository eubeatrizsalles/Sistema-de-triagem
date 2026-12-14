#include "paciente.h"

const char *prioridade_nome(Prioridade p) {
    switch (p) {
        case PRIORIDADE_VERMELHO: return "VERMELHO";
        case PRIORIDADE_LARANJA:  return "LARANJA";
        case PRIORIDADE_AMARELO:  return "AMARELO";
        case PRIORIDADE_VERDE:    return "VERDE";
        case PRIORIDADE_AZUL:     return "AZUL";
        default:                  return "INDEFINIDA";
    }
}

int prioridade_valida(int p) {
    return p >= PRIORIDADE_VERMELHO && p <= PRIORIDADE_AZUL;
}
