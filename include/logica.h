#ifndef LOGICA_H
#define LOGICA_H

#include "jogo.h"

void iniciarCronometro(JOGO *jogo, double limite);
bool atualizarCronometro(JOGO *jogo, float delta, bool simulacaoAtiva);
int obterTempoExibido(const JOGO *jogo);

bool mesmaPosicao(POSICAO a, POSICAO b);
bool detectarContato(JOGO *jogo);
bool resolverColisao(JOGO *jogo);

void iniciarZumbi(ZUMBI *zumbi, MAPA *mapa, PORTAO portoes[], int quantidadePortoes);
void atualizarZumbis(JOGO *jogo, float delta, bool simulacaoAtiva);

void iniciarPortoes(JOGO *jogo);
void atualizarPortoes(JOGO *jogo, float delta, bool simulacaoAtiva);
bool podeEntrarPortao(JOGO *jogo, POSICAO posicao);

void iniciarPartida(JOGADOR *jogador);
void registrarEntrega(JOGADOR *jogador);
bool registrarColisao(JOGADOR *jogador);
void registrarEntradaFase(JOGO *jogo);
void penalizarTempo(JOGO *jogo);

bool reiniciarFasePorTempo(JOGO *jogo);

#endif