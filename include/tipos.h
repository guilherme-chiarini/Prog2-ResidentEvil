#include <stdbool.h>

#ifndef TIPOS_H
#define TIPOS_H

#define LIN 20
#define COL 40

typedef struct {
    int linha;
    int coluna;
} POSICAO;

typedef struct {
    POSICAO posicaoAtual;
    POSICAO posicaoAnterior;
} MOVIMENTO;

typedef enum {
    CIMA,       // CIMA = 0 
    BAIXO,      // BAIXO = 1
    ESQUERDA,   // ESQUERDA = 2
    DIREITA     // DIREITA = 3
} DIRECAO;

#endif