#include <stdio.h>
#include <stdlib.h>
#include "eventos.h"    

/* Função auxiliar privada para ler opções numéricas com segurança */
static int ler_opcao(void) {
    int opcao = 0;
    if (scanf("%d", &opcao) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        return -1;
    }
    return opcao;
}

/* 1. Fiscal faz visita surpresa */
void evento_fiscal(Jogo *j) {
    printf("\n[EVENTO] Um fiscal fez uma visita surpresa!\n");

    if (j->contatos >= 2 && j->dinheiro_limpo >= 3000) {
        printf("Voce possui %d contatos. Deseja pagar 3.000 limpos para reduzir a suspeita de +15 para +5?\n", j->contatos);
        printf("1 - Pagar 3.000 limpos\n");
        printf("2 - Nao pagar\n");
        printf("Escolha: ");

        if (ler_opcao() == 1) {
            j->dinheiro_limpo -= 3000;
            j->suspeita += 5;
            printf("Acordo fechado! -3.000 limpos e +5 de suspeita.\n");
            return;
        }
    }

    j->suspeita += 15;
    printf("A fiscalizacao encontrou irregularidades! +15 de suspeita.\n");
}

/* 2. Funcionário desconfiado */
void evento_funcionario(Jogo *j) {
    printf("\n[EVENTO] Um funcionario esta desconfiado das movimentacoes!\n");
    printf("1 - Demitir (+5 suspeita)\n");
    printf("2 - Subornar (-2.000 limpos, -3 suspeita)\n");
    printf("Escolha: ");

    int escolha = ler_opcao();

    if (escolha == 2) {
        if (j->dinheiro_limpo >= 2000) {
            j->dinheiro_limpo -= 2000;
            j->suspeita -= 3;
            if (j->suspeita < 0) {
                j->suspeita = 0;
            }
            printf("Funcionario subornado! -2.000 limpos e -3 de suspeita.\n");
            return;
        }
        printf("Dinheiro limpo insuficiente para subornar! Voce foi forcado a demiti-lo.\n");
    }

    j->suspeita += 5;
    printf("Funcionario demitido. Ele saiu falando demais: +5 de suspeita.\n");
}

/* 3. Boa temporada */
void evento_boa_temporada(Jogo *j) {
    printf("\n[EVENTO] Boa temporada! Os negocios legitimos renderam acima do esperado.\n");
    j->dinheiro_limpo += 5000;
    printf("+5.000 de dinheiro limpo!\n");
}

/* 4. Reportagem local */
void evento_reportagem(Jogo *j) {
    printf("\n[EVENTO] Uma reportagem local levantou duvidas sobre a origem do seu patrimonio!\n");
    j->suspeita += 10;
    printf("+10 de suspeita.\n");
}

/* 5. Político oferece parceria */
void evento_politico(Jogo *j) {
    printf("\n[EVENTO] Um politico local oferece uma parceria estrategica.\n");

    if (j->dinheiro_limpo >= 4000) {
        printf("Deseja pagar 4.000 limpos para ganhar +1 contato?\n");
        printf("1 - Aceitar parceria\n");
        printf("2 - Recusar\n");
        printf("Escolha: ");

        if (ler_opcao() == 1) {
            j->dinheiro_limpo -= 4000;
            j->contatos += 1;
            printf("Parceria fechada! -4.000 limpos e +1 contato.\n");
            return;
        }
    } else {
        printf("Voce nao tem 4.000 limpos disponiveis para bancar a parceria.\n");
    }

    printf("Nenhuma alteracao foi feita.\n");
}

/* 6. Sócio quer sair */
void evento_socio(Jogo *j) {
    printf("\n[EVENTO] Seu socio quer sair do esquema e exige sua parte!\n");
    printf("1 - Pagar 3.000 limpos\n");
    printf("2 - Recusar pagamento (+8 suspeita)\n");
    printf("Escolha: ");

    int escolha = ler_opcao();

    if (escolha == 1) {
        if (j->dinheiro_limpo >= 3000) {
            j->dinheiro_limpo -= 3000;
            printf("Voce pagou 3.000 limpos e encerrou a sociedade sem chamar atencao.\n");
            return;
        }
        printf("Saldo insuficiente para pagar o socio!\n");
    }

    j->suspeita += 8;
    printf("O socio saiu irritado e deixou rastros: +8 de suspeita.\n");
}

/* 7. Auditoria interna */
void evento_auditoria(Jogo *j) {
    int aumento = j->dinheiro_sujo / 10000;
    printf("\n[EVENTO] Auditoria interna em andamento!\n");

    if (aumento > 0) {
        j->suspeita += aumento;
        printf("Seu dinheiro sujo (%d) chamou atencao: +%d de suspeita.\n", j->dinheiro_sujo, aumento);
    } else {
        printf("Seu volume de dinheiro sujo (%d) passou despercebido. +0 de suspeita.\n", j->dinheiro_sujo);
    }
}

/* 8. Dia tranquilo */
void evento_tranquilo(Jogo *j) {
    (void)j;
    printf("\n[EVENTO] Dia tranquilo. A cidade segue seu ritmo normal e nada fora do comum aconteceu.\n");
}

/* Sorteia e executa 1 dos 8 eventos acima */
void eventos_sortear(Jogo *j) {
    /* 40% de chance de ocorrer evento no dia */
    if ((rand() % 100) >= 40) {
        return;
    }

    void (*lista_eventos[8])(Jogo *) = {
        evento_fiscal,
        evento_funcionario,
        evento_boa_temporada,
        evento_reportagem,
        evento_politico,
        evento_socio,
        evento_auditoria,
        evento_tranquilo
    };

    int indice = rand() % 8;
    lista_eventos[indice](j);
}