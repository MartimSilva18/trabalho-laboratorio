#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gestao.h"
#include "util.h"

int atribuirPTEquilibrado(const Database *db) {
    int i, escolhido = -1, menor = 1000000, total;

    for (i = 0; i < db->nPTs; i++) {
        if (db->pts[i].estado != ATIVO) continue;

        total = dbClientesAtivosPT(db, db->pts[i].id);

        if (total < menor) {
            menor = total;
            escolhido = db->pts[i].id;
        }
    }

    return escolhido;
}

static void inserirPT(Database *db) {
    PersonalTrainer pt;
    int i;

    pt.id = db->nextPT;
    inputStringObrigatoria("Nome: ", pt.nome, sizeof(pt.nome));
    pt.dataAdmissao = inputDate("Data de admissao");

    pt.numeroEspecialidades = inputInt("Numero de especialidades (1-5): ", 1, 5);

    for (i = 0; i < pt.numeroEspecialidades; i++) {
        printf("1-Musculacao 2-Funcional 3-Cardio 4-Reabilitacao 5-Crossfit\n");
        pt.especialidades[i] = (Especialidade)inputInt("Especialidade: ", 1, 5);
    }

    pt.estado = ATIVO;

    if (dbAddPT(db, &pt)) {
        db->nextPT++;
        printf("PT registado com ID %d.\n", pt.id);
        logMessage("CRIAR_PT", pt.nome);
    } else {
        printf("Erro de memoria.\n");
    }
}

static void listarPT(const Database *db) {
    int i;

    printf("\n===== PERSONAL TRAINERS =====\n");

    for (i = 0; i < db->nPTs; i++) {
        printf("ID: %d | %s | %s | Clientes: %d\n",
               db->pts[i].id, db->pts[i].nome,
               nomeEstado(db->pts[i].estado),
               dbClientesAtivosPT(db, db->pts[i].id));
    }
}

static void alterarPT(Database *db) {
    int id, indice;

    id = inputInt("ID do PT: ", 1, 1000000000);
    indice = dbFindPT(db, id);

    if (indice < 0) {
        printf("PT nao encontrado.\n");
        return;
    }

    inputStringObrigatoria("Novo nome: ", db->pts[indice].nome,
                           sizeof(db->pts[indice].nome));

    db->pts[indice].dataAdmissao = inputDate("Data de admissao");

    printf("PT atualizado.\n");
    logMessage("EDITAR_PT", db->pts[indice].nome);
}

static void alterarEstadoPT(Database *db) {
    int id, indice;

    id = inputInt("ID do PT: ", 1, 1000000000);
    indice = dbFindPT(db, id);

    if (indice < 0) {
        printf("PT nao encontrado.\n");
        return;
    }

    db->pts[indice].estado =
        db->pts[indice].estado == ATIVO ? INATIVO : ATIVO;

    printf("Novo estado: %s\n", nomeEstado(db->pts[indice].estado));
    logMessage("ALTERAR_ESTADO_PT", db->pts[indice].nome);
}

