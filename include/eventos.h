#ifndef EVENTOS_H
#define EVENTOS_H

#include "tipos.h"

typedef struct {
  POSICAO posicao;
  
  // false = ABERTO
  // true = FECHADO
  bool estadoPortao;

  // Informacoes temporais para alternar entre os estados
  float tempoEstado;
  float duracaoEstado;
  
} PORTAO;

#endif