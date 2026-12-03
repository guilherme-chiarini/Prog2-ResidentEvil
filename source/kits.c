#include <stdio.h>
#include "kits.h"
#include "raylib.h"

static void definir_feedback(JOGADOR *jogador, const char *texto, double duracao) {
    snprintf(jogador->mensagem_feedback, sizeof(jogador->mensagem_feedback), "%s", texto);
    jogador->timing_mensagem = duracao;
}

char obter_letra_tipo_kit(TIPO_KIT tipo) {
    switch (tipo) {
        case KIT_TIPO_A: return 'A';
        case KIT_TIPO_B: return 'B';
        case KIT_TIPO_C: return 'C';
        default: return '?';
    }
}

int buscar_indice_kit(const KIT *kits, int total_kits, int id_kit) {
    for (int i = 0; i < total_kits; i++) {
        if (kits[i].id == id_kit) {
            return i;
        }
    }
    return -1;
}

bool pilha_vazia(const JOGADOR *jogador) {
    return jogador->pilha.topo == -1;
}

bool pilha_cheia(const JOGADOR *jogador) {
    return jogador->pilha.topo == CAPACIDADE_PILHA - 1;
}

bool empilhar_kit(JOGADOR *jogador, int id_kit) {
    if (pilha_cheia(jogador)) return false;

    jogador->pilha.topo++;
    jogador->pilha.mochila[jogador->pilha.topo].chave = id_kit;
    return true;
}

int desempilhar_kit(JOGADOR *jogador) {
    if (pilha_vazia(jogador)) return -1;

    int id_kit = jogador->pilha.mochila[jogador->pilha.topo].chave;
    jogador->pilha.topo--;
    return id_kit;
}

int obter_id_kit_topo(const JOGADOR *jogador) {
    if (pilha_vazia(jogador)) {
        return -1;
    }
    return jogador->pilha.mochila[jogador->pilha.topo].chave;
}

void interagir_espaco(JOGADOR *jogador, KIT *kits, int total_kits, const ABRIGO *abrigos, int total_abrigos) {
    if (!IsKeyPressed(KEY_SPACE)) {
        return;
    }

    for (int i = 0; i < total_kits; i++) {
        bool mesma_posicao = (kits[i].posicao.linha == jogador->posicao.linha) &&
                             (kits[i].posicao.coluna == jogador->posicao.coluna);

        if (kits[i].estadoKit == KIT_NO_MAPA && mesma_posicao) {
            if (!pilha_cheia(jogador)) {
                empilhar_kit(jogador, kits[i].id);
                kits[i].estadoKit = KIT_TRANSPORTADO;
                definir_feedback(jogador, "Kit coletado!", 1.5);
            } else {
                definir_feedback(jogador, "Carga cheia! (3/3)", 2.0);
            }
            return;
        }
    }

    for (int j = 0; j < total_abrigos; j++) {
        bool mesma_posicao = (abrigos[j].posicao.linha == jogador->posicao.linha) &&
                             (abrigos[j].posicao.coluna == jogador->posicao.coluna);

        if (mesma_posicao) {
            if (pilha_vazia(jogador)) {
                definir_feedback(jogador, "Carga vazia!", 2.0);
                return;
            }

            int id_topo = obter_id_kit_topo(jogador);
            int idx_kit = buscar_indice_kit(kits, total_kits, id_topo);

            if (idx_kit != -1 && kits[idx_kit].tipo == abrigos[j].tipoAceito) {
                desempilhar_kit(jogador);
                kits[idx_kit].estadoKit = KIT_ENTREGUE;
                jogador->pontuacao += 100;
                definir_feedback(jogador, "Kit entregue! +100 pts", 1.5);
            } else {
                definir_feedback(jogador, "Abrigo incompativel com o kit do topo!", 2.0);
            }
            return;
        }
    }
}

int contar_kits_pendentes(const KIT *kits, int total_kits) {
    int pendentes = 0;
    for (int i = 0; i < total_kits; i++) {
        if (kits[i].estadoKit != KIT_ENTREGUE) {
            pendentes++;
        }
    }
    return pendentes;
}

bool saida_liberada(const KIT *kits, int total_kits) {
    return contar_kits_pendentes(kits, total_kits) == 0;
}

void atualizar_feedback_kits(JOGADOR *jogador, float dt) {
    if (jogador->timing_mensagem > 0.0) {
        jogador->timing_mensagem -= (double)dt;
        if (jogador->timing_mensagem <= 0.0) {
            jogador->timing_mensagem = 0.0;
            jogador->mensagem_feedback[0] = '\0';
        }
    }
}

void resetar_todos_os_kits(KIT *kits, int total_kits) {
    for (int i = 0; i < total_kits; i++) {
        kits[i].estadoKit = KIT_NO_MAPA;
        kits[i].posicao = kits[i].posicao_original;
    }
}

/*void desenhar_carga_hud(const JOGADOR *jogador, const KIT *kits, int total_kits) {
    char texto_carga[128];

    if (pilha_vazia(jogador)) {
        snprintf(texto_carga, sizeof(texto_carga), "CARGA: vazia (0/3)");
    } else {
        int qtd = jogador->pilha.topo + 1;
        int pos = snprintf(texto_carga, sizeof(texto_carga), "CARGA (%d/3): ", qtd);
        for (int i = 0; i <= jogador->pilha.topo; i++) {
            int idx = buscar_indice_kit(kits, total_kits, jogador->pilha.mochila[i].chave);
            char letra = (idx != -1) ? obter_letra_tipo_kit(kits[idx].tipo) : '?';
            if (i == jogador->pilha.topo) {
                pos += snprintf(texto_carga + pos, sizeof(texto_carga) - pos, "[%c (TOPO)]", letra);
            } else {
                pos += snprintf(texto_carga + pos, sizeof(texto_carga) - pos, "[%c] -> ", letra);
            }
        }
    }

    DrawText(texto_carga, 20, 850, 20, LIGHTGRAY);

    if (jogador->timing_mensagem > 0.0 && jogador->mensagem_feedback[0] != '\0') {
        int largura_msg = MeasureText(jogador->mensagem_feedback, 20);
        DrawText(jogador->mensagem_feedback, 1580 - largura_msg, 850, 20, YELLOW);
    }
} 
*/
