#include <stdio.h>
#include <stddef.h>
#include "fase2.h"
#include "ui.h"

int fase2_terminou(const Jogo *j) {
    if (j == NULL) {
        return 1;
    }
    if (j->cerco >= FASE2_CERCO_MAXIMO) {
        return 1;
    }
    if (j->dia - j->dia_virada >= FASE2_MAXIMO_DIAS) {
        return 1;
    }
    if (j->delatou) {
        return 1;
    }
    if (j->tentou_fugir) {
        return 1;
    }

    return 0;
}

/* So escreve as opcoes na tela. Nao le, nao testa e nao muda a ficha. */
static void fase2_mostrar_menu(void) {
    printf("O que voce vai fazer?\n");
    printf("1 - Subornar autoridade [precisa: %d contato, %d limpos]\n",
           FASE2_CONTATOS_MINIMOS_SUBORNO, FASE2_CUSTO_SUBORNO);
    printf("2 - Contratar advogado [precisa: %d limpos, uma vez]\n",
           FASE2_CUSTO_ADVOGADO);
    printf("3 - Preparar rota de fuga [precisa: %d limpos, %d empresa]\n",
           FASE2_CUSTO_ROTA_FUGA, FASE2_EMPRESAS);
    printf("4 - Esconder dinheiro sujo [precisa: %d contatos]\n",
           FASE2_CONTATOS_MINIMOS_ESCONDER);
    printf("5 - Propor delacao [precisa: %d contatos, %d provas]\n",
           FASE2_CONTATOS_MINIMOS_DELACAO, FASE2_PROVAS_MINIMAS);
    printf("6 - Tentar fugir agora\n");
    printf("7 - Esperar\n");
}

/* Liga o numero escolhido a acao e devolve a resposta dela. */
static int fase2_executar_acao(Jogo *j, int opcao) {
    switch (opcao) {
        case 1:
            return fase2_subornar(j);
        case 2:
            return fase2_contratar_advogado(j);
        case 3:
            return fase2_preparar_fuga(j);
        case 4:
            return fase2_esconder_dinheiro_sujo(j);
        case 5:
            return fase2_delatar(j);
        case 6:
            return fase2_tentar_fugir(j);
        case 7:
            return fase2_esperar(j);
        default:
            return ACAO_BARRADA;
    }
}

/* Aplica a apreensao e encerra a fase uma vez. */
static void fase2_encerrar(Jogo *j) {
    int aumento;

    if (j == NULL || j->fase == FIM) {
        return;
    }

    aumento = (j->dinheiro_sujo / FASE2_DINHEIRO_POR_APREENSAO) *
              FASE2_INCREMENTO_APREENSAO;
    j->cerco += aumento;
    if (j->cerco > FASE2_CERCO_MAXIMO) {
        j->cerco = FASE2_CERCO_MAXIMO;
    }

    printf("Apreensao: +%d de cerco pelo dinheiro sujo. Cerco final: %d/%d\n",
           aumento, j->cerco, FASE2_CERCO_MAXIMO);
    j->fase = FIM;
}

/* Uma chamada desta funcao = um dia de fuga. */
void fase2_turno(Jogo *j) {
    int resultado;

    if (j == NULL) {
        return;
    }

    j->cerco += FASE2_INCREMENTO_DIARIO_CERCO;
    if (j->cerco > FASE2_CERCO_MAXIMO) {
        j->cerco = FASE2_CERCO_MAXIMO;
    }
    printf("\nO cerco apertou: +%d (agora %d/%d)\n",
           FASE2_INCREMENTO_DIARIO_CERCO, j->cerco, FASE2_CERCO_MAXIMO);

    if (fase2_terminou(j)) {
        printf("A policia chegou ate voce.\n");
        fase2_encerrar(j);
        return;
    }

    do {
        ui_mostrar_status(j);
        fase2_mostrar_menu();
        int opcao = ui_ler_inteiro("Escolha", FASE2_PRIMEIRA_OPCAO,
                                   FASE2_ULTIMA_OPCAO);
        resultado = fase2_executar_acao(j, opcao);
    } while (resultado == ACAO_BARRADA);

    if (j->cerco < 0) {
        j->cerco = 0;
    }

    j->dia++;
    if (fase2_terminou(j)) {
        fase2_encerrar(j);
    }
}

int fase2_subornar(Jogo *j) {
    if (j->contatos < FASE2_CONTATOS_MINIMOS_SUBORNO && j->dinheiro_limpo < FASE2_CUSTO_SUBORNO) {
        printf("Voce precisa de %d contato e %d limpos para subornar autoridade\n", FASE2_CONTATOS_MINIMOS_SUBORNO, FASE2_CUSTO_SUBORNO);
        return ACAO_BARRADA;
    }
    if (j->contatos < FASE2_CONTATOS_MINIMOS_SUBORNO) {
        printf("Voce precisa de pelo menos %d contato para subornar autoridade\n", FASE2_CONTATOS_MINIMOS_SUBORNO);
        return ACAO_BARRADA;
    }
    if (j->dinheiro_limpo < FASE2_CUSTO_SUBORNO) {
        printf("Voce precisa de pelo menos %d limpos para subornar autoridade\n", FASE2_CUSTO_SUBORNO);
        return ACAO_BARRADA;
    }

    j->cerco -= FASE2_EFEITO_SUBORNO_CERCO;
    j->contatos--;
    j->dinheiro_limpo -= FASE2_CUSTO_SUBORNO;
    printf("Voce subornou um agente. Cerco: %d, Contatos: %d, Dinheiro Limpo: %d\n", j->cerco, j->contatos, j->dinheiro_limpo);
    return ACAO_EXECUTADA;
}

