#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

int main(void) {
    // Cria o grafo com capacidade máxima para MAX_CIDADES
    Grafo *g = criar_grafo(MAX_CIDADES);
    char linha[256];
    char cmd[20];
    char a[MAX_NOME + 1], b[MAX_NOME + 1];
    int km;

    // Loop principal: lê uma linha por vez da entrada padrão até encontrar FIM ou EOF
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        // Se a linha não contém '\n' e não chegou ao EOF, excedeu o buffer
        if (strchr(linha, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("ERRO: linha muito longa\n");
            continue;
        }

        // Ignora linhas vazias ou apenas com espaços
        if (sscanf(linha, "%19s", cmd) != 1) {
            continue;
        }

        if (strcmp(cmd, "FIM") == 0) {
            break;
        } else if (strcmp(cmd, "CIDADE") == 0) {
            // Cadastra uma nova cidade no grafo
            if (sscanf(linha, "%*s %51s", a) != 1) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            int res = cadastrar_cidade(g, a);
            if (res == -1) {
                printf("ERRO: cidade %s ja cadastrada\n", a);
            } else if (res == -2) {
                printf("ERRO: limite maximo de cidades atingido\n");
            }
        } else if (strcmp(cmd, "ESTRADA") == 0) {
            // Insere uma estrada bidirecional entre duas cidades
            if (sscanf(linha, "%*s %51s %51s %d", a, b, &km) != 3) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME || strlen(b) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            inserir_estrada(g, a, b, km);
        } else if (strcmp(cmd, "HASH") == 0) {
            // Consulta a posição da cidade na tabela hash
            if (sscanf(linha, "%*s %51s", a) != 1) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            printf("> HASH %s\n", a);
            comando_hash(g, a);
        } else if (strcmp(cmd, "VIZINHOS") == 0) {
            // Lista os vizinhos diretos de uma cidade em ordem alfabética
            if (sscanf(linha, "%*s %51s", a) != 1) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            printf("> VIZINHOS %s\n", a);
            comando_vizinhos(g, a);
        } else if (strcmp(cmd, "ROTA") == 0) {
            // Calcula e exibe o menor caminho entre duas cidades (Dijkstra)
            if (sscanf(linha, "%*s %51s %51s", a, b) != 2) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME || strlen(b) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            printf("> ROTA %s %s\n", a, b);
            comando_rota(g, a, b);
        } else if (strcmp(cmd, "ALCANCE") == 0) {
            // Lista todas as cidades alcançáveis a partir da origem (BFS)
            if (sscanf(linha, "%*s %51s", a) != 1) {
                printf("ERRO: formato de comando invalido\n");
                continue;
            }
            if (strlen(a) >= MAX_NOME) {
                printf("ERRO: nome de cidade muito longo\n");
                continue;
            }
            printf("> ALCANCE %s\n", a);
            comando_alcance(g, a);
        } else if (strcmp(cmd, "REGIOES") == 0) {
            // Lista os componentes conexos do grafo (DFS)
            printf("> REGIOES\n");
            comando_regioes(g);
        } else {
            printf("ERRO: comando desconhecido\n");
        }
    }
    //debug_imprimir_hash(g->tabela);
    // Libera toda a memória alocada antes de encerrar
    destruir_grafo(&g);
    return 0;
}