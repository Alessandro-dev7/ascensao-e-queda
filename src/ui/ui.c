#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void imprimir_barra(int valor, int maximo, int largura) {
    if (maximo <= 0) {
        maximo = 1;
    }
    if (valor < 0) {
        valor = 0;
    }
    if (valor > maximo) {
        valor = maximo;
    }

    int preenchidos = (valor * largura) / maximo;
    putchar('[');
    for (int i = 0; i < largura; i++) {
        putchar(i < preenchidos ? '#' : '-');
    }
    printf("] %d/%d\n", valor, maximo);
}

static const char *nome_fase(Fase fase) {
    switch (fase) {
        case FASE_1:
            return "FASE 1 - A Ascensao";
        case FASE_2:
            return "FASE 2 - A Queda e a Fuga";
        case FIM:
            return "FIM DE JOGO";
        default:
            return "DESCONHECIDA";
    }
}

void ui_limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void ui_pausar(void) {
    char buffer[16];
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    (void)fgets(buffer, sizeof(buffer), stdin);
}

void ui_mostrar_mensagem(const char *titulo, const char *mensagem) {
    printf("\n=== %s ===\n", titulo ? titulo : "AVISO");
    if (mensagem != NULL) {
        printf("%s\n", mensagem);
    }
    printf("==============================\n");
}

void ui_mostrar_status(const Jogo *j) {
    if (j == NULL) {
        return;
    }

    printf("\n--------------------------------------------------\n");
    printf(" %s | Dia: %d\n", nome_fase(j->fase), j->dia);
    printf("--------------------------------------------------\n");
    printf(" Dinheiro limpo: R$ %d | Dinheiro sujo: R$ %d\n",
           j->dinheiro_limpo, j->dinheiro_sujo);
    printf(" Empresas: %d       | Contatos: %d\n",
           j->empresas, j->contatos);
    printf(" Suspeita: ");
    imprimir_barra(j->suspeita, 100, 20);

    if (j->fase == FASE_2) {
        printf(" Cerco:    ");
        imprimir_barra(j->cerco, 100, 20);
        printf(" Advogado: %s | Rota de fuga: %s | Delatou: %s\n",
               j->tem_advogado ? "Sim" : "Nao",
               j->rota_fuga ? "Pronta" : "Nao",
               j->delatou ? "Sim" : "Nao");
    }
    printf("--------------------------------------------------\n");
}

int ui_ler_inteiro(const char *prompt, int min, int max) {
    char linha[128];
    int valor = 0;
    char resto = '\0';

    while (1) {
        if (prompt != NULL) {
            printf("%s (%d a %d): ", prompt, min, max);
        }
        fflush(stdout);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return min;
        }

        if (sscanf(linha, " %d %c", &valor, &resto) == 1 &&
            valor >= min && valor <= max) {
            return valor;
        }

        printf("Entrada invalida. Digite um numero inteiro entre %d e %d.\n",
               min, max);
    }
}