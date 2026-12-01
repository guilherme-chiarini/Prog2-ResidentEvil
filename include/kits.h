#ifndef KITS_H
#define KITS_H

#include "tipos.h"

typedef enum {
    KIT_TIPO_A,
    KIT_TIPO_B,
    KIT_TIPO_C
} TIPO_KIT;

typedef enum{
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

int buscar_indice_kit(KIT *kits, int total_kits, int id_kit);
int contar_kits_pendentes(KIT *kits, int total_kits);
void devolver_kits_transportados(KIT *kits, int total_kits);
void resetar_todos_os_kits(KIT *kits, int total_kits);

#endif