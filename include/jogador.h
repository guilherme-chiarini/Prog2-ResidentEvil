#ifndef JOGADOR_H
#define JOGADOR_H

#include <stdbool.h>
#include "tipos.h"

#define CAPACIDADE_PILHA 3

typedef int TIPOCHAVE;

typedef struct {
    TIPOCHAVE chave;
} REGISTRO;

typedef struct {
    REGISTRO mochila[CAPACIDADE_PILHA];
    int topo;
} PILHA;

typedef struct {
    POSICAO posicao;
    POSICAO posicaoInicial;
    POSICAO posicaoAnterior;

    PERSONAGEM personagem;

    int vida;
    int pontuacao;
    int pontuacao_entrada;

    PILHA pilha;

    double timing_ultimo_passo;

    char mensagem_feedback[64];
    double timing_mensagem;
} JOGADOR;

void inicializar_jogador(JOGADOR *jogador, POSICAO pos_inicial);
float obter_intervalo_movimento(const JOGADOR *jogador);
void atualizar_movimento_jogador(JOGADOR *jogador, char **mapa, bool portoes_abertos, float dt);

#endif
