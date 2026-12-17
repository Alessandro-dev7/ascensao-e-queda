#ifndef JOGO_H
#define JOGO_H

typedef enum {
    FASE_1,
    FASE_2,
    FIM
} Fase;

typedef enum {
    FINAL_INDEFINIDO = 0,
    FINAL_SECRETO,
    FINAL_DELACAO,
    FINAL_ABSOLVIDO,
    FINAL_FUGA_DINHEIRO,
    FINAL_FUGA_VAZIO,
    FINAL_PRESO
} Final;

typedef struct {
    Fase fase;

    // Controle de tempo
    int dia;
    int dia_virada;

    // Recursos e atributos da Fase 1
    int dinheiro_limpo;
    int dinheiro_sujo;
    int contatos;
    int empresas;
    int suspeita;

    // Recursos e estado da Fase 2
    int cerco;
    int tem_advogado;
    int rota_fuga;
    int delatou;
    int dinheiro_escondido;
    int tentou_fugir;

    // Resultado final da partida
    Final final_escolhido;
} Jogo;

// Funções do núcleo implementadas em jogo.c
void jogo_inicializar(Jogo *j);
void jogo_iniciar_fase2(Jogo *j);

#endif