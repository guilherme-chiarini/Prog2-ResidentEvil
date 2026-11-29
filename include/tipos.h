#ifndef TIPOS_H
#define TIPOS_H

#define LIN 20
#define COL 40

typedef enum {
    FALSE, // FALSE = 0
    TRUE    // TRUE = 1
} BOOLEANO;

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