void menuPT(Database *db) {
    int opcao;

    do {
        printf("\n========== PERSONAL TRAINERS ==========\n");
        printf("1 - Registar PT\n2 - Listar PTs\n3 - Editar PT\n");
        printf("4 - Ativar / Inativar PT\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 4);

        switch (opcao) {
            case 1: inserirPT(db); break;
            case 2: listarPT(db); break;
            case 3: alterarPT(db); break;
            case 4: alterarEstadoPT(db); break;
        }
    } while (opcao != 0);
}

static void inserirCliente(Database *db) {
    Cliente c;
    int pt;

    pt = atribuirPTEquilibrado(db);

    if (pt == -1) {
        printf("Nao existem PTs ativos.\n");
        return;
    }

    c.id = db->nextCliente;
    inputStringObrigatoria("Nome: ", c.nome, sizeof(c.nome));
    c.dataNascimento = inputDate("Nascimento");
    inputStringObrigatoria("Email: ", c.email, sizeof(c.email));
    inputStringObrigatoria("Telefone: ", c.telefone, sizeof(c.telefone));

    c.dataInscricao = dataAtual();
    c.estado = ATIVO;
    c.idPT = pt;

    if (dbAddCliente(db, &c)) {
        db->nextCliente++;
        printf("Cliente registado. PT atribuido: %s\n", dbNomePT(db, pt));
        logMessage("CRIAR_CLIENTE", c.nome);
    }
}

static void listarClientes(const Database *db) {
    int i;

    printf("\n===== CLIENTES =====\n");

    for (i = 0; i < db->nClientes; i++) {
        if (db->clientes[i].estado == ATIVO) {
            printf("%d | %s | PT: %s\n",
                   db->clientes[i].id,
                   db->clientes[i].nome,
                   dbNomePT(db, db->clientes[i].idPT));
        }
    }
}

static void alterarCliente(Database *db) {
    int id, indice;

    id = inputInt("ID do cliente: ", 1, 1000000000);
    indice = dbFindCliente(db, id);

    if (indice < 0) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    inputStringObrigatoria("Nome: ", db->clientes[indice].nome,
                           sizeof(db->clientes[indice].nome));
    inputStringObrigatoria("Email: ", db->clientes[indice].email,
                           sizeof(db->clientes[indice].email));
    inputStringObrigatoria("Telefone: ", db->clientes[indice].telefone,
                           sizeof(db->clientes[indice].telefone));

    printf("Cliente atualizado.\n");
    logMessage("EDITAR_CLIENTE", db->clientes[indice].nome);
}

static void estadoCliente(Database *db) {
    int id, indice;

    id = inputInt("ID do cliente: ", 1, 1000000000);
    indice = dbFindCliente(db, id);

    if (indice < 0) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    db->clientes[indice].estado =
        db->clientes[indice].estado == ATIVO ? INATIVO : ATIVO;

    printf("Estado: %s\n", nomeEstado(db->clientes[indice].estado));
}

void menuClientes(Database *db) {
    int opcao;

    do {
        printf("\n========== CLIENTES ==========\n");
        printf("1 - Registar cliente\n2 - Listar clientes\n");
        printf("3 - Editar cliente\n4 - Ativar / Inativar\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 4);

        switch (opcao) {
            case 1: inserirCliente(db); break;
            case 2: listarClientes(db); break;
            case 3: alterarCliente(db); break;
            case 4: estadoCliente(db); break;
        }
    } while (opcao != 0);
}

static void criarAvaliacao(Database *db) {
    Avaliacao a;
    int id, indice;

    id = inputInt("ID do cliente: ", 1, 1000000000);
    indice = dbFindCliente(db, id);

    if (indice < 0 || db->clientes[indice].estado != ATIVO) {
        printf("Cliente inexistente ou inativo.\n");
        return;
    }

    a.id = db->nextAvaliacao;
    a.idCliente = id;
    a.dataAvaliacao = dataAtual();

    a.peso = inputDouble("Peso: ", 1, 500);
    a.altura = inputDouble("Altura: ", 0.5, 2.5);
    a.percentagemAgua = inputDouble("Agua (%): ", 0, 100);
    a.massaGorda = inputDouble("Massa gorda (%): ", 0, 100);
    a.massaMagra = inputDouble("Massa magra (%): ", 0, 100);

    inputString("Observacoes: ", a.observacoes, sizeof(a.observacoes));

    a.imc = a.peso / (a.altura * a.altura);

    if (dbAddAvaliacao(db, &a)) {
        db->nextAvaliacao++;
        printf("Avaliacao registada. IMC: %.2f\n", a.imc);
    }
}

int obterPrimeiraUltimaAvaliacao(const Database *db, int idCliente,
                                 Avaliacao *primeira, Avaliacao *ultima) {
    int i, encontrou = 0;

    for (i = 0; i < db->nAvaliacoes; i++) {
        if (db->avaliacoes[i].idCliente == idCliente) {
            if (!encontrou) {
                *primeira = db->avaliacoes[i];
                *ultima = db->avaliacoes[i];
                encontrou = 1;
            } else {
                if (compararDatas(db->avaliacoes[i].dataAvaliacao,
                                  primeira->dataAvaliacao) < 0)
                    *primeira = db->avaliacoes[i];

                if (compararDatas(db->avaliacoes[i].dataAvaliacao,
                                  ultima->dataAvaliacao) > 0)
                    *ultima = db->avaliacoes[i];
            }
        }
    }

    return encontrou;
}

static void historicoAvaliacoes(const Database *db) {
    int id, i;
    Avaliacao primeira, ultima;

    id = inputInt("ID do cliente: ", 1, 1000000000);

    if (!obterPrimeiraUltimaAvaliacao(db, id, &primeira, &ultima)) {
        printf("Sem avaliacoes.\n");
        return;
    }

    printf("\nPrimeira avaliacao: ");
    imprimirData(primeira.dataAvaliacao);
    printf(" | Peso %.2f | IMC %.2f\n", primeira.peso, primeira.imc);

    printf("Ultima avaliacao: ");
    imprimirData(ultima.dataAvaliacao);
    printf(" | Peso %.2f | IMC %.2f\n", ultima.peso, ultima.imc);

    printf("\nVariacao do peso: %.2f kg\n", ultima.peso - primeira.peso);
    printf("Variacao do IMC: %.2f\n", ultima.imc - primeira.imc);

    printf("\nTodas as avaliacoes:\n");
    for (i = 0; i < db->nAvaliacoes; i++) {
        if (db->avaliacoes[i].idCliente == id) {
            imprimirData(db->avaliacoes[i].dataAvaliacao);
            printf(" | Peso %.2f | IMC %.2f\n",
                   db->avaliacoes[i].peso, db->avaliacoes[i].imc);
        }
    }
}

void menuAvaliacoes(Database *db) {
    int opcao;

    do {
        printf("\n========== AVALIACOES ==========\n");
        printf("1 - Criar avaliacao\n2 - Consultar historico\n0 - Voltar\n");
        opcao = inputInt("Opcao: ", 0, 2);

        if (opcao == 1) criarAvaliacao(db);
        if (opcao == 2) historicoAvaliacoes(db);
    } while (opcao != 0);
}
