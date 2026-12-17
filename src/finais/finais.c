#include <stdio.h>
#include "finais.h"

static const char *finais_nome(Final final) {
    switch (final) {
        case FINAL_SECRETO:
            return "O Intocavel";
        case FINAL_DELACAO:
            return "Acordo de delacao";
        case FINAL_ABSOLVIDO:
            return "Absolvido por brecha";
        case FINAL_FUGA_DINHEIRO:
            return "Foge do pais com dinheiro";
        case FINAL_FUGA_VAZIO:
            return "Foge sem nada";
        case FINAL_PRESO:
            return "Preso, condenacao pesada";
        default:
            return "Final indefinido";
    }
}

static void finais_mostrar_intocavel(void) {
    printf("Seu nome nao apareceu nas investigacoes.\n");
    printf("Os contatos certos fizeram a suspeita desaparecer.\n");
    printf("Voce saiu intacto de uma historia perigosa.\n");
}

static void finais_mostrar_delacao(void) {
    printf("Voce fez um acordo e contou o que sabia.\n");
    printf("A delacao encerrou o esquema antes que fosse tarde.\n");
    printf("Sua liberdade veio com um preco alto.\n");
}

static void finais_mostrar_absolvido(void) {
    printf("A defesa encontrou uma brecha nas acusacoes.\n");
    printf("As provas nao foram suficientes para condenar voce.\n");
    printf("Voce deixou o tribunal em liberdade.\n");
}

static void finais_mostrar_fuga_dinheiro(void) {
    printf("A rota estava pronta quando o cerco apertou.\n");
    printf("Voce deixou o pais levando parte do seu dinheiro.\n");
    printf("Para tras ficaram o nome e a vida que voce conhecia.\n");
}

static void finais_mostrar_fuga_vazio(void) {
    printf("Voce conseguiu fugir, mas nao levou nada.\n");
    printf("Agora esta falido e vive na sombra.\n");
    printf("Qualquer noticia pode trazer seu nome de volta.\n");
}

static void finais_mostrar_preso(void) {
    printf("O cerco terminou e a policia chegou ate voce.\n");
    printf("Sua fuga chegou ao fim.\n");
    printf("A sentenca foi uma condenacao pesada.\n");
}

static void finais_mostrar_resumo(const Jogo *j) {
    printf("\nResumo:\n");
    printf("Dias jogados: %d\n", j->dia - 1);
    printf("Dinheiro limpo: R$ %d\n", j->dinheiro_limpo);
    printf("Dinheiro sujo: R$ %d\n", j->dinheiro_sujo);
    printf("Contatos: %d\n", j->contatos);
    printf("Suspeita: %d\n", j->suspeita);
}

void finais_decidir(Jogo *j) {
    if (j == NULL) {
        return;
    }

    if (j->suspeita <= FINAIS_SUSPEITA_INTOCAVEL &&
        j->contatos >= FINAIS_CONTATOS_INTOCAVEL &&
        j->dia_virada == FINAIS_DIA_VIRADA_INTOCAVEL) {
        j->final_escolhido = FINAL_SECRETO;
    } else if (j->delatou) {
        j->final_escolhido = FINAL_DELACAO;
    } else if (j->tem_advogado &&
               j->dinheiro_limpo >= FINAIS_DINHEIRO_LIMPO_ABSOLVIDO &&
               j->cerco < FINAIS_CERCO_ABSOLVIDO) {
        j->final_escolhido = FINAL_ABSOLVIDO;
    } else if (j->tentou_fugir && j->rota_fuga &&
               j->cerco < FINAIS_CERCO_FUGA_DINHEIRO &&
               j->dinheiro_limpo >= FINAIS_DINHEIRO_LIMPO_FUGA) {
        j->final_escolhido = FINAL_FUGA_DINHEIRO;
    } else if (j->tentou_fugir && j->cerco < FINAIS_CERCO_FUGA_VAZIO) {
        j->final_escolhido = FINAL_FUGA_VAZIO;
    } else {
        j->final_escolhido = FINAL_PRESO;
    }
}

void finais_mostrar(Jogo *j) {
    if (j == NULL) {
        return;
    }

    printf("\n=== FINAL: %s ===\n", finais_nome(j->final_escolhido));
    switch (j->final_escolhido) {
        case FINAL_SECRETO:
            finais_mostrar_intocavel();
            break;
        case FINAL_DELACAO:
            finais_mostrar_delacao();
            break;
        case FINAL_ABSOLVIDO:
            finais_mostrar_absolvido();
            break;
        case FINAL_FUGA_DINHEIRO:
            finais_mostrar_fuga_dinheiro();
            break;
        case FINAL_FUGA_VAZIO:
            finais_mostrar_fuga_vazio();
            break;
        case FINAL_PRESO:
            finais_mostrar_preso();
            break;
        default:
            printf("Nenhum final foi escolhido.\n");
            break;
    }
    finais_mostrar_resumo(j);
}
