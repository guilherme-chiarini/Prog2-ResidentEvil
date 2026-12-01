#ifndef JOGADOR_H
#define JOGADOR_H

#include "tipos.h"
#include "kits.h"

#define CAPACIDADE_PILHA 3

typedef struct {

    // MOVIMENTO movimento;
    POSICAO posicao;
    POSICAO posicao_inicial;
    POSICAO posicao_anterior;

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
void preparar_jogador_nova_fase(JOGADOR *jogador, POSICAO nova_pos_inicial);
bool pilha_vazia(const JOGADOR *jogador);
bool pilha_cheia(const JOGADOR *jogador);
bool empilhar_kit(JOGADOR *jogador, int id_kit);
int desempilhar_kit(JOGADOR *jogador);

float obter_intervalo_movimento(const JOGADOR *jogador);
void atualizar_movimento_jogador(JOGADOR *jogador, char **mapa, int linhas, int colunas, bool portoes_abertos, float dt);
void interagir_espaco(JOGADOR *jogador, KIT *kits, int total_kits, const ABRIGO *abrigos, int total_abrigos);

void aplicar_colisao_zumbi(JOGADOR *jogador, KIT *kits, int total_kits);
void reiniciar_jogador_por_tempo(JOGADOR *jogador, KIT *kits, int total_kits);

void atualizar_feedback_jogador(JOGADOR *jogador, float dt);
void desenhar_HUD_entregas(const JOGADOR *jogador, const KIT *kits, int total_kits, int fase, float tempo_restante, bool portoes_abertos);

#endif
