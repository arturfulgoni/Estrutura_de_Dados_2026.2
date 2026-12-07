#ifndef GRAFO_H
#define GRAFO_H

#include "hash.h"

#define MAX_CIDADES 50

// Estrutura que representa o grafo de cidades e estradas
typedef struct {
    int qtd_cidades;                  // Quantidade atual de cidades cadastradas
    int capacidade;                   // Capacidade máxima de vértices do grafo
    int **M;                          // Matriz de adjacência com as distâncias em km
    char nomes[MAX_CIDADES][MAX_NOME]; // Vetor que mapeia índice -> nome da cidade
    Hash *tabela;                     // Tabela hash que mapeia nome da cidade -> índice
} Grafo;

// Aloca e inicializa o grafo e sua tabela hash com a capacidade informada
Grafo* criar_grafo(int capacidade);

// Libera toda a memória do grafo (matriz, tabela hash e struct) e zera o ponteiro
void destruir_grafo(Grafo **p);

// Cadastra uma nova cidade no grafo e na tabela hash;
// Retorna 1 se sucesso, -1 se a cidade já estiver cadastrada ou -2 se o limite for atingido
int cadastrar_cidade(Grafo *p, const char *nome);

// Insere uma estrada não-direcionada entre duas cidades com distância em km
int inserir_estrada(Grafo *p, const char *cidade_a, const char *cidade_b, int km);

// Verifica se existe estrada entre os índices u e v (retorna 0 ou a distância em km)
int tem_aresta(Grafo *p, int u, int v);

// Funções dos comandos
// Exibe a posição da cidade na tabela hash
void comando_hash(Grafo *p, const char *nome);

// Lista os vizinhos diretos de uma cidade em ordem alfabética com suas distâncias
void comando_vizinhos(Grafo *p, const char *nome);

// Lista todas as cidades alcançáveis a partir de uma origem usando BFS
void comando_alcance(Grafo *p, const char *nome);

// Identifica e lista os componentes conexos (regiões) do grafo usando DFS
void comando_regioes(Grafo *p);

// Calcula e exibe o menor caminho entre origem e destino usando Dijkstra
void comando_rota(Grafo *p, const char *origem, const char *destino);

//void debug_imprimir_hash(Hash *p);

#endif