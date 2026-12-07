#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

// Aloca a tabela hash e inicializa todas as M posições do vetor com NULL
Hash* criar_hash(int M) {
    Hash *p = (Hash*) malloc(sizeof(Hash));
    p->vetor = (No**) malloc(M * sizeof(No*));
    for (int i = 0; i < M; i++)
        p->vetor[i] = NULL;
    p->M = M;
    return p;
}

// Função de espalhamento DJB2: converte uma string em um inteiro sem sinal
unsigned int djb2(const char *s) {
    unsigned int h = 5381;
    while (*s)
        h = h * 33 + (unsigned char)*s++;
    return h;
}

// Calcula o índice da chave dentro do intervalo [0, M-1]
int posicao_hash(const char *chave, int M) {
    return djb2(chave) % M;
}

// Libera todos os nós das listas encadeadas, o vetor e a própria struct Hash
void destruir_hash(Hash **p) {
    if (p == NULL || *p == NULL) return;

    for (int i = 0; i < (*p)->M; i++) {
        No *atual = (*p)->vetor[i];
        while (atual != NULL) {
            No *prox = atual->prox;
            free(atual);
            atual = prox;
        }
    }

    free((*p)->vetor);
    free(*p);
    *p = NULL;
}

// Busca uma chave na tabela; retorna o dado associado ou -1 se não existir
int buscar_hash(Hash *p, const char *chave) {
    int n = posicao_hash(chave, p->M);
    No *atual = p->vetor[n];

    while (atual != NULL) {
        if (strcmp(atual->chave, chave) == 0)
            return atual->dado; 
        atual = atual->prox;
    }
    return -1;
}

// Insere um novo nó no início da lista da posição calculada; evita duplicatas
int inserir_hash(Hash *p, const char *chave, int dado) {
    //Impede cidades duplicadas
    if (buscar_hash(p, chave) != -1)
        return 0;

    int n = posicao_hash(chave, p->M);
    No *novo = (No*) malloc(sizeof(No));
    strcpy(novo->chave, chave);
    novo->dado = dado;
    novo->prox = p->vetor[n];
    p->vetor[n] = novo;
    return 1;
}



/*void debug_imprimir_hash(Hash *p) {
    printf("=== ESTADO DA TABELA HASH (M = %d) ===\n", p->M);
    for (int i = 0; i < p->M; i++) {
        if (p->vetor[i] != NULL) {
            printf("[%02d] -> ", i);
            No *atual = p->vetor[i];
            while (atual != NULL) {
                printf("(%s | idx:%d) -> ", atual->chave, atual->dado);
                atual = atual->prox;
            }
            printf("NULL\n");
        }
    }
    printf("===FIM DA TABELA HASH ===");
}*/

