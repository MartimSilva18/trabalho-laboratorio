#include <stdio.h>
#include "gestao.h"
#include "util.h"

static GrupoMuscular lerGrupo(void) {
    printf("1-Peito 2-Costas 3-Pernas 4-Ombros 5-Bracos 6-Core 7-Cardio\n");
    return (GrupoMuscular)inputInt("Grupo: ", 1, 7);
}

static FocoTreino lerFoco(void) {
    printf("1-Peito 2-Costas 3-Pernas 4-Ombros 5-Bracos\n");
    printf("6-Full Body 7-Push 8-Pull 9-Cardio 10-Core\n");
    return (FocoTreino)inputInt("Foco: ", 1, 10);
}

static void criarExercicio(Database *db) {
    Exercicio e;

    e.id = db->nextExercicio;
    inputStringObrigatoria("Nome: ", e.nome, sizeof(e.nome));
    e.grupo = lerGrupo();
    inputString("Equipamento: ", e.equipamento, sizeof(e.equipamento));
    e.estado = ATIVO;

    if (dbAddExercicio(db, &e)) {
        db->nextExercicio++;
        printf("Exercicio criado.\n");
    }
}

static void listarExercicios(const Database *db) {
    int i;

    for (i = 0; i < db->nExercicios; i++) {
        if (db->exercicios[i].estado == ATIVO)
            printf("%d | %s | %s\n", db->exercicios[i].id,
                   db->exercicios[i].nome,
                   nomeGrupoMuscular(db->exercicios[i].grupo));
    }
}

void menuExercicios(Database *db) {
    int opcao;

    do {
        printf("\n========== EXERCICIOS ==========\n");
        printf("1 - Criar exercicio\n2 - Listar exercicios\n0 - Voltar\n");
        opcao = inputInt("Opcao: ", 0, 2);

        if (opcao == 1) criarExercicio(db);
        if (opcao == 2) listarExercicios(db);
    } while (opcao != 0);
}

static void criarPlano(Database *db) {
    PlanoTreino p;
    int idPT, indice;

    idPT = inputInt("ID do PT criador: ", 1, 1000000000);
    indice = dbFindPT(db, idPT);

    if (indice < 0 || db->pts[indice].estado != ATIVO) {
        printf("PT inexistente ou inativo.\n");
        return;
    }

    p.id = db->nextPlano;
    inputStringObrigatoria("Nome do plano: ", p.nome, sizeof(p.nome));
    p.foco = lerFoco();
    p.idPTCriador = idPT;
    p.dataCriacao = dataAtual();
    p.estado = ATIVO;

    if (dbAddPlano(db, &p)) {
        db->nextPlano++;
        printf("Plano criado com ID %d.\n", p.id);
    }
}

static void listarPlanos(const Database *db) {
    int i;

    for (i = 0; i < db->nPlanos; i++) {
        if (db->planos[i].estado == ATIVO)
            printf("%d | %s | %s | PT: %s\n",
                   db->planos[i].id, db->planos[i].nome,
                   nomeFoco(db->planos[i].foco),
                   dbNomePT(db, db->planos[i].idPTCriador));
    }
}

static void adicionarItem(Database *db) {
    ItemPlano item;
    int idPlano, idExercicio, indice;

    idPlano = inputInt("ID do plano: ", 1, 1000000000);
    indice = dbFindPlano(db, idPlano);

    if (indice < 0 || db->planos[indice].estado != ATIVO) {
        printf("Plano inexistente ou inativo.\n");
        return;
    }

    idExercicio = inputInt("ID do exercicio: ", 1, 1000000000);
    indice = dbFindExercicio(db, idExercicio);

    if (indice < 0 || db->exercicios[indice].estado != ATIVO) {
        printf("Exercicio inexistente ou inativo.\n");
        return;
    }

    item.id = db->nextItem;
    item.idPlano = idPlano;
    item.idExercicio = idExercicio;
    item.ordem = inputInt("Ordem: ", 1, 1000);
    item.series = inputInt("Series: ", 1, 100);
    item.repeticoes = inputInt("Repeticoes: ", 1, 1000);
    item.peso = inputDouble("Peso (kg): ", 0, 1000);

    if (dbAddItem(db, &item)) {
        db->nextItem++;
        printf("Exercicio adicionado ao plano.\n");
    }
}

