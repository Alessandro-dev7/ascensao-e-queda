#include "fase1.h"
#include "ui.h"
#include "eventos.h"
#include <stdio.h>
#include <stdlib.h>

// evita valores fora da margem para a variável
int limitar_valor(int valor_min, int valor, int valor_max){
    if(valor < valor_min)
        return valor_min;
    else if(valor > valor_max)
        return valor_max;
    return valor;
}

int sortear_valor(int valor_min, int valor_max){
    return valor_min + rand() % (valor_max - valor_min + 1);
}

// mexe diretamente na pontuação da variável suspeita
int fica_quieto(Jogo *j){
    j->suspeita = limitar_valor(MIN_SUSPEITA, j->suspeita - REDUCAO_SUSPEITA_QUIETO, MAX_SUSPEITA);
    printf("Sua suspeita caiu 8 pontos\n");
    return ACAO_REALIZADA; 
}

int operar_negocio(Jogo *j){
    int ganho = sortear_valor(GANHO_MIN, GANHO_MAX);
    int suspeita = sortear_valor(AUMENTO_MIN_SUSPEITO, AUMENTO_MAX_SUSPEITO);
    j->dinheiro_sujo += ganho;
    j->suspeita = limitar_valor(MIN_SUSPEITA, j->suspeita + suspeita, MAX_SUSPEITA);
    return ACAO_REALIZADA; 
}

int cultivar_contato(Jogo *j){
    if(j->contatos >= MAX_CONTATO){
        printf("A quantidade de contatos chegou ao limite\n");
        return ACAO_BARRADA;
    }
    if(j->dinheiro_limpo < CUSTO_CONTATO){
        printf("Dinheiro limpo insuficiente para cultivar contato\n");
        return ACAO_BARRADA;
    }

    j->contatos += 1;
    j->dinheiro_limpo -= CUSTO_CONTATO;
    j->suspeita = limitar_valor(MIN_SUSPEITA, j->suspeita + CONTATO_AUMENTO_SUSPEITA, MAX_SUSPEITA);
    return ACAO_REALIZADA; 
}

int abrir_empresa(Jogo *j){
    if(j->empresas >= MAX_EMPRESA){
        printf("A quantidade de empresas chegou ao limite\n");
        return ACAO_BARRADA;
    }
    if(j->dinheiro_limpo < CUSTO_EMPRESA){
        printf("Dinheiro limpo insuficiente para criar empresa\n");
        return ACAO_BARRADA;
    }

    j->empresas += 1;
    j->dinheiro_limpo -= CUSTO_EMPRESA;
    j->suspeita = limitar_valor(MIN_SUSPEITA, j->suspeita + EMPRESA_AUMENTO_SUSPEITA, MAX_SUSPEITA);
    return ACAO_REALIZADA; 
}

int lavar_dinheiro(Jogo *j){
<<<<<<< HEAD
    int lim_dia = LIMITE_LAVAGEM_EMPRESA * j->empresas;

    if(j->dinheiro_sujo <= 0){
        printf("Você não possui dinheiro sujo para lavar\n");
        return ACAO_BARRADA;
    }

    printf("O quanto você deseja lavar? (Limite diario: %d): ", lim_dia);
    int dinheiro;
    int lavagem = ui_ler_inteiro(dinheiro, MIN_LAVAGEM_EMPRESA, lim_dia); 
=======
     int lim_dia = LIMITE_LAVAGEM_EMPRESA * j->empresas;
     int lavagem;
     printf("O quanto você deseja lavar? ");
     ui_ler_inteiro(lavagem, GANHO_MIN, GANHO_MAX);
>>>>>>> origin
     
    if(lavagem <= MIN_LAVAGEM_EMPRESA){
        printf("Valor inválido para a lavagem de dinheiro\n");
        return ACAO_BARRADA;
    }
    if(lavagem > j->dinheiro_sujo){
        printf("O valor que deseja lavar é superior a quantidade existente\n");
        return ACAO_BARRADA;       
    }
    if(lavagem > lim_dia){
        printf("O valor que deseja lavar é superior ao limite\n");
        return ACAO_BARRADA;
    }

    j->dinheiro_sujo -= lavagem;
    int dinheiro_lavado = (lavagem * PERCENTUAL_LAVAGEM) / 100;
    j->dinheiro_limpo += dinheiro_lavado;
    // Manual: +1 de suspeita a cada 1.000 lavados
    j->suspeita = limitar_valor(0, j->suspeita + (lavagem / LAVAGEM_AUMENTO_SUSPEITA), MAX_SUSPEITA);
    return ACAO_REALIZADA;
}

// controlar o tempo de duração da fase 1 (acaba se dia > 15 ou suspeita >= 100)
int fase1_terminou(const Jogo *j){
    if(j == NULL)
<<<<<<< HEAD
        return ACAO_BARRADA;

    if(j->dia > DIA_MAX_FASE1 || j->suspeita >= MAX_SUSPEITA)
        return ACAO_REALIZADA;

    return ACAO_BARRADA;
=======
        return 0;
    else{
        if(j->dia > DIA_MAX_FASE1 || j->suspeita >= MAX_SUSPEITA)
             return 1;
        else{return 0;}
    }
>>>>>>> origin
}

/* 
   Repete o menu enquanto a ação escolhida retornar ACAO_BARRADA (0),
   até alguma função retornar ACAO_REALIZADA (1) e passar o dia.
*/
void fase1_turno(Jogo *j) {
    if (j == NULL) {
        return;
    }

    ui_mostrar_status(j);
    
    int realizou = ACAO_BARRADA;
    int escolha_valida = 0;

    while(realizou == ACAO_BARRADA){
        printf("\nO que você deseja fazer?\n");
        printf("1 - Ficar quieto\n");
        printf("2 - Operar o negócio\n");
        printf("3 - Cultivar contato\n");
        printf("4 - Abrir empresa\n");
        printf("5 - Lavar dinheiro\n");
        
        int escolha;
        escolha_valida = ui_ler_inteiro(escolha, 1, 5);
     
        switch(escolha_valida){
            case 1:
                realizou = fica_quieto(j);
                break;
            case 2:
                realizou = operar_negocio(j);
                break;
            case 3:
                realizou = cultivar_contato(j);
                break;
            case 4:
                realizou = abrir_empresa(j);
                break;
            case 5:
                realizou = lavar_dinheiro(j);
                break;
            default:
                printf("Opção inválida\n");
                break;
        }
    }

    // Se a suspeita não estourou e o jogador não ficou quieto, 40% de chance de evento
    if(j->suspeita < MAX_SUSPEITA && escolha_valida != 1){
        if(sortear_valor(1, 100) <= 40){
            eventos_sortear(j);
            j->suspeita = limitar_valor(MIN_SUSPEITA, j->suspeita, MAX_SUSPEITA);
        }
    }

    j->dia += 1;
}