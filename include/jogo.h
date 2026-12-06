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
  float tempoInicial;
  float tempoRestante;

  bool partidaEncerrada;
  bool vitoria;
} JOGO;

bool carregarMapa(const char *caminhoArquivo, JOGO *jogo);
void liberarDadosMapa(JOGO *jogo);

bool inicializarJogo(JOGO *jogo, const char *caminhoMapa);
void atualizarJogo(JOGO *jogo, float delta, bool simulacaoAtiva);
void liberarJogo(JOGO *jogo);

void registrarEntradaFase(JOGO *jogo);

#endif