#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico_pilha.h"
#include "Sala_de_espera.h"

PilhaHistorico* criar_pilha(void) {
    PilhaHistorico* pilha = (PilhaHistorico*) malloc(sizeof(PilhaHistorico));
    if (pilha != NULL) {
        pilha->topo = NULL;
        pilha->quantidade = 0;
    }
    return pilha;
}

void empilhar_atendimento(PilhaHistorico* pilha, Paciente paciente, int id_atendimento, const char* desc) {
    if (pilha == NULL) return;

    NoPilha* novo = (NoPilha*) malloc(sizeof(NoPilha));
    if (novo == NULL) {
        printf("Erro ao alocar memória para o histórico.\n");
        return;
    }

    novo->dado.id_atendimento = id_atendimento;
    novo->dado.paciente = paciente;

    strncpy(novo->dado.descricao, desc, TAM_DESC - 1);
    novo->dado.descricao[TAM_DESC - 1] = '\0';

    novo->proximo = pilha->topo;
    pilha->topo = novo;
    pilha->quantidade++;

    printf("Atendimento #%d registado no histórico para %s (ID: %d)!\n", id_atendimento, paciente.nome, paciente.id);
}

int desfazer_ultimo_atendimento(PilhaHistorico* pilha, SalaEspera* sala) {
    if (pilha == NULL || pilha->topo == NULL) {
        printf("Nenhum atendimento para desfazer (Histórico vazio).\n");
        return 0;
    }

    NoPilha* no_remover = pilha->topo;
    Atendimento desfeito = no_remover->dado;

    pilha->topo = pilha->topo->proximo;
    free(no_remover);
    pilha->quantidade--;

    if (sala != NULL) {
        entrar_na_fila(sala, desfeito.paciente);
    }

    printf("\n=== ATENDIMENTO DESFEITO ===\n");
    printf("ID do atendimento: %d\n", desfeito.id_atendimento);
    printf("Paciente: %s (ID: %d)\n", desfeito.paciente.nome, desfeito.paciente.id);
    printf("Descrição: %s\n", desfeito.descricao);
    printf("============================\n");

    return 1;
}

void exibir_historico(PilhaHistorico* pilha) {
    if (pilha == NULL || pilha->topo == NULL) {
        printf("\nHistórico de atendimentos está vazio.\n");
        return;
    }

    printf("\n--- HISTÓRICO DE ATENDIMENTOS (Topo -> Base) ---\n");
    NoPilha* atual = pilha->topo;
    int pos = 1;

    while (atual != NULL) {
        printf("[%d] ID do atendimento: %d | Paciente: %s (ID: %d) | Descrição: %s\n",
               pos++, atual->dado.id_atendimento, atual->dado.paciente.nome, atual->dado.paciente.id, atual->dado.descricao);
        atual = atual->proximo;
    }
    printf("Total de atendimentos registados: %d\n", pilha->quantidade);
}

void liberar_pilha(PilhaHistorico* pilha) {
    if (pilha == NULL) return;

    NoPilha* atual = pilha->topo;
    while (atual != NULL) {
        NoPilha* aux = atual;
        atual = atual->proximo;
        free(aux);
    }
    free(pilha);
}