int fase2_contratar_advogado(Jogo *j) {
    if (j->tem_advogado){
        printf("Voce ja tem advogado.\n");
        return ACAO_BARRADA;
    }
    if (j->dinheiro_limpo < FASE2_CUSTO_ADVOGADO) {
        printf("Voce precisa de %d limpos para contratar advogado.\n", FASE2_CUSTO_ADVOGADO);
        return ACAO_BARRADA;
    }

    j->dinheiro_limpo -= FASE2_CUSTO_ADVOGADO;
    j->tem_advogado = 1;
    j->cerco -= FASE2_EFEITO_ADVOGADO_CERCO;

    printf("Voce contratou um advogado. Cerco: %d, Dinheiro Limpo: %d\n", j->cerco, j->dinheiro_limpo);
    return ACAO_EXECUTADA;
}

int fase2_preparar_fuga(Jogo *j) {
    if (j->rota_fuga) {
        printf("Voce ja tem uma rota de fuga pronta.\n");
        return ACAO_BARRADA;
    }
    if (j->dinheiro_limpo < FASE2_CUSTO_ROTA_FUGA && j->empresas < FASE2_EMPRESAS) {
        printf("Voce precisa de %d limpos e %d empresa para preparar rota de fuga\n", FASE2_CUSTO_ROTA_FUGA, FASE2_EMPRESAS);
        return ACAO_BARRADA;
    }
    if (j->dinheiro_limpo < FASE2_CUSTO_ROTA_FUGA) {
        printf("Voce precisa de %d limpos para preparar rota de fuga.\n", FASE2_CUSTO_ROTA_FUGA);
        return ACAO_BARRADA;
    }
    if (j->empresas < FASE2_EMPRESAS) {
        printf("Voce precisa de %d empresa para preparar rota de fuga.\n", FASE2_EMPRESAS);
        return ACAO_BARRADA;
    }

    j->dinheiro_limpo -= FASE2_CUSTO_ROTA_FUGA;
    j->rota_fuga = 1;

    printf("Voce preparou uma rota de fuga.\n");
    return ACAO_EXECUTADA;
}

int fase2_esconder_dinheiro_sujo(Jogo *j) {
    if (j->dinheiro_sujo <= 0) {
        printf("Voce nao tem dinheiro sujo para esconder.\n");
        return ACAO_BARRADA;
    }
    if (j->contatos < FASE2_CONTATOS_MINIMOS_ESCONDER) {
        printf("Voce precisa de pelo menos %d contatos para esconder dinheiro\n", FASE2_CONTATOS_MINIMOS_ESCONDER);
        return ACAO_BARRADA;
    }
    if (j->dinheiro_escondido > 0) {
        printf("Voce ja escondeu dinheiro uma vez.\n");
        return ACAO_BARRADA;
    }

    if (j->dinheiro_sujo * FASE2_PERCENTUAL_ESCONDER_SUJO / 100 <= 0) {
        printf("O valor escondido seria zero; acao barrada.\n");
        return ACAO_BARRADA;
    }

    j->dinheiro_escondido = j->dinheiro_sujo * FASE2_PERCENTUAL_ESCONDER_SUJO / 100;
    j->dinheiro_sujo -= j->dinheiro_escondido;

    printf("Voce escondeu %d de dinheiro sujo. Sujo restante: %d\n", j->dinheiro_escondido, j->dinheiro_sujo);
    return ACAO_EXECUTADA;
}

int fase2_delatar(Jogo *j) {
    int provas = j->empresas;
    if (j->dinheiro_sujo > FASE2_MINIMO_PROVA_SUJO) {
        provas++;
    }

    if (j->contatos < FASE2_CONTATOS_MINIMOS_DELACAO) {
        printf("Voce precisa de pelo menos %d contatos para propor delacao.\n", FASE2_CONTATOS_MINIMOS_DELACAO);
        return ACAO_BARRADA;
    }
    if (provas < FASE2_PROVAS_MINIMAS) {
        printf("Voce precisa de pelo menos %d provas para propor delacao.\n", FASE2_PROVAS_MINIMAS);
        return ACAO_BARRADA;
    }

    j->delatou = 1;
    printf("Voce propos delacao a justica. O esquema vai ser entregue.\n");
    return ACAO_EXECUTADA;
}

int fase2_tentar_fugir(Jogo *j) {
    j->tentou_fugir = 1;

    printf("Voce tentou fugir do pais. Agora so resta esperar o resultado.\n");
    return ACAO_EXECUTADA;
}

int fase2_esperar(Jogo *j) {
    j->cerco -= FASE2_EFEITO_ESPERAR_CERCO;

    printf("Voce ficou na moita e esperou. Cerco: %d\n", j->cerco);
    return ACAO_EXECUTADA;
}
