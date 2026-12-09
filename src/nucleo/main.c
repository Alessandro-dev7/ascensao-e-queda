#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "jogo.h"
#include "fase1.h"
#include "fase2.h"
#include "finais.h"

// Semente aleatória // 
int main(void) {
    srand((unsigned int)time(NULL));

// Criação e inicialização da partida//
    Jogo partida;
    jogo_inicializar(&partida);

// Loop principal//
    while (partida.fase != FIM) {
        switch (partida.fase) {
            case FASE_1:
                fase1_turno(&partida);
                break;

            case FASE_2:
                fase2_turno(&partida);
                break;

            default:
                partida.fase = FIM;
                break;
        }
    }

    // Encerramento e resultado
    finais_decidir(&partida);
    finais_mostrar(&partida);

    return 0;
}