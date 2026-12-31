#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#define MAX_NOME 80
#define MAX_EMAIL 100
#define MAX_TELEFONE 25
#define MAX_EQUIPAMENTO 100
#define MAX_OBSERVACOES 200
#define MAX_COMENTARIO 200
#define MAX_ESPECIALIDADES_PT 5

typedef struct {
    int dia, mes, ano;
} Data;

typedef enum { INATIVO = 0, ATIVO = 1 } Estado;

typedef enum {
    ESP_MUSCULACAO = 1,
    ESP_FUNCIONAL,
    ESP_CARDIO,
    ESP_REABILITACAO,
    ESP_CROSSFIT
} Especialidade;

typedef enum {
    GRUPO_PEITO = 1,
    GRUPO_COSTAS,
    GRUPO_PERNAS,
    GRUPO_OMBROS,
    GRUPO_BRACOS,
    GRUPO_CORE,
    GRUPO_CARDIO
} GrupoMuscular;

typedef enum {
    FOCO_PEITO = 1,
    FOCO_COSTAS,
    FOCO_PERNAS,
    FOCO_OMBROS,
    FOCO_BRACOS,
    FOCO_FULL_BODY,
    FOCO_PUSH,
    FOCO_PULL,
    FOCO_CARDIO,
    FOCO_CORE
} FocoTreino;

typedef enum {
    ATRIBUICAO_ATIVA = 1,
    ATRIBUICAO_CONCLUIDA,
    ATRIBUICAO_CANCELADA
} EstadoAtribuicao;

typedef enum {
    PAGAMENTO_PAGO = 1,
    PAGAMENTO_PENDENTE,
    PAGAMENTO_ATRASADO
} EstadoPagamento;

typedef struct {
    int id;
    char nome[MAX_NOME];
    int numeroEspecialidades;
    Especialidade especialidades[MAX_ESPECIALIDADES_PT];
    Data dataAdmissao;
    Estado estado;
} PersonalTrainer;

typedef struct {
    int id;
    char nome[MAX_NOME];
    Data dataNascimento;
    char email[MAX_EMAIL];
    char telefone[MAX_TELEFONE];
    Data dataInscricao;
    Estado estado;
    int idPT;
} Cliente;

typedef struct {
    int id;
    int idCliente;
    Data dataAvaliacao;
    double peso;
    double altura;
    double percentagemAgua;
    double massaGorda;
    double massaMagra;
    double imc;
    char observacoes[MAX_OBSERVACOES];
} Avaliacao;

typedef struct {
    int id;
    char nome[MAX_NOME];
    GrupoMuscular grupo;
    char equipamento[MAX_EQUIPAMENTO];
    Estado estado;
} Exercicio;

typedef struct {
    int id;
    char nome[MAX_NOME];
    FocoTreino foco;
    int idPTCriador;
    Data dataCriacao;
    Estado estado;
} PlanoTreino;

typedef struct {
    int id;
    int idPlano;
    int idExercicio;
    int ordem;
    int series;
    int repeticoes;
    double peso;
} ItemPlano;

typedef struct {
    int id;
    int idCliente;
    int idPlano;
    Data dataAtribuicao;
    Data dataInicio;
    EstadoAtribuicao estado;
} Atribuicao;

typedef struct {
    int id;
    int idAtribuicao;
    int idItemPlano;
    Data data;
    char texto[MAX_COMENTARIO];
} Comentario;

typedef struct {
    int id;
    int idCliente;
    int mesReferencia;
    int anoReferencia;
    double valor;
    Data dataPagamento;
    EstadoPagamento estado;
} Pagamento;

typedef struct {
    PersonalTrainer *pts;
    int nPTs, capPTs, nextPT;

    Cliente *clientes;
    int nClientes, capClientes, nextCliente;

    Avaliacao *avaliacoes;
    int nAvaliacoes, capAvaliacoes, nextAvaliacao;

    Exercicio *exercicios;
    int nExercicios, capExercicios, nextExercicio;

    PlanoTreino *planos;
    int nPlanos, capPlanos, nextPlano;

    ItemPlano *itens;
    int nItens, capItens, nextItem;

    Atribuicao *atribuicoes;
    int nAtribuicoes, capAtribuicoes, nextAtribuicao;

    Comentario *comentarios;
    int nComentarios, capComentarios, nextComentario;

    Pagamento *pagamentos;
    int nPagamentos, capPagamentos, nextPagamento;
} Database;

#endif