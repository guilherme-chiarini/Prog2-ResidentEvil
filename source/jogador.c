#include <stdio.h>
#include <stdlib.h>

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

static void definir_feedback(JOGADOR *jogador, const char *texto, float duracao) {
    snprintf(jogador->mensagem_feedback, sizeof(jogador->mensagem_feedback), "%s", texto);
    jogador->timing_mensagem = duracao;
}

void inicializar_jogador(JOGADOR *jogador, POSICAO pos_inicial) {
    jogador->posicao = pos_inicial;
    jogador->posicao_inicial = pos_inicial;
    jogador->posicao_anterior = pos_inicial;

    jogador->vida = 3;
    jogador->pontuacao = 0;
    jogador->pontuacao_entrada = 0;

    jogador->topo = -1;

    jogador->timing_ultimo_passo = 0.25f;

    jogador->mensagem_feedback[0] = '\0';
    jogador->timing_mensagem = 0.0f;
}

void preparar_jogador_nova_fase(JOGADOR *jogador, POSICAO nova_pos_inicial) {
    jogador->posicao = nova_pos_inicial;
    jogador->posicao_inicial = nova_pos_inicial;
    jogador->posicao_anterior = nova_pos_inicial;

    jogador->pontuacao_entrada = jogador->pontuacao;

    jogador->topo = -1;
    jogador->timing_ultimo_passo = 0.25f;
    jogador->mensagem_feedback[0] = '\0';
    jogador->timing_mensagem = 0.0f;
}

bool pilha_vazia(const JOGADOR *jogador) {
    return jogador->topo == -1;
}

bool pilha_cheia(const JOGADOR *jogador) {
    return jogador->topo == CAPACIDADE_PILHA - 1;
}

bool empilhar_kit(JOGADOR *jogador, int id_Kit) {
    if (pilha_cheia(jogador)) {
        return false;
    }

    jogador->topo++;
    jogador->pilha[jogador->topo] = id_Kit;
    return true;
}

int desempilhar_kit(JOGADOR *jogador) {
    if (pilha_vazia(jogador)) {
        return -1;
    }

    int id_Kit = jogador->pilha[jogador->topo];
    jogador->topo--;
    return id_Kit;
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
    jogador->posicao_anterior = jogador->posicao;

    float intervalo = obter_intervalo_movimento(jogador);
    jogador->timing_ultimo_passo += dt;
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
        jogador->timing_ultimo_passo = 0.0f;
    }
}

void interagir_espaco(JOGADOR *jogador, KIT *kits, int total_kits, const ABRIGO *abrigos, int total_abrigos) {
    if (!IsKeyPressed(KEY_SPACE)) {
        return;
    }

    for (int i = 0; i < total_kits; i++) {
        bool mesma_posicao = (kits[i].posicao.linha == jogador->posicao.linha) &&
                             (kits[i].posicao.coluna == jogador->posicao.coluna);

        if (kits[i].estado_kit == KIT_NO_MAPA && mesma_posicao) {
            if (!pilha_cheia(jogador)) {
                empilhar_kit(jogador, kits[i].id);
                kits[i].estado_kit = KIT_TRANSPORTADO;
                definir_feedback(jogador, "Kit coletado!", 1.5f);
            } else {
                definir_feedback(jogador, "Carga cheia! (3/3)", 2.0f);
            }
            return;
        }
    }

    for (int j = 0; j < total_abrigos; j++) {
        bool mesma_posicao = (abrigos[j].posicao.linha == jogador->posicao.linha) &&
                             (abrigos[j].posicao.coluna == jogador->posicao.coluna);

        if (mesma_posicao) {
            if (pilha_vazia(jogador)) {
                definir_feedback(jogador, "Carga vazia!", 2.0f);
                return;
            }

            int id_topo = jogador->pilha[jogador->topo];
            int idx_kit = buscar_indice_kit(kits, total_kits, id_topo);

            if (idx_kit != -1 && kits[idx_kit].tipo == abrigos[j].tipo_aceito) {
                desempilhar_kit(jogador);
                kits[idx_kit].estado_kit = KIT_ENTREGUE;
                jogador->pontuacao += 100;
                definir_feedback(jogador, "Kit entregue! +100 pts", 1.5f);
            } else {
                definir_feedback(jogador, "Abrigo incompativel com o kit do topo!", 2.0f);
            }
            return;
        }
    }
}

