#ifndef FASE2_H
#define FASE2_H

#include "jogo.h"

/* Limites e valores básicos da Fase 2. */
#define FASE2_INCREMENTO_DIARIO_CERCO 6
#define FASE2_CERCO_MAXIMO 100
#define FASE2_MAXIMO_DIAS 10
#define FASE2_CUSTO_SUBORNO 4000
#define FASE2_CUSTO_ADVOGADO 8000
#define FASE2_CUSTO_ROTA_FUGA 10000
#define FASE2_CONTATOS_MINIMOS 1

/* Executa um turno da Fase 2. */
void fase2_turno(Jogo *j);
/* Informa se as condições de encerramento da Fase 2 foram atingidas. */
int fase2_terminou(const Jogo *j);
/* Ações planejadas: subornar agentes, contratar advogado e preparar fuga. */
void fase2_subornar(Jogo *j);
void fase2_contratar_advogado(Jogo *j);
void fase2_preparar_fuga(Jogo *j);
/* Registra a decisão de delatar o esquema. */
void fase2_delatar(Jogo *j);

#endif
