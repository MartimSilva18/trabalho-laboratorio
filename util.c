#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "util.h"

int inputInt(const char *mensagem, int minimo, int maximo) {
    char linha[100], extra;
    int valor;

    do {
        printf("%s", mensagem);
        if (fgets(linha, sizeof(linha), stdin) == NULL) exit(1);

        if (sscanf(linha, "%d %c", &valor, &extra) == 1 &&
            valor >= minimo && valor <= maximo)
            return valor;

        printf("Valor invalido.\n");
    } while (1);
}

double inputDouble(const char *mensagem, double minimo, double maximo) {
    char linha[100], extra;
    double valor;

    do {
        printf("%s", mensagem);
        if (fgets(linha, sizeof(linha), stdin) == NULL) exit(1);

        if (sscanf(linha, "%lf %c", &valor, &extra) == 1 &&
            valor >= minimo && valor <= maximo)
            return valor;

        printf("Valor invalido.\n");
    } while (1);
}

void inputString(const char *mensagem, char *destino, unsigned int tamanho) {
    size_t n;
    printf("%s", mensagem);
    if (fgets(destino, (int)tamanho, stdin) == NULL) exit(1);

    n = strlen(destino);
    if (n > 0 && destino[n - 1] == '\n')
        destino[n - 1] = '\0';
    else {
        int c;
        do {
            c = getchar();
        } while (c != '\n' && c != EOF);
    }
}

void inputStringObrigatoria(const char *mensagem, char *destino, unsigned int tamanho) {
    do {
        inputString(mensagem, destino, tamanho);
        if (strlen(destino) == 0)
            printf("Campo obrigatorio.\n");
    } while (strlen(destino) == 0);
}

static int bissexto(int ano) {
    return ano % 400 == 0 || (ano % 4 == 0 && ano % 100 != 0);
}

static int diasMes(int mes, int ano) {
    int dias[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (mes == 2 && bissexto(ano)) return 29;
    return dias[mes];
}

int dataValida(Data data) {
    if (data.ano < 1900 || data.ano > 2200 ||
        data.mes < 1 || data.mes > 12) return 0;
    return data.dia >= 1 && data.dia <= diasMes(data.mes, data.ano);
}

Data dataAtual(void) {
    Data d;
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);

    d.dia = t->tm_mday;
    d.mes = t->tm_mon + 1;
    d.ano = t->tm_year + 1900;
    return d;
}

Data inputDate(const char *mensagem) {
    Data d;
    printf("%s\n", mensagem);

    do {
        d.dia = inputInt("Dia: ", 1, 31);
        d.mes = inputInt("Mes: ", 1, 12);
        d.ano = inputInt("Ano: ", 1900, 2200);
        if (!dataValida(d)) printf("Data invalida.\n");
    } while (!dataValida(d));

    return d;
}

int compararDatas(Data a, Data b) {
    if (a.ano != b.ano) return a.ano - b.ano;
    if (a.mes != b.mes) return a.mes - b.mes;
    return a.dia - b.dia;
}

int ultrapassouDoisMeses(Data ultima, Data hoje) {
    Data limite = hoje;
    limite.mes -= 2;

    while (limite.mes <= 0) {
        limite.mes += 12;
        limite.ano--;
    }

    if (limite.dia > diasMes(limite.mes, limite.ano))
        limite.dia = diasMes(limite.mes, limite.ano);

    return compararDatas(ultima, limite) < 0;
}

int mesAnteriorAAtual(int mes, int ano, Data hoje) {
    return ano < hoje.ano || (ano == hoje.ano && mes < hoje.mes);
}

