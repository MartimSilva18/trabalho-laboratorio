#ifndef UTIL_H
#define UTIL_H

#include "estruturas.h"

int inputInt(const char *mensagem, int minimo, int maximo);
double inputDouble(const char *mensagem, double minimo, double maximo);
void inputString(const char *mensagem, char *destino, unsigned int tamanho);
void inputStringObrigatoria(const char *mensagem, char *destino, unsigned int tamanho);

Data dataAtual(void);
Data inputDate(const char *mensagem);
int dataValida(Data data);
int compararDatas(Data a, Data b);
int ultrapassouDoisMeses(Data ultimaAvaliacao, Data hoje);
int mesAnteriorAAtual(int mes, int ano, Data hoje);
void imprimirData(Data data);

const char *nomeEstado(Estado estado);
const char *nomeEspecialidade(Especialidade especialidade);
const char *nomeGrupoMuscular(GrupoMuscular grupo);
const char *nomeFoco(FocoTreino foco);
const char *nomeEstadoAtribuicao(EstadoAtribuicao estado);
const char *nomeEstadoPagamento(EstadoPagamento estado);

void logMessage(const char *acao, const char *descricao);

void dbInit(Database *db);
void dbFree(Database *db);
int dbLoad(Database *db, const char *filename);
int dbSave(const Database *db, const char *filename);

int dbAddPT(Database *db, const PersonalTrainer *registo);
int dbAddCliente(Database *db, const Cliente *registo);
int dbAddAvaliacao(Database *db, const Avaliacao *registo);
int dbAddExercicio(Database *db, const Exercicio *registo);
int dbAddPlano(Database *db, const PlanoTreino *registo);
int dbAddItem(Database *db, const ItemPlano *registo);
int dbAddAtribuicao(Database *db, const Atribuicao *registo);
int dbAddComentario(Database *db, const Comentario *registo);
int dbAddPagamento(Database *db, const Pagamento *registo);

int dbFindPT(const Database *db, int id);
int dbFindCliente(const Database *db, int id);
int dbFindAvaliacao(const Database *db, int id);
int dbFindExercicio(const Database *db, int id);
int dbFindPlano(const Database *db, int id);
int dbFindItem(const Database *db, int id);
int dbFindAtribuicao(const Database *db, int id);
int dbFindPagamento(const Database *db, int id);

int dbClientesAtivosPT(const Database *db, int idPT);
int dbPlanoTemAtribuicoes(const Database *db, int idPlano);
int dbExercicioEstaEmPlano(const Database *db, int idExercicio);
int dbComentariosItem(const Database *db, int idItem);

const char *dbNomePT(const Database *db, int idPT);
const char *dbNomeCliente(const Database *db, int idCliente);
const char *dbNomeExercicio(const Database *db, int idExercicio);
const char *dbNomePlano(const Database *db, int idPlano);

#endif