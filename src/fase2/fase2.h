#ifndef FASE2_H
#define FASE2_H

#include "jogo.h"

/* Limites e valores básicos da Fase 2. */
#define FASE2_INCREMENTO_DIARIO_CERCO 6
#define FASE2_CERCO_MAXIMO 100
#define FASE2_MAXIMO_DIAS 10
#define FASE2_CUSTO_SUBORNO 4000
#define FASE2_EFEITO_SUBORNO_CERCO 15
#define FASE2_CUSTO_ADVOGADO 15000
#define FASE2_EFEITO_ADVOGADO_CERCO 5
#define FASE2_CUSTO_ROTA_FUGA 6000
#define FASE2_EMPRESAS 1
#define FASE2_CONTATOS_MINIMOS_SUBORNO 1
#define FASE2_CONTATOS_MINIMOS_ESCONDER 2
#define FASE2_PERCENTUAL_ESCONDER_SUJO 50
#define FASE2_DINHEIRO_POR_APREENSAO 5000
#define FASE2_INCREMENTO_APREENSAO 1
#define FASE2_CONTATOS_MINIMOS_DELACAO 3
#define FASE2_PROVAS_MINIMAS 2
#define FASE2_MINIMO_PROVA_SUJO 20000
#define FASE2_EFEITO_ESPERAR_CERCO 2
#define FASE2_PRIMEIRA_OPCAO 1
#define FASE2_ULTIMA_OPCAO 7
#define ACAO_EXECUTADA 1
#define ACAO_BARRADA 0


/* Executa um turno da Fase 2. */
void fase2_turno(Jogo *j);
/* Informa se as condições de encerramento da Fase 2 foram atingidas. */
int fase2_terminou(const Jogo *j);
/* Ações planejadas: subornar agentes, contratar advogado e preparar fuga. */
int fase2_subornar(Jogo *j);
int fase2_contratar_advogado(Jogo *j);
int fase2_preparar_fuga(Jogo *j);
int fase2_esconder_dinheiro_sujo(Jogo *j);
int fase2_delatar(Jogo *j);
int fase2_tentar_fugir(Jogo *j);
int fase2_esperar(Jogo *j);

#endif