void imprimirData(Data d) {
    if (d.dia == 0) printf("--/--/----");
    else printf("%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

const char *nomeEstado(Estado e) {
    return e == ATIVO ? "Ativo" : "Inativo";
}

const char *nomeEspecialidade(Especialidade e) {
    switch (e) {
        case ESP_MUSCULACAO: return "Musculacao";
        case ESP_FUNCIONAL: return "Funcional";
        case ESP_CARDIO: return "Cardio";
        case ESP_REABILITACAO: return "Reabilitacao";
        case ESP_CROSSFIT: return "Crossfit";
        default: return "Desconhecida";
    }
}

const char *nomeGrupoMuscular(GrupoMuscular g) {
    switch (g) {
        case GRUPO_PEITO: return "Peito";
        case GRUPO_COSTAS: return "Costas";
        case GRUPO_PERNAS: return "Pernas";
        case GRUPO_OMBROS: return "Ombros";
        case GRUPO_BRACOS: return "Bracos";
        case GRUPO_CORE: return "Core";
        case GRUPO_CARDIO: return "Cardio";
        default: return "Desconhecido";
    }
}

const char *nomeFoco(FocoTreino f) {
    switch (f) {
        case FOCO_PEITO: return "Peito";
        case FOCO_COSTAS: return "Costas";
        case FOCO_PERNAS: return "Pernas";
        case FOCO_OMBROS: return "Ombros";
        case FOCO_BRACOS: return "Bracos";
        case FOCO_FULL_BODY: return "Full Body";
        case FOCO_PUSH: return "Push";
        case FOCO_PULL: return "Pull";
        case FOCO_CARDIO: return "Cardio";
        case FOCO_CORE: return "Core";
        default: return "Desconhecido";
    }
}

const char *nomeEstadoAtribuicao(EstadoAtribuicao e) {
    switch (e) {
        case ATRIBUICAO_ATIVA: return "Ativa";
        case ATRIBUICAO_CONCLUIDA: return "Concluida";
        case ATRIBUICAO_CANCELADA: return "Cancelada";
        default: return "Desconhecido";
    }
}

const char *nomeEstadoPagamento(EstadoPagamento e) {
    switch (e) {
        case PAGAMENTO_PAGO: return "Pago";
        case PAGAMENTO_PENDENTE: return "Pendente";
        case PAGAMENTO_ATRASADO: return "Atrasado";
        default: return "Desconhecido";
    }
}

void logMessage(const char *acao, const char *descricao) {
    FILE *f = fopen("logs.txt", "a");
    time_t agora = time(NULL);
    struct tm *t = localtime(&agora);

    if (f == NULL) return;

    if (t != NULL)
        fprintf(f, "%02d/%02d/%04d %02d:%02d:%02d | %s | %s\n",
                t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
                t->tm_hour, t->tm_min, t->tm_sec, acao, descricao);
    fclose(f);
}

void dbInit(Database *db) {
    memset(db, 0, sizeof(Database));
    db->nextPT = db->nextCliente = db->nextAvaliacao = 1;
    db->nextExercicio = db->nextPlano = db->nextItem = 1;
    db->nextAtribuicao = db->nextComentario = db->nextPagamento = 1;
}

void dbFree(Database *db) {
    free(db->pts);
    free(db->clientes);
    free(db->avaliacoes);
    free(db->exercicios);
    free(db->planos);
    free(db->itens);
    free(db->atribuicoes);
    free(db->comentarios);
    free(db->pagamentos);
    dbInit(db);
}

#define ADD(nome, campo, n, cap, tipo) \
int nome(Database *db, const tipo *r) { \
    tipo *p; \
    if (db->n == db->cap) { \
        p = (tipo *)realloc(db->campo, (db->cap + 10) * sizeof(tipo)); \
        if (p == NULL) return 0; \
        db->campo = p; \
        db->cap += 10; \
    } \
    db->campo[db->n++] = *r; \
    return 1; \
}

ADD(dbAddPT, pts, nPTs, capPTs, PersonalTrainer)
ADD(dbAddCliente, clientes, nClientes, capClientes, Cliente)
ADD(dbAddAvaliacao, avaliacoes, nAvaliacoes, capAvaliacoes, Avaliacao)
ADD(dbAddExercicio, exercicios, nExercicios, capExercicios, Exercicio)
ADD(dbAddPlano, planos, nPlanos, capPlanos, PlanoTreino)
ADD(dbAddItem, itens, nItens, capItens, ItemPlano)
ADD(dbAddAtribuicao, atribuicoes, nAtribuicoes, capAtribuicoes, Atribuicao)
ADD(dbAddComentario, comentarios, nComentarios, capComentarios, Comentario)
ADD(dbAddPagamento, pagamentos, nPagamentos, capPagamentos, Pagamento)

#define FIND(nome, campo, n, tipo) \
int nome(const Database *db, int id) { \
    int i; \
    for (i = 0; i < db->n; i++) \
        if (db->campo[i].id == id) return i; \
    return -1; \
}

FIND(dbFindPT, pts, nPTs, PersonalTrainer)
FIND(dbFindCliente, clientes, nClientes, Cliente)
FIND(dbFindAvaliacao, avaliacoes, nAvaliacoes, Avaliacao)
FIND(dbFindExercicio, exercicios, nExercicios, Exercicio)
FIND(dbFindPlano, planos, nPlanos, PlanoTreino)
FIND(dbFindItem, itens, nItens, ItemPlano)
FIND(dbFindAtribuicao, atribuicoes, nAtribuicoes, Atribuicao)
FIND(dbFindPagamento, pagamentos, nPagamentos, Pagamento)

int dbClientesAtivosPT(const Database *db, int idPT) {
    int i, total = 0;
    for (i = 0; i < db->nClientes; i++)
        if (db->clientes[i].idPT == idPT && db->clientes[i].estado == ATIVO)
            total++;
    return total;
}

int dbPlanoTemAtribuicoes(const Database *db, int idPlano) {
    int i;
    for (i = 0; i < db->nAtribuicoes; i++)
        if (db->atribuicoes[i].idPlano == idPlano) return 1;
    return 0;
}

int dbExercicioEstaEmPlano(const Database *db, int idExercicio) {
    int i;
    for (i = 0; i < db->nItens; i++)
        if (db->itens[i].idExercicio == idExercicio) return 1;
    return 0;
}

int dbComentariosItem(const Database *db, int idItem) {
    int i, total = 0;
    for (i = 0; i < db->nComentarios; i++)
        if (db->comentarios[i].idItemPlano == idItem) total++;
    return total;
}

const char *dbNomePT(const Database *db, int id) {
    int i = dbFindPT(db, id);
    return i < 0 ? "PT inexistente" : db->pts[i].nome;
}

const char *dbNomeCliente(const Database *db, int id) {
    int i = dbFindCliente(db, id);
    return i < 0 ? "Cliente inexistente" : db->clientes[i].nome;
}

const char *dbNomeExercicio(const Database *db, int id) {
    int i = dbFindExercicio(db, id);
    return i < 0 ? "Exercicio inexistente" : db->exercicios[i].nome;
}

const char *dbNomePlano(const Database *db, int id) {
    int i = dbFindPlano(db, id);
    return i < 0 ? "Plano inexistente" : db->planos[i].nome;
}

int dbSave(const Database *db, const char *filename) {
    FILE *f = fopen(filename, "wb");
    int n[9];

    if (f == NULL) return 0;

    n[0] = db->nPTs; n[1] = db->nClientes;
    n[2] = db->nAvaliacoes; n[3] = db->nExercicios;
    n[4] = db->nPlanos; n[5] = db->nItens;
    n[6] = db->nAtribuicoes; n[7] = db->nComentarios;
    n[8] = db->nPagamentos;

    fwrite(n, sizeof(int), 9, f);
    fwrite(db->pts, sizeof(PersonalTrainer), db->nPTs, f);
    fwrite(db->clientes, sizeof(Cliente), db->nClientes, f);
    fwrite(db->avaliacoes, sizeof(Avaliacao), db->nAvaliacoes, f);
    fwrite(db->exercicios, sizeof(Exercicio), db->nExercicios, f);
    fwrite(db->planos, sizeof(PlanoTreino), db->nPlanos, f);
    fwrite(db->itens, sizeof(ItemPlano), db->nItens, f);
    fwrite(db->atribuicoes, sizeof(Atribuicao), db->nAtribuicoes, f);
    fwrite(db->comentarios, sizeof(Comentario), db->nComentarios, f);
    fwrite(db->pagamentos, sizeof(Pagamento), db->nPagamentos, f);

    fwrite(&db->nextPT, sizeof(int), 9, f);
    fclose(f);
    return 1;
}

int dbLoad(Database *db, const char *filename) {
    FILE *f = fopen(filename, "rb");
    int n[9];

    if (f == NULL) return 1;

    if (fread(n, sizeof(int), 9, f) != 9) {
        fclose(f);
        return 0;
    }

    if (n[0] < 0 || n[1] < 0 || n[2] < 0 || n[3] < 0 ||
        n[4] < 0 || n[5] < 0 || n[6] < 0 || n[7] < 0 || n[8] < 0) {
        fclose(f);
        return 0;
    }

    db->nPTs = db->capPTs = n[0];
    db->nClientes = db->capClientes = n[1];
    db->nAvaliacoes = db->capAvaliacoes = n[2];
    db->nExercicios = db->capExercicios = n[3];
    db->nPlanos = db->capPlanos = n[4];
    db->nItens = db->capItens = n[5];
    db->nAtribuicoes = db->capAtribuicoes = n[6];
    db->nComentarios = db->capComentarios = n[7];
    db->nPagamentos = db->capPagamentos = n[8];

    if (n[0]) db->pts = (PersonalTrainer *)malloc(n[0] * sizeof(PersonalTrainer));
    if (n[1]) db->clientes = (Cliente *)malloc(n[1] * sizeof(Cliente));
    if (n[2]) db->avaliacoes = (Avaliacao *)malloc(n[2] * sizeof(Avaliacao));
    if (n[3]) db->exercicios = (Exercicio *)malloc(n[3] * sizeof(Exercicio));
    if (n[4]) db->planos = (PlanoTreino *)malloc(n[4] * sizeof(PlanoTreino));
    if (n[5]) db->itens = (ItemPlano *)malloc(n[5] * sizeof(ItemPlano));
    if (n[6]) db->atribuicoes = (Atribuicao *)malloc(n[6] * sizeof(Atribuicao));
    if (n[7]) db->comentarios = (Comentario *)malloc(n[7] * sizeof(Comentario));
    if (n[8]) db->pagamentos = (Pagamento *)malloc(n[8] * sizeof(Pagamento));

    if ((n[0] && !db->pts) || (n[1] && !db->clientes) ||
        (n[2] && !db->avaliacoes) || (n[3] && !db->exercicios) ||
        (n[4] && !db->planos) || (n[5] && !db->itens) ||
        (n[6] && !db->atribuicoes) || (n[7] && !db->comentarios) ||
        (n[8] && !db->pagamentos)) {
        fclose(f);
        dbFree(db);
        return 0;
    }

    if (fread(db->pts, sizeof(PersonalTrainer), n[0], f) != (size_t)n[0] ||
        fread(db->clientes, sizeof(Cliente), n[1], f) != (size_t)n[1] ||
        fread(db->avaliacoes, sizeof(Avaliacao), n[2], f) != (size_t)n[2] ||
        fread(db->exercicios, sizeof(Exercicio), n[3], f) != (size_t)n[3] ||
        fread(db->planos, sizeof(PlanoTreino), n[4], f) != (size_t)n[4] ||
        fread(db->itens, sizeof(ItemPlano), n[5], f) != (size_t)n[5] ||
        fread(db->atribuicoes, sizeof(Atribuicao), n[6], f) != (size_t)n[6] ||
        fread(db->comentarios, sizeof(Comentario), n[7], f) != (size_t)n[7] ||
        fread(db->pagamentos, sizeof(Pagamento), n[8], f) != (size_t)n[8]) {
        fclose(f);
        dbFree(db);
        return 0;
    }

    if (fread(&db->nextPT, sizeof(int), 9, f) != 9) {
        fclose(f);
        dbFree(db);
        return 0;
    }

    fclose(f);
    return 1;
}