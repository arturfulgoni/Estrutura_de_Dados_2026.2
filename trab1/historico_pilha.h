#ifndef HISTORICO_PILHA_H
#define HISTORICO_PILHA_H

#include "Lista_de_pacientes.h"
#include "Sala_de_espera.h"

#define TAM_NOME 100
#define TAM_DESC 200

typedef struct {
    int id_atendimento;
    Paciente paciente;
    char descricao[TAM_DESC];
} Atendimento;

typedef struct NoPilha {
    Atendimento dado;
    struct NoPilha* proximo;
} NoPilha;

typedef struct {
    NoPilha* topo;
    int quantidade;
} PilhaHistorico;

PilhaHistorico* criar_pilha(void);
void empilhar_atendimento(PilhaHistorico* pilha, Paciente paciente, int id_atendimento, const char* desc);
int desfazer_ultimo_atendimento(PilhaHistorico* pilha, SalaEspera* sala);
void exibir_historico(PilhaHistorico* pilha);
void liberar_pilha(PilhaHistorico* pilha);

#endif