static void listarItensPlano(const Database *db) {
    int id, i;

    id = inputInt("ID do plano: ", 1, 1000000000);

    for (i = 0; i < db->nItens; i++) {
        if (db->itens[i].idPlano == id) {
            printf("Ordem %d | %s | %d series | %d repeticoes | %.2f kg\n",
                   db->itens[i].ordem,
                   dbNomeExercicio(db, db->itens[i].idExercicio),
                   db->itens[i].series, db->itens[i].repeticoes,
                   db->itens[i].peso);
        }
    }
}

void menuPlanos(Database *db) {
    int opcao;

    do {
        printf("\n========== PLANOS ==========\n");
        printf("1 - Criar plano\n2 - Listar planos\n");
        printf("3 - Adicionar exercicio ao plano\n");
        printf("4 - Consultar exercicios de um plano\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 4);

        if (opcao == 1) criarPlano(db);
        if (opcao == 2) listarPlanos(db);
        if (opcao == 3) adicionarItem(db);
        if (opcao == 4) listarItensPlano(db);

    } while (opcao != 0);
}

int clienteTemPlanoAtivo(const Database *db, int idCliente) {
    int i;

    for (i = 0; i < db->nAtribuicoes; i++)
        if (db->atribuicoes[i].idCliente == idCliente &&
            db->atribuicoes[i].estado == ATRIBUICAO_ATIVA)
            return 1;

    return 0;
}

static void atribuirPlano(Database *db) {
    Atribuicao a;
    int cliente, plano, indice;

    cliente = inputInt("ID do cliente: ", 1, 1000000000);
    indice = dbFindCliente(db, cliente);

    if (indice < 0 || db->clientes[indice].estado != ATIVO) {
        printf("Cliente inexistente ou inativo.\n");
        return;
    }

    if (clienteTemPlanoAtivo(db, cliente)) {
        printf("Cliente ja tem um plano ativo.\n");
        return;
    }

    plano = inputInt("ID do plano: ", 1, 1000000000);
    indice = dbFindPlano(db, plano);

    if (indice < 0 || db->planos[indice].estado != ATIVO) {
        printf("Plano inexistente ou inativo.\n");
        return;
    }

    a.id = db->nextAtribuicao;
    a.idCliente = cliente;
    a.idPlano = plano;
    a.dataAtribuicao = dataAtual();
    a.dataInicio = inputDate("Data de inicio");
    a.estado = ATRIBUICAO_ATIVA;

    if (dbAddAtribuicao(db, &a)) {
        db->nextAtribuicao++;
        printf("Plano atribuido.\n");
    }
}

static void listarAtribuicoes(const Database *db) {
    int i;

    for (i = 0; i < db->nAtribuicoes; i++) {
        printf("ID %d | Cliente: %s | Plano: %s | Estado: %s\n",
               db->atribuicoes[i].id,
               dbNomeCliente(db, db->atribuicoes[i].idCliente),
               dbNomePlano(db, db->atribuicoes[i].idPlano),
               nomeEstadoAtribuicao(db->atribuicoes[i].estado));
    }
}

static void estadoAtribuicao(Database *db) {
    int id, indice, estado;

    id = inputInt("ID da atribuicao: ", 1, 1000000000);
    indice = dbFindAtribuicao(db, id);

    if (indice < 0) {
        printf("Atribuicao nao encontrada.\n");
        return;
    }

    printf("1-Ativa 2-Concluida 3-Cancelada\n");
    estado = inputInt("Novo estado: ", 1, 3);

    db->atribuicoes[indice].estado = (EstadoAtribuicao)estado;
    printf("Estado atualizado.\n");
}

static void adicionarComentario(Database *db) {
    Comentario c;
    int idAtribuicao, idItem, indice;

    idAtribuicao = inputInt("ID da atribuicao: ", 1, 1000000000);
    indice = dbFindAtribuicao(db, idAtribuicao);

    if (indice < 0) {
        printf("Atribuicao nao encontrada.\n");
        return;
    }

    idItem = inputInt("ID do item: ", 1, 1000000000);
    indice = dbFindItem(db, idItem);

    if (indice < 0) {
        printf("Item nao encontrado.\n");
        return;
    }

    c.id = db->nextComentario;
    c.idAtribuicao = idAtribuicao;
    c.idItemPlano = idItem;
    c.data = dataAtual();

    inputStringObrigatoria("Comentario: ", c.texto, sizeof(c.texto));

    if (dbAddComentario(db, &c)) {
        db->nextComentario++;
        printf("Comentario guardado.\n");
    }
}

void menuAtribuicoes(Database *db) {
    int opcao;

    do {
        printf("\n========== ATRIBUICOES ==========\n");
        printf("1 - Atribuir plano\n2 - Listar atribuicoes\n");
        printf("3 - Alterar estado\n4 - Adicionar comentario\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 4);

        if (opcao == 1) atribuirPlano(db);
        if (opcao == 2) listarAtribuicoes(db);
        if (opcao == 3) estadoAtribuicao(db);
        if (opcao == 4) adicionarComentario(db);

    } while (opcao != 0);
}

static void criarPagamento(Database *db) {
    Pagamento p;
    int id, indice;

    id = inputInt("ID do cliente: ", 1, 1000000000);
    indice = dbFindCliente(db, id);

    if (indice < 0) {
        printf("Cliente nao encontrado.\n");
        return;
    }

    p.id = db->nextPagamento;
    p.idCliente = id;
    p.mesReferencia = inputInt("Mes: ", 1, 12);
    p.anoReferencia = inputInt("Ano: ", 1900, 2200);
    p.valor = inputDouble("Valor: ", 0.01, 100000);
    p.estado = PAGAMENTO_PENDENTE;
    p.dataPagamento.dia = 0;
    p.dataPagamento.mes = 0;
    p.dataPagamento.ano = 0;

    if (dbAddPagamento(db, &p)) {
        db->nextPagamento++;
        printf("Pagamento registado.\n");
    }
}

void atualizarEstadosPagamentos(Database *db) {
    int i;
    Data hoje = dataAtual();

    for (i = 0; i < db->nPagamentos; i++) {
        if (db->pagamentos[i].estado != PAGAMENTO_PAGO &&
            mesAnteriorAAtual(db->pagamentos[i].mesReferencia,
                              db->pagamentos[i].anoReferencia, hoje))
            db->pagamentos[i].estado = PAGAMENTO_ATRASADO;
    }
}

static void listarPagamentos(const Database *db) {
    int i;

    for (i = 0; i < db->nPagamentos; i++) {
        printf("%d | %s | %02d/%04d | %.2f EUR | %s\n",
               db->pagamentos[i].id,
               dbNomeCliente(db, db->pagamentos[i].idCliente),
               db->pagamentos[i].mesReferencia,
               db->pagamentos[i].anoReferencia,
               db->pagamentos[i].valor,
               nomeEstadoPagamento(db->pagamentos[i].estado));
    }
}

static void pagar(Database *db) {
    int id, indice;

    id = inputInt("ID do pagamento: ", 1, 1000000000);
    indice = dbFindPagamento(db, id);

    if (indice < 0) {
        printf("Pagamento nao encontrado.\n");
        return;
    }

    db->pagamentos[indice].estado = PAGAMENTO_PAGO;
    db->pagamentos[indice].dataPagamento = dataAtual();

    printf("Pagamento atualizado.\n");
}

void menuPagamentos(Database *db) {
    int opcao;

    atualizarEstadosPagamentos(db);

    do {
        printf("\n========== PAGAMENTOS ==========\n");
        printf("1 - Registar mensalidade\n2 - Listar pagamentos\n");
        printf("3 - Registar pagamento efetuado\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 3);

        if (opcao == 1) criarPagamento(db);
        if (opcao == 2) listarPagamentos(db);
        if (opcao == 3) pagar(db);

    } while (opcao != 0);
}

void menuRelatorios(Database *db) {
    int opcao, i, ativos, inativos;
    double total, atrasado;

    do {
        printf("\n========== RELATORIOS ==========\n");
        printf("1 - Total de PTs\n2 - Total de clientes\n");
        printf("3 - Clientes por PT\n4 - Pagamentos mensais\n");
        printf("5 - Exercicios por grupo\n0 - Voltar\n");

        opcao = inputInt("Opcao: ", 0, 5);

        if (opcao == 1) {
            ativos = inativos = 0;
            for (i = 0; i < db->nPTs; i++) {
                if (db->pts[i].estado == ATIVO) ativos++;
                else inativos++;
            }
            printf("Total: %d | Ativos: %d | Inativos: %d\n",
                   db->nPTs, ativos, inativos);
        }

        if (opcao == 2) {
            ativos = inativos = 0;
            for (i = 0; i < db->nClientes; i++) {
                if (db->clientes[i].estado == ATIVO) ativos++;
                else inativos++;
            }
            printf("Total: %d | Ativos: %d | Inativos: %d\n",
                   db->nClientes, ativos, inativos);
        }

        if (opcao == 3) {
            for (i = 0; i < db->nPTs; i++)
                printf("%s: %d clientes\n", db->pts[i].nome,
                       dbClientesAtivosPT(db, db->pts[i].id));
        }

        if (opcao == 4) {
            total = atrasado = 0;
            for (i = 0; i < db->nPagamentos; i++) {
                total += db->pagamentos[i].valor;
                if (db->pagamentos[i].estado == PAGAMENTO_ATRASADO)
                    atrasado += db->pagamentos[i].valor;
            }
            printf("Total registado: %.2f EUR\nEm atraso: %.2f EUR\n",
                   total, atrasado);
        }

        if (opcao == 5) {
            int grupo, j, quantidade;
            for (grupo = 1; grupo <= 7; grupo++) {
                quantidade = 0;
                for (j = 0; j < db->nExercicios; j++)
                    if (db->exercicios[j].grupo == (GrupoMuscular)grupo)
                        quantidade++;
                printf("%s: %d exercicios\n",
                       nomeGrupoMuscular((GrupoMuscular)grupo), quantidade);
            }
        }

    } while (opcao != 0);
}

void painelPrioridades(Database *db) {
    int i, j, encontrou;
    Avaliacao ultima;
    Data hoje = dataAtual();

    atualizarEstadosPagamentos(db);

    printf("\n========== PAINEL DE PRIORIDADES ==========\n");

    for (i = 0; i < db->nClientes; i++) {
        if (db->clientes[i].estado != ATIVO) continue;

        encontrou = 0;

        for (j = 0; j < db->nAvaliacoes; j++) {
            if (db->avaliacoes[j].idCliente == db->clientes[i].id) {
                if (!encontrou ||
                    compararDatas(db->avaliacoes[j].dataAvaliacao,
                                  ultima.dataAvaliacao) > 0) {
                    ultima = db->avaliacoes[j];
                    encontrou = 1;
                }
            }
        }

        if (!encontrou ||
            ultrapassouDoisMeses(ultima.dataAvaliacao, hoje)) {
            printf("ALERTA: %s - avaliacao em falta ou atrasada.\n",
                   db->clientes[i].nome);
        }

        for (j = 0; j < db->nPagamentos; j++) {
            if (db->pagamentos[j].idCliente == db->clientes[i].id &&
                db->pagamentos[j].estado == PAGAMENTO_ATRASADO) {
                printf("ALERTA: %s - pagamento em atraso.\n",
                       db->clientes[i].nome);
                break;
            }
        }
    }
}