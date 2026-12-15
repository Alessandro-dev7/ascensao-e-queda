#include <stdio.h>
#include <stddef.h>
#include "fase2.h"

int fase2_terminou(const Jogo *j) {
    if (j == NULL) {
        return 1;
    }

    return j->cerco >= FASE2_CERCO_MAXIMO ||
           j->dia > FASE2_MAXIMO_DIAS ||
           j->delatou != 0 ||
           j->rota_fuga != 0;
}

void fase2_turno(Jogo *j) {
    (void)j;
    // TODO: implementar o fluxo do turno da Fase 2.
}

void fase2_subornar(Jogo *j) {
    if (j->contatos >= FASE2_CONTATOS_MINIMOS){
        if (j->dinheiro_limpo >= FASE2_CUSTO_SUBORNO){
            j->cerco -= 15;
            j->contatos--;
            j->dinheiro_limpo -= FASE2_CUSTO_SUBORNO;
            printf("Voce subornou um agente. Cerco: %d, Contatos: %d, Dinheiro Limpo: %d\n", j->cerco, j->contatos, j->dinheiro_limpo);
        } else {
            printf("Voce precisa de pelo menos %d para subornar autoridade\n", FASE2_CUSTO_SUBORNO);
        }
    } else {
        if (j->dinheiro_limpo >= FASE2_CUSTO_SUBORNO){
            printf("Voce precisa de pelo menos %d contato para subornar autoridade\n", FASE2_CONTATOS_MINIMOS);
        } else {
            printf("Voce precisa de pelo menos %d contato e %d para subornar autoridade\n", FASE2_CONTATOS_MINIMOS, FASE2_CUSTO_SUBORNO);
        }
    }
}

void fase2_contratar_advogado(Jogo *j) {
    (void)j;
    // TODO: implementar a contratação de advogado.
}

void fase2_preparar_fuga(Jogo *j) {
    (void)j;
    // TODO: implementar a preparação da rota de fuga.
}

void fase2_delatar(Jogo *j) {
    (void)j;
    // TODO: implementar a ação de delatar.
}
