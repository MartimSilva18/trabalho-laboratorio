#ifndef GESTAO_H
#define GESTAO_H

#include "estruturas.h"

void menuPT(Database *db);
void menuClientes(Database *db);
int atribuirPTEquilibrado(const Database *db);

void menuAvaliacoes(Database *db);
int obterPrimeiraUltimaAvaliacao(
    const Database *db,
    int idCliente,
    Avaliacao *primeira,
    Avaliacao *ultima
);

void menuExercicios(Database *db);
void menuPlanos(Database *db);
void menuAtribuicoes(Database *db);
int clienteTemPlanoAtivo(const Database *db, int idCliente);

void menuPagamentos(Database *db);
void atualizarEstadosPagamentos(Database *db);

void menuRelatorios(Database *db);
void painelPrioridades(Database *db);

#endif