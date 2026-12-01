#ifndef MAPA_H
#define MAPA_H

#include "tipos.h"

typedef struct {
    char **terreno;
    
    int linhas;
    int colunas;

    POSICAO posicaoInicial;
    POSICAO posicaoSaida;

    bool temSaida;
} MAPA;

#endif