#ifndef JOGO_H
#define JOGO_H

#include "eventos.h"
#include "jogador.h"
#include "kits.h"
#include "mapa.h"
#include "zumbis.h"

typedef struct JOGO {
  MAPA mapa;
  JOGADOR jogador;

  // Kits
  KIT *kits;
  int quantidadeKits;

  // Abrigos
  ABRIGO *abrigos;
  int quantidadeAbrigos;

  // Zumbis
  ZUMBI *zumbis;
  int quantidadeZumbis;

  // Portoes
  PORTAO *portoes;
  int quantidadePortoes;

  int fase;
  float tempoRestante;
} JOGO;

// Inicializando funções aqui para que outros arquivos que utilizem essas funcoes saibam sua assinatura
bool carregarMapa(const char *caminhoArquivo, JOGO *jogo);

void liberarDadosMapa(JOGO *jogo);

#endif
