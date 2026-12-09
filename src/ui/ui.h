#ifndef UI_H
#define UI_H

#include "jogo.h"

void ui_limpar_tela(void);
void ui_pausar(void);
void ui_mostrar_mensagem(const char *titulo, const char *mensagem);
void ui_mostrar_status(const Jogo *j);
int ui_ler_inteiro(const char *prompt, int min, int max);

#endif