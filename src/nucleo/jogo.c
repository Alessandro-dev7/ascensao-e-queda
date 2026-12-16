#include "jogo.h"
#include <stddef.h>

void jogo_inicializar(Jogo *j) {
    if (j == NULL) {
        return;
    }

    j->fase = FASE_1;

    // Controle de tempo
    j->dia = 1;
    j->dia_virada = 0;

    // Recursos iniciais da Fase 1
    j->dinheiro_limpo = 10000;
    j->dinheiro_sujo = 0;
    j->contatos = 0;
    j->empresas = 1;
    j->suspeita = 5;

    // Estado inicial da Fase 2
    j->cerco = 0;
    j->tem_advogado = 0;
    j->rota_fuga = 0;
    j->delatou = 0;
    j->dinheiro_escondido = 0;
    j->tentou_fugir = 0;

    // Nenhum final definido no início da partida
    j->final_escolhido = FINAL_INDEFINIDO;
}

void jogo_iniciar_fase2(Jogo *j) {
    if (j == NULL) {
        return;
    }

    j->fase = FASE_2;
    j->dia_virada = j->dia;

    // Cerco inicial proporcional à suspeita acumulada na Fase 1
    j->cerco = j->suspeita / 2;
    if (j->cerco < 10) {
        j->cerco = 10;
    }
}