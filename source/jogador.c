#include "jogador.h"
#include "raylib.h"

static bool celula_transitavel(char **mapa, int linhas, int colunas, int linha, int coluna, bool portoes_abertos) {
    if (linha < 0 || linha >= linhas || coluna < 0 || coluna >= colunas) {
        return false;
    }

    char celula = mapa[linha][coluna];

    if (celula == '#') {
        return false;
    }

    if (celula == 'D' && !portoes_abertos) {
        return false;
    }

    return true;
}

void inicializar_jogador(JOGADOR *jogador, POSICAO pos_inicial) {
    jogador->posicao = pos_inicial;
    jogador->posicaoInicial = pos_inicial;
    jogador->posicaoAnterior = pos_inicial;

    jogador->vida = 3;
    jogador->pontuacao = 0;
    jogador->pontuacao_entrada = 0;

    jogador->topo = -1;
    jogador->timing_ultimo_passo = 0.25;

    jogador->mensagem_feedback[0] = '\0';
    jogador->timing_mensagem = 0.0;
}

float obter_intervalo_movimento(const JOGADOR *jogador) {
    int qtd_kits = jogador->topo + 1;

    switch (qtd_kits) {
        case 0:  return 0.25f;
        case 1:  return 1.0f / 3.0f;
        case 2:  return 0.5f;
        case 3:  return 1.0f;
        default: return 0.25f;
    }
}

void atualizar_movimento_jogador(JOGADOR *jogador, char **mapa, int linhas, int colunas, bool portoes_abertos, float dt) {
    jogador->posicaoAnterior = jogador->posicao;

    double intervalo = (double)obter_intervalo_movimento(jogador);
    jogador->timing_ultimo_passo += (double)dt;
    if (jogador->timing_ultimo_passo > intervalo) {
        jogador->timing_ultimo_passo = intervalo;
    }

    if (jogador->timing_ultimo_passo < intervalo) {
        return;
    }

    int d_linha = 0;
    int d_coluna = 0;

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
        d_linha = -1;
    } else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
        d_linha = 1;
    } else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
        d_coluna = -1;
    } else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
        d_coluna = 1;
    }

    if (d_linha == 0 && d_coluna == 0) {
        return;
    }

    int nova_linha = jogador->posicao.linha + d_linha;
    int nova_coluna = jogador->posicao.coluna + d_coluna;

    if (celula_transitavel(mapa, linhas, colunas, nova_linha, nova_coluna, portoes_abertos)) {
        jogador->posicao.linha = nova_linha;
        jogador->posicao.coluna = nova_coluna;
        jogador->timing_ultimo_passo = 0.0;
    }
}
