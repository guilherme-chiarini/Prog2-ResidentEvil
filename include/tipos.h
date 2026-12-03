#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>

#define LIN 20
#define COL 40

typedef struct {
    int linha;
    int coluna;
} POSICAO;

typedef enum{
    CIMA,
    BAIXO,
    ESQUERDA,
    DIREITA
} DIRECAO;

#endif
