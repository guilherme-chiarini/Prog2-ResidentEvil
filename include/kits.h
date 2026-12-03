#ifndef KITS_H
#define KITS_H

#include <stdbool.h>
#include "tipos.h"
#include "jogador.h"

typedef enum {
    KIT_TIPO_A,
    KIT_TIPO_B,
    KIT_TIPO_C
} TIPO_KIT;

typedef enum {
    KIT_NO_MAPA,
    KIT_TRANSPORTADO,
    KIT_ENTREGUE
} ESTADO_KIT;

typedef struct {
    int id;
    POSICAO posicao;
    POSICAO posicao_original;
    TIPO_KIT tipo;
    ESTADO_KIT estadoKit;
} KIT;

typedef struct {
    POSICAO posicao;
    TIPO_KIT tipoAceito;
} ABRIGO;

char obter_letra_tipo_kit(TIPO_KIT tipo);
int buscar_indice_kit(const KIT *kits, int total_kits, int id_kit);

bool pilha_vazia(const JOGADOR *jogador);
bool pilha_cheia(const JOGADOR *jogador);
bool empilhar_kit(JOGADOR *jogador, int id_kit);
int desempilhar_kit(JOGADOR *jogador);
int obter_id_kit_topo(const JOGADOR *jogador);

void interagir_espaco(JOGADOR *jogador, KIT *kits, int total_kits, const ABRIGO *abrigos, int total_abrigos);
int contar_kits_pendentes(const KIT *kits, int total_kits);
bool saida_liberada(const KIT *kits, int total_kits);
void resetar_todos_os_kits(KIT *kits, int total_kits);

void atualizar_feedback_kits(JOGADOR *jogador, float dt);
//void desenhar_carga_hud(const JOGADOR *jogador, const KIT *kits, int total_kits);

#endif
