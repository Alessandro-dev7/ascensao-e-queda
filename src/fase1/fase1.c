#include "fase1.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
// debugar e testar o código(está feito a estrutura)
#define GANHO_MIN 5000
#define GANHO_MAX 30000
#define AUMENTO_MIN_SUSPEITO 5
#define AUMENTO_MAX_SUSPEITO 30
#define PERCENTUAL_LAVAGEM 70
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

/* observações sobre as funções: 
Quando a função retorna 1 signfica que a operação foi
realizada, quando retorna 0 significa que a operação foi barrada
por uma validação dentro da função
*/

// evita valores fora da margem para a variável
static int limitar_valor(int valor_min, int valor,int valor_max){
    if(valor < valor_min)
        return valor_min;
    else if(valor > valor_max)
        return valor_max;
    return valor;
}

static int sortear_valor(int valor_min, int valor_max){
    return valor_min + rand() % (valor_max - valor_min + 1);
}

// mexe diretamente na pontuação da variável suspeita
static int fica_quieto(Jogo *j){
    j->suspeita -= 8;
    printf("Sua suspeita caiu 8 pontos\n");
    return 1; 
}

static int operar_negocio(Jogo *j){
    int ganho = GANHO_MIN + rand() % (GANHO_MAX - GANHO_MIN + 1);
    int suspeita = AUMENTO_MIN_SUSPEITO + rand() % (AUMENTO_MAX_SUSPEITO - AUMENTO_MIN_SUSPEITO + 1);
    j->dinheiro_sujo += ganho;
    j->suspeita += suspeita;
    return 1; 
}

static int cultivar_contato(Jogo *j){
    if(j->contatos >= MAX_CONTATO){
         printf("A quantidade de contatos chegou ao limite\n");
         return 0;
    }
    else{
         if(j->dinheiro_limpo < CUSTO_CONTATO){
             printf("Dinheiro limpo insuficiente para cultivar contato\n");
             return 0;
         }
        else{
             j->contatos += 1;
             j->dinheiro_limpo -= CUSTO_CONTATO;
             j->suspeita += CONTATO_AUMENTO_SUSPEITA;
             return 1; 
         }
    }
}

static int abrir_empresa(Jogo *j){
    if(j->empresas >= MAX_EMPRESA){
        printf("A quantidade de empresas chegou ao limite\n");
        return 0;
    }
    else{
        if(j->dinheiro_limpo < CUSTO_EMPRESA){
            printf("Dinheiro limpo insuficiente para criar empresa\n");
            return 0;
        }
        else{
            j->empresas += 1;
            j->dinheiro_limpo -= CUSTO_EMPRESA;
            j->suspeita += EMPRESA_AUMENTO_SUSPEITA;
            return 1; 
        }
    }
}

static lavar_dinheiro(Jogo *j){
     int lim_dia = LIMITE_LAVAGEM_EMPRESA * j->empresas;
     int lavagem;
     printf("O quanto você deseja lavar? ");
     ui_ler_inteiro(lavagem, GANHO_MIN, GANHO_MAX);
     
     if(lavagem < 0){
         printf("Valor inválido para a lavagem de dinheiro\n");
         return 0;
    }
     else{
         if(lavagem > j->dinheiro_sujo){
            printf("O valor que deseja lavar é superior a quantidade existente\n");
            return 0;       
        }
         else{
            if(lavagem > lim_dia){
                printf("O valor que deseja lavar é superior ao limite\n");
                return 0;
            }
            else{
                j->dinheiro_sujo -= lavagem;
                int dinheiro_lavado = (lavagem * PERCENTUAL_LAVAGEM) / 100;
                j->dinheiro_limpo += dinheiro_lavado;
                j->suspeita += (dinheiro_lavado / LAVAGEM_AUMENTO_SUSPEITA);
                return 1;
            }
        }
    }

}

// controlar o tempo de duração da fase 1
int fase1_terminou(const Jogo *j){
    if(j == NULL)
        return 0;
    else{
        if(j->dia >= DIA_MAX_FASE1 || j->suspeita >= MAX_SUSPEITA)
             return 1;
        else{return 0;}
    }
}

/* 
   quando a função retornar 0 eu vou colocar pro jogador escolher outra opção,
   até alguma função retornar 1 e passar o dia
*/
void fase1_turno(Jogo *j) {
    if (j == NULL) {
        return 0;
    }

    ui_mostrar_status(j);
    // Aqui entram o menu, ui_ler_inteiro(...) e as alteracoes em j
    
    int realizou = 0; // variável de controle(saber se retornou 1 ou 0)
    Jogo partida;
    while(realizou == 0){
        printf("O que você deseja fazer ?\n");
        printf("1 - Ficar quieto\n");
        printf("2 - Operar o negócio\n ");
        printf("3 - Cultivar contato\n");
        printf("4 - Abrir empresa\n");
        printf("5 - Lavar dinheiro\n");
    
        int escolha;
        // processo de validação da escolha
        int escolha_valida = ui_ler_inteiro(escolha, 1, 5); // min = 1 e max = 5
     
        // execução da escolha do jogador
        switch(escolha_valida){
             case 1:
                if(fica_quieto(&partida) == 1)
                    realizou = 1;
                break;
            case 2:
                if(operar_negocio(&partida) == 1)
                    realizou = 1;
                break;
            case 3:
                if(cultivar_contato(&partida) == 1)
                    realizou = 1;
                break;
            case 4:
                if(abrir_empresa(&partida) == 1)
                    realizou = 1;
                break;
            case 5:
                if(lavar_dinheiro(&partida) == 1)
                    realizou = 1;
                break;
            default:
                printf("Opção inválida\n");
    }
} 
    if(j->suspeita < 100){
        eventos_sortear(&partida);  // sorteio do evento
        j->dia += 1; // conferir se exite essa operação em outro arquivo
    }

}