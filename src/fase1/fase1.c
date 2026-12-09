#include "fase1.h"
#include "ui.h"

#include <stdio.h>

void fase1_turno(Jogo *j) {
    if (j == NULL) {
        return;
    }

    ui_mostrar_status(j);
    // Aqui entram o menu, ui_ler_inteiro(...) e as alteracoes em j
}