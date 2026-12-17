/**
 * @file main.c
 * @brief Interface de texto (menu) da clinica. Usa somente a API de clinica.h.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "clinica.h"

/* Le uma linha (sem o '\n'). Retorna 0 em EOF. */
static int ler_linha(const char *prompt, char *buf, size_t tam) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)tam, stdin) == NULL) return 0;
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';
    } else {
        int ch; /* linha maior que o buffer: descarta o resto */
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

/* Le um inteiro; retorna 1 se leu e converteu com sucesso. */
static int ler_int(const char *prompt, int *valor) {
    char buf[32], *fim;
    if (!ler_linha(prompt, buf, sizeof buf)) exit(0);
    long v = strtol(buf, &fim, 10);
    if (fim == buf || (*fim != '\0' && !isspace((unsigned char)*fim))) return 0;
    *valor = (int)v;
    return 1;
}

static void mostrar_menu(void) {
    printf("\n===== CLINICA - TRIAGEM E ATENDIMENTO =====\n"
           "1) Registrar chegada (recepcao)\n"
           "2) Realizar triagem do proximo da recepcao\n"
           "3) Chamar proximo para consulta\n"
           "4) Registrar desistencia\n"
           "5) Reclassificar paciente em espera\n"
           "6) Listar fila de espera\n"
           "7) Status geral\n"
           "0) Sair\n");
}

static void imprimir_cores(void) {
    printf("  1=VERMELHO (emergencia)  2=LARANJA (muito urgente)  3=AMARELO (urgente)\n"
           "  4=VERDE (pouco urgente)  5=AZUL (nao urgente)\n");
}

static void op_chegada(Clinica *c) {
    char nome[PACIENTE_NOME_MAX], queixa[PACIENTE_QUEIXA_MAX];
    int idade, id;
    if (!ler_linha("Nome: ", nome, sizeof nome)) exit(0);
    if (!ler_int("Idade: ", &idade)) { printf("Idade invalida.\n"); return; }
    if (!ler_linha("Queixa: ", queixa, sizeof queixa)) exit(0);

    switch (clinica_registrar_chegada(c, nome, idade, queixa, &id)) {
        case CLINICA_OK:           printf("Paciente registrado com senha #%d.\n", id); break;
        case CLINICA_ERRO_ARG:     printf("Dados invalidos (nome vazio ou idade fora de 0..130).\n"); break;
        default:                   printf("Erro: memoria insuficiente.\n");
    }
}

static void op_triagem(Clinica *c) {
    Paciente p;
    if (clinica_proximo_da_recepcao(c, &p) != CLINICA_OK) {
        printf("Ninguem aguardando triagem.\n");
        return;
    }
    printf("Triando #%d %s (%d anos) - %s\n", p.id, p.nome, p.idade, p.queixa);
    imprimir_cores();
    int cor;
    if (!ler_int("Prioridade (1-5): ", &cor)) { printf("Entrada invalida.\n"); return; }
    if (clinica_triar_proximo(c, (Prioridade)cor, &p) == CLINICA_OK)
        printf("#%d classificado como %s e enviado para a espera.\n", p.id, prioridade_nome(p.prioridade));
    else
        printf("Nao foi possivel triar (prioridade invalida ou erro de memoria).\n");
}

static void op_chamar(Clinica *c) {
    Paciente p;
    if (clinica_chamar_proximo(c, &p) == CLINICA_OK)
        printf(">>> Chamando #%d %s [%s] para a consulta.\n", p.id, p.nome, prioridade_nome(p.prioridade));
    else
        printf("Ninguem aguardando atendimento medico.\n");
}

static void op_desistencia(Clinica *c) {
    int id;
    Paciente p;
    if (!ler_int("Senha (id) do paciente: ", &id)) { printf("Entrada invalida.\n"); return; }
    if (clinica_registrar_desistencia(c, id, &p) == CLINICA_OK)
        printf("#%d %s removido da espera (desistencia).\n", p.id, p.nome);
    else
        printf("Paciente #%d nao esta na lista de espera.\n", id);
}

static void op_reclassificar(Clinica *c) {
    int id, cor;
    if (!ler_int("Senha (id) do paciente: ", &id)) { printf("Entrada invalida.\n"); return; }
    imprimir_cores();
    if (!ler_int("Nova prioridade (1-5): ", &cor)) { printf("Entrada invalida.\n"); return; }
    switch (clinica_reclassificar(c, id, (Prioridade)cor)) {
        case CLINICA_OK:             printf("Paciente #%d reclassificado.\n", id); break;
        case CLINICA_NAO_ENCONTRADO: printf("Paciente #%d nao esta na lista de espera.\n", id); break;
        case CLINICA_ERRO_ARG:       printf("Prioridade invalida.\n"); break;
        default:                     printf("Erro: memoria insuficiente.\n");
    }
}

static void op_status(const Clinica *c) {
    printf("Na recepcao (aguardando triagem): %zu\n"
           "Em espera (aguardando medico):    %zu\n"
           "Total ja atendidos:               %lu\n",
           clinica_tamanho_recepcao(c), clinica_tamanho_espera(c), clinica_total_atendidos(c));
}

int main(void) {
    Clinica *c = clinica_criar();
    if (c == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente para iniciar.\n");
        return EXIT_FAILURE;
    }

    int opcao = -1;
    do {
        mostrar_menu();
        if (!ler_int("Opcao: ", &opcao)) { printf("Opcao invalida.\n"); opcao = -1; continue; }
        switch (opcao) {
            case 1: op_chegada(c); break;
            case 2: op_triagem(c); break;
            case 3: op_chamar(c); break;
            case 4: op_desistencia(c); break;
            case 5: op_reclassificar(c); break;
            case 6: printf("Fila de espera (ordem de atendimento):\n"); clinica_imprimir_espera(c, stdout); break;
            case 7: op_status(c); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    clinica_destruir(c);
    return EXIT_SUCCESS;
}