void aplicar_colisao_zumbi(JOGADOR *jogador, KIT *kits, int total_kits) {
    jogador->vida--;
    jogador->pontuacao -= 50;
    if (jogador->pontuacao < 0) {
        jogador->pontuacao = 0;
    }

    if (jogador->vida > 0) {
        jogador->posicao = jogador->posicao_inicial;
        jogador->posicao_anterior = jogador->posicao_inicial;
        jogador->topo = -1;
        jogador->timing_ultimo_passo = 0.25f;
        devolver_kits_transportados(kits, total_kits);
        definir_feedback(jogador, "Atingido por zumbi! -1 vida, -50 pts", 2.0f);
    }
}

void reiniciar_jogador_por_tempo(JOGADOR *jogador, KIT *kits, int total_kits) {
    jogador->vida--;

    if (jogador->vida > 0) {
        jogador->posicao = jogador->posicao_inicial;
        jogador->posicao_anterior = jogador->posicao_inicial;
        jogador->pontuacao = jogador->pontuacao_entrada;
        jogador->topo = -1;
        jogador->timing_ultimo_passo = 0.25f;
        resetar_todos_kits(kits, total_kits);
        definir_feedback(jogador, "Tempo esgotado! Fase reiniciada.", 2.0f);
    }
}

static char obter_letra_tipo_kit(TIPO_KIT tipo) {
    switch (tipo) {
        case KIT_TIPO_A: return 'A';
        case KIT_TIPO_B: return 'B';
        case KIT_TIPO_C: return 'C';
        default: return '?';
    }
}

void atualizar_feedback_jogador(JOGADOR *jogador, float dt) {
    if (jogador->timing_mensagem > 0.0f) {
        jogador->timing_mensagem -= dt;
        if (jogador->timing_mensagem <= 0.0f) {
            jogador->timing_mensagem = 0.0f;
            jogador->mensagem_feedback[0] = '\0';
        }
    }
}

void desenhar_hud_entregas(const JOGADOR *jogador, const KIT *kits, int total_kits, int fase, float tempo_restante, bool portoes_abertos) {
    int tempo_segundos = (int)ceilf(tempo_restante);
    if (tempo_segundos < 0) {
        tempo_segundos = 0;
    }
    int minutos = tempo_segundos / 60;
    int segundos = tempo_segundos % 60;
    int pendentes = contar_kits_pendentes(kits, total_kits);

    DrawRectangle(0, 800, 1600, 80, DARKGRAY);

    char linha1[160];
    snprintf(linha1, sizeof(linha1),
             "VIDAS %d   PONTOS %06d   FASE %d   TEMPO %02d:%02d   KITS PENDENTES %d",
             jogador->vida, jogador->pontuacao, fase, minutos, segundos, pendentes);
    DrawText(linha1, 20, 810, 22, RAYWHITE);

    char texto_carga[128];
    if (pilha_vazia(jogador)) {
        snprintf(texto_carga, sizeof(texto_carga), "CARGA: vazia (0/3)");
    } else {
        int qtd = jogador->topo + 1;
        int pos = snprintf(texto_carga, sizeof(texto_carga), "CARGA (%d/3): ", qtd);
        for (int i = 0; i <= jogador->topo; i++) {
            int idx = buscar_indice_kit(kits, total_kits, jogador->pilha[i]);
            char letra = (idx != -1) ? obter_letra_tipo_kit(kits[idx].tipo) : '?';
            if (i == jogador->topo) {
                pos += snprintf(texto_carga + pos, sizeof(texto_carga) - pos, "[%c (TOPO)]", letra);
            } else {
                pos += snprintf(texto_carga + pos, sizeof(texto_carga) - pos, "[%c] -> ", letra);
            }
        }
    }

    char linha2[256];
    snprintf(linha2, sizeof(linha2), "%s   PORTOES: %s   TAB: menu   ESPACO: coletar / entregar",
             texto_carga, portoes_abertos ? "abertos" : "fechados");
    DrawText(linha2, 20, 850, 20, LIGHTGRAY);

    if (jogador->timing_mensagem > 0.0f && jogador->mensagem_feedback[0] != '\0') {
        int largura_msg = MeasureText(jogador->mensagem_feedback, 20);
        DrawText(jogador->mensagem_feedback, 1580 - largura_msg, 850, 20, YELLOW);
    }
}
