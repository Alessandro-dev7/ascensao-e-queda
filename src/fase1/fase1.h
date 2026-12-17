#ifndef FASE1_H
#define FASE1_H
#include "jogo.h"

#define GANHO_MIN 8000
#define GANHO_MAX 15000
#define AUMENTO_MIN_SUSPEITO 5
#define AUMENTO_MAX_SUSPEITO 10
#define PERCENTUAL_LAVAGEM 70

// o limite mínimo de lavagem por empresa não existe(vou convencionar como 0)
#define MIN_LAVAGEM_EMPRESA 0

#define LIMITE_LAVAGEM_EMPRESA 5000
#define DIA_MAX_FASE1 15

// o quanto é preciso lavar para aumentar 1 ponto na suspeita
#define LAVAGEM_AUMENTO_SUSPEITA 1000 

#define CUSTO_EMPRESA 8000
#define MAX_EMPRESA 3
#define CUSTO_CONTATO 5000
#define MAX_CONTATO 5

// aumento de suspeita em cada ação da empresa
#define EMPRESA_AUMENTO_SUSPEITA 3

// aumento de suspeita em cada ação do contato
#define CONTATO_AUMENTO_SUSPEITA 2

// o quanto reduz na suspeita sem fazer nada de errado
#define REDUCAO_SUSPEITA_QUIETO 8

#define MIN_SUSPEITA 0
#define MAX_SUSPEITA 100
#define ACAO_REALIZADA 1
#define ACAO_BARRADA 0

int limitar_valor(int valor_min, int valor,int valor_max);
int sortear_valor(int valor_min, int valor_max);
int fica_quieto(Jogo *j);
int operar_negocio(Jogo *j);
int cultivar_contato(Jogo *j);
int abrir_empresa(Jogo *j);
int lavar_dinheiro(Jogo *j);
int fase1_terminou(const Jogo *j);

void fase1_turno(Jogo *j);

#endif