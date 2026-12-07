#ifndef HASH_H
#define HASH_H

#define TAM_HASH 53 // 53 por ser o primeiro número primo maior que 50
#define MAX_NOME 51

typedef struct No {
    char chave[MAX_NOME]; //Nome da Cidade
    int dado; //Indice no grafo
    struct No *prox; //Aponta para o próximo nó na mesma posição da tabela hash
                    //caso duas cidades diferentes caiam no mesmo índice
} No;

typedef struct {
    No **vetor; //Vetor de ponteiros
    int M; //Tamanho do vetor
} Hash;

//Transforma um texto em inteiro sem sinal
unsigned int djb2(const char *s); 

// Calcula a posição (índice) da chave na tabela hash de tamanho M
int posicao_hash(const char *chave, int M);

// Aloca e inicializa uma tabela hash com M posições (listas vazias)
Hash* criar_hash(int M);

// Libera toda a memória da tabela hash, incluindo os nós encadeados, e zera o ponteiro
void destruir_hash(Hash **p);

// Insere um par (chave, dado) na tabela hash; retorna 1 se inseriu ou 0 se a chave já existir
int inserir_hash(Hash *p, const char *chave, int dado);

// Busca uma chave na tabela hash; retorna o dado associado ou -1 se não encontrar
int buscar_hash(Hash *p, const char *chave);

//void debug_imprimir_hash(Hash *p);

#endif

