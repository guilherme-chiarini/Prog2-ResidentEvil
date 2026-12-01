
#ifndef CRONOMETRO_H
#define CRONOMETRO_H
#define LINHAS 20
#define COLUNAS 40

#include <stdbool.h>
#include "raylib.h"

//vou por todos os negocios aqui

typedef struct {
    double tempoRestante;
    bool encerrado;
} Cronometro;

void iniciarCronometro(Cronometro *c, double limite);

bool atualizarCronometro(
    Cronometro *c,
    float delta,
    bool simulacaoAtiva
);

int obterTempoExibido(Cronometro *c);


//posicao

typedef struct {
    int linha;
    int coluna;
} Posicao;

typedef struct {
    Posicao anterior;
    Posicao atual;
} Movimento;

bool mesmaPosicao(Posicao a, Posicao b);

bool detectarContato(
    Movimento jogador,
    Movimento zumbis[],
    int quantidade
);

void reposicionarJogador(
    Movimento *jogador,
    Posicao posicaoInicial
);

bool resolverColisao(
    Movimento *jogador,
    Movimento zumbis[],
    int quantidade,
    Posicao posicaoInicial
);


//zumbi 

typedef enum {
    CIMA,
    BAIXO,
    ESQUERDA,
    DIREITA
} Direcao;

typedef struct {
    Movimento movimento;
    Direcao direcao;
    float tempoAcumulado;
} Zumbi;

void atualizarZumbi(Zumbi *zumbi, char mapa[LINHAS][COLUNAS]);
void iniciarZumbi(Zumbi *zumbi, Posicao inicial, char mapa[LINHAS][COLUNAS]);

typedef struct {
    bool abertos;
    float tempoAcumulado;
} Portoes;

void iniciarPortoes(Portoes *portoes);
void atualizarPortoes(Portoes *portoes, bool simulacaoAtiva);
bool podeEntrarPortao(Portoes *portoes);

typedef struct {
    int vidas;
    int pontuacao;
    int pontuacaoEntradaFase;
} EstadoPartida;

void iniciarPartida(EstadoPartida *estado);
void registrarEntrega(EstadoPartida *estado);
bool registrarColisao(EstadoPartida *estado);
void registrarEntradaFase(EstadoPartida *estado);
void penalizarTempo(EstadoPartida *estado);

#endif