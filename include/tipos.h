#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>

#define LIN 20
#define COL 40

typedef struct {
    int linha;
    int coluna;
} POSICAO;

typedef enum {
    CIMA,       // CIMA = 0 
    BAIXO,      // BAIXO = 1
    ESQUERDA,   // ESQUERDA = 2
    DIREITA     // DIREITA = 3
} DIRECAO;

#endif