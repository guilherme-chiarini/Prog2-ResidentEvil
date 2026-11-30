#ifndef ZUMBIS_H
#define ZUMBIS_H

#include "tipos.h"

typedef struct {
    MOVIMENTO movimento;
    POSICAO posicaoInicial;

    float tempoMovimento;
    float intervaloMovimento;
} ZUMBI;

void atualizarZumbi(ZUMBI *zumbi, char mapa[LIN][COL]);
void iniciarZumbi(ZUMBI *zumbi, POSICAO inicial, char mapa[LIN][COL]);

#endif