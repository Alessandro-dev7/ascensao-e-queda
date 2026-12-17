#ifndef EVENTOS_H
#define EVENTOS_H

#include "jogo.h"

/* Função principal que sorteia e executa um dos 8 eventos */
void eventos_sortear(Jogo *j);

/* Protótipos dos 8 eventos individuais */
void evento_fiscal(Jogo *j);
void evento_funcionario(Jogo *j);
void evento_boa_temporada(Jogo *j);
void evento_reportagem(Jogo *j);
void evento_politico(Jogo *j);
void evento_socio(Jogo *j);
void evento_auditoria(Jogo *j);
void evento_tranquilo(Jogo *j);

#endif