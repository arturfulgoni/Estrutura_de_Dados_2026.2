#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

#define INF 1000000000

// Struct auxiliar para armazenar um vizinho e sua distância antes da ordenação
typedef struct {
    char nome[MAX_NOME];
    int km;
} Vizinho;

// Struct auxiliar para armazenar as cidades de um componente conexo (região)
typedef struct {
    char cidades[MAX_CIDADES][MAX_NOME];
    int qtd;
} Regiao;

// Comparador de strings para uso com qsort
static int comparar_strings(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

// Comparador de vizinhos pelo nome em ordem alfabética para uso com qsort
static int comparar_vizinhos(const void *a, const void *b) {
    const Vizinho *va = (const Vizinho *)a;
    const Vizinho *vb = (const Vizinho *)b;
    return strcmp(va->nome, vb->nome);
}

// Comparador de regiões pela primeira cidade de cada região para uso com qsort
static int comparar_regioes(const void *a, const void *b) {
    const Regiao *ra = (const Regiao *)a;
    const Regiao *rb = (const Regiao *)b;
    return strcmp(ra->cidades[0], rb->cidades[0]);
}

// Aloca o grafo, cria a tabela hash e inicializa a matriz de adjacência com zeros
Grafo* criar_grafo(int capacidade) {
    Grafo *p = (Grafo*) malloc(sizeof(Grafo));
    p->qtd_cidades = 0;
    p->capacidade = capacidade;
    p->tabela = criar_hash(TAM_HASH); // Cria a hash de tamanho 53 junto com o grafo

    p->M = (int**) malloc(capacidade * sizeof(int*));
    for (int i = 0; i < capacidade; i++) {
        p->M[i] = (int*) malloc(capacidade * sizeof(int));
        for (int j = 0; j < capacidade; j++) {
            p->M[i][j] = 0;
        }
    }
    return p;
}

// Libera a matriz de adjacência, a tabela hash e a struct Grafo
void destruir_grafo(Grafo **p) {
    if (p == NULL || *p == NULL) return;

    for (int i = 0; i < (*p)->capacidade; i++) {
        free((*p)->M[i]);
    }
    free((*p)->M);
    destruir_hash(&((*p)->tabela)); // Já libera a hash automaticamente
    free(*p);
    *p = NULL;
}

// Cadastra uma cidade no grafo e na tabela hash;
// Retorna 1 (sucesso), -1 (cidade duplicada) ou -2 (limite de capacidade atingido)
int cadastrar_cidade(Grafo *p, const char *nome) {
    if (p->qtd_cidades >= p->capacidade) return -2;

    int idx = p->qtd_cidades;
    // Tenta inserir na hash; se já existir, inserir_hash retorna 0
    if (!inserir_hash(p->tabela, nome, idx)) {
        return -1;
    }

    strcpy(p->nomes[idx], nome);
    p->qtd_cidades++;
    return 1;
}

// Insere uma aresta não-direcionada (bidirecional) com peso km entre duas cidades.
// Nota de projeto: se já existir uma estrada entre cidade_a e cidade_b,
// a nova distância (km) sobrescreve o peso anterior na matriz de adjacência.
int inserir_estrada(Grafo *p, const char *cidade_a, const char *cidade_b, int km) {
    if (km <= 0) {
        printf("ERRO: distancia invalida\n");
        return 0;
    }

    int u = buscar_hash(p->tabela, cidade_a);
    if (u == -1) {
        printf("ERRO: cidade %s nao encontrada\n", cidade_a);
        return 0;
    }

    int v = buscar_hash(p->tabela, cidade_b);
    if (v == -1) {
        printf("ERRO: cidade %s nao encontrada\n", cidade_b);
        return 0;
    }

    if (u == v) {
        printf("ERRO: estrada para a mesma cidade\n");
        return 0;
    }

    p->M[u][v] = km;
    p->M[v][u] = km;
    return 1;
}

// Retorna a distância em km entre u e v (ou 0 se não houver estrada)
int tem_aresta(Grafo *p, int u, int v) {
    return p->M[u][v]; // Retorna 0 se não há estrada, ou a distância em km
}

// Exibe a posição da cidade na tabela hash
void comando_hash(Grafo *p, const char *nome) {
    if (buscar_hash(p->tabela, nome) == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }
    printf("%s -> posicao %d\n", nome, posicao_hash(nome, p->tabela->M));
}
/* ======================== COMANDO VIZINHOS ======================== */

// Lista todas as cidades diretamente conectadas à cidade informada, em ordem alfabética
void comando_vizinhos(Grafo *p, const char *nome) {
    int u = buscar_hash(p->tabela, nome);
    if (u == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    Vizinho lista[MAX_CIDADES];
    int qtd_vizinhos = 0;

    for (int v = 0; v < p->qtd_cidades; v++) {
        if (p->M[u][v] > 0) {
            strcpy(lista[qtd_vizinhos].nome, p->nomes[v]);
            lista[qtd_vizinhos].km = p->M[u][v];
            qtd_vizinhos++;
        }
    }

    qsort(lista, qtd_vizinhos, sizeof(Vizinho), comparar_vizinhos);

    for (int i = 0; i < qtd_vizinhos; i++) {
        printf("%s %d\n", lista[i].nome, lista[i].km);
    }
}

/* ======================== BFS: COMANDO ALCANCE ======================== */

// Executa Busca em Largura (BFS) para listar todas as cidades alcançáveis a partir da origem
void comando_alcance(Grafo *p, const char *nome) {
    int origem = buscar_hash(p->tabela, nome);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    int visitado[MAX_CIDADES] = {0};
    int fila[MAX_CIDADES];
    int inicio = 0, fim = 0;

    char alcancaveis[MAX_CIDADES][MAX_NOME];
    int qtd_alc = 0;

    visitado[origem] = 1;
    fila[fim++] = origem;

    while (inicio < fim) {
        int u = fila[inicio++];

        for (int v = 0; v < p->qtd_cidades; v++) {
            if (p->M[u][v] > 0 && !visitado[v]) {
                visitado[v] = 1;
                fila[fim++] = v;
                strcpy(alcancaveis[qtd_alc++], p->nomes[v]);
            }
        }
    }

    qsort(alcancaveis, qtd_alc, sizeof(alcancaveis[0]), comparar_strings);

    for (int i = 0; i < qtd_alc; i++) {
        if (i > 0) printf(" ");
        printf("%s", alcancaveis[i]);
    }
    printf("\n");
}

/* ======================== DFS: COMANDO REGIOES ======================== */

// Busca em Profundidade (DFS) recursiva para coletar todas as cidades de um componente conexo
static void dfs_regiao(Grafo *p, int u, int visitado[], Regiao *reg) {
    visitado[u] = 1;
    strcpy(reg->cidades[reg->qtd++], p->nomes[u]);

    for (int v = 0; v < p->qtd_cidades; v++) {
        if (p->M[u][v] > 0 && !visitado[v]) {
            dfs_regiao(p, v, visitado, reg);
        }
    }
}

// Encontra todos os componentes conexos (regiões) do grafo e os exibe ordenados
void comando_regioes(Grafo *p) {
    int visitado[MAX_CIDADES] = {0};
    Regiao regioes[MAX_CIDADES];
    int qtd_regioes = 0;

    for (int i = 0; i < p->qtd_cidades; i++) {
        if (!visitado[i]) {
            regioes[qtd_regioes].qtd = 0;
            dfs_regiao(p, i, visitado, &regioes[qtd_regioes]);

            // Ordena as cidades dentro desta região em ordem alfabética
            qsort(regioes[qtd_regioes].cidades,
                  regioes[qtd_regioes].qtd,
                  sizeof(regioes[0].cidades[0]),
                  comparar_strings);

            qtd_regioes++;
        }
    }

    // Ordena as regiões pela primeira cidade de cada uma
    qsort(regioes, qtd_regioes, sizeof(Regiao), comparar_regioes);

    printf("%d regioes\n", qtd_regioes);
    for (int i = 0; i < qtd_regioes; i++) {
        printf("Regiao %d:", i + 1);
        for (int j = 0; j < regioes[i].qtd; j++) {
            printf(" %s", regioes[i].cidades[j]);
        }
        printf("\n");
    }
}

/* ======================== DIJKSTRA: COMANDO ROTA ======================== */

// Calcula o menor caminho entre origem e destino usando o algoritmo de Dijkstra
void comando_rota(Grafo *p, const char *nome_origem, const char *nome_destino) {
    int origem = buscar_hash(p->tabela, nome_origem);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_origem);
        return;
    }

    int destino = buscar_hash(p->tabela, nome_destino);
    if (destino == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome_destino);
        return;
    }

    int dist[MAX_CIDADES];
    int visitado[MAX_CIDADES];
    int anterior[MAX_CIDADES];

    for (int i = 0; i < p->qtd_cidades; i++) {
        dist[i] = INF;
        visitado[i] = 0;
        anterior[i] = -1;
    }
    dist[origem] = 0;

    // Dijkstra O(V^2) sem heap
    for (int count = 0; count < p->qtd_cidades; count++) {
        int u = -1;
        int menor_dist = INF;

        for (int i = 0; i < p->qtd_cidades; i++) {
            if (!visitado[i] && dist[i] < menor_dist) {
                menor_dist = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == destino) break;
        visitado[u] = 1;

        for (int v = 0; v < p->qtd_cidades; v++) {
            if (!visitado[v] && p->M[u][v] > 0) {
                if (dist[u] + p->M[u][v] < dist[v]) {
                    dist[v] = dist[u] + p->M[u][v];
                    anterior[v] = u;
                }
            }
        }
    }

    if (dist[destino] == INF) {
        printf("SEM ROTA\n");
        return;
    }

    // Reconstrói o caminho de trás para frente usando o vetor anterior[]
    int caminho[MAX_CIDADES];
    int tam = 0;
    int atual = destino;

    while (atual != -1) {
        caminho[tam++] = atual;
        atual = anterior[atual];
    }

    for (int i = tam - 1; i >= 0; i--) {
        printf("%s", p->nomes[caminho[i]]);
        if (i > 0) printf(" -> ");
    }
    printf(" (%d km)\n", dist[destino]);
}