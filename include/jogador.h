#ifndef JOGADOR_H
#define JOGADOR_H

#include <stdbool.h>
#include "tipos.h"

#define CAPACIDADE_PILHA 3

typedef struct {
    POSICAO posicao;
    POSICAO posicaoInicial;
    POSICAO posicaoAnterior;

    int vida;
    int pontuacao;
    int pontuacao_entrada;

    int pilha[CAPACIDADE_PILHA];
    int topo;

    double timing_ultimo_passo;

    char mensagem_feedback[64];
    double timing_mensagem;
} JOGADOR;

void inicializar_jogador(JOGADOR *jogador, POSICAO pos_inicial);
float obter_intervalo_movimento(const JOGADOR *jogador);
void atualizar_movimento_jogador(JOGADOR *jogador, char **mapa, int linhas, int colunas, bool portoes_abertos, float dt);

#endif
