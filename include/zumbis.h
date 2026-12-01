#ifndef ZUMBIS_H
#define ZUMBIS_H

#include "tipos.h"

typedef struct {
    POSICAO posicao;
    POSICAO posicaoInicial;
    POSICAO posicaoAnterior;

    DIRECAO direcao;

    float tempoMovimento;
    float intervaloMovimento;
} ZUMBI;

#endif