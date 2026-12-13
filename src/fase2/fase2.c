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
    (void)j;
    // TODO: implementar a ação de subornar agentes.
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
