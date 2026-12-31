#include <stdio.h>
#include "gestao.h"
#include "util.h"

#define FICHEIRO_DADOS "dados_ginasio.dat"

int main(void) {
    Database db;
    int opcao;

    dbInit(&db);

    if (!dbLoad(&db, FICHEIRO_DADOS)) {
        printf("Erro ao carregar os dados.\n");
        dbFree(&db);
        return 1;
    }

    logMessage("INICIO", "Sistema iniciado.");

    do {
        printf("\n========== TRABALHO - GINASIO ==========\n");
        printf("1 - Personal Trainers\n");
        printf("2 - Clientes\n");
        printf("3 - Avaliacoes fisicas\n");
        printf("4 - Exercicios\n");
        printf("5 - Planos de treino\n");
        printf("6 - Atribuicoes e comentarios\n");
        printf("7 - Pagamentos\n");
        printf("8 - Relatorios\n");
        printf("9 - Painel de prioridades\n");
        printf("0 - Sair\n");

        opcao = inputInt("Opcao: ", 0, 9);

        switch (opcao) {
            case 1: menuPT(&db); break;
            case 2: menuClientes(&db); break;
            case 3: menuAvaliacoes(&db); break;
            case 4: menuExercicios(&db); break;
            case 5: menuPlanos(&db); break;
            case 6: menuAtribuicoes(&db); break;
            case 7: menuPagamentos(&db); break;
            case 8: menuRelatorios(&db); break;
            case 9: painelPrioridades(&db); break;
            case 0: break;
        }

        if (opcao != 8 && opcao != 9) {
            if (!dbSave(&db, FICHEIRO_DADOS))
                printf("Erro ao guardar os dados.\n");
        }

    } while (opcao != 0);

    dbSave(&db, FICHEIRO_DADOS);
    logMessage("FIM", "Sistema terminado.");
    dbFree(&db);

    printf("\nDados guardados. Ate a proxima!\n");
    return 0;
}