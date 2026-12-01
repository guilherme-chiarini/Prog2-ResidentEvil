#include "kits.h"

int buscar_indice_kit(const KIT *kits, int total_kits, int id_kit) {
    for (int i = 0; i < total_kits; i++) {
        if (kits[i].id == id_kit) {
            return i;
        }
    }
    return -1;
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

void devolver_kits_transportados(KIT *kits, int total_kits) {
    for (int i = 0; i < total_kits; i++) {
        if (kits[i].estadoKit == KIT_TRANSPORTADO) {
            kits[i].estadoKit = KIT_NO_MAPA;
            kits[i].posicao = kits[i].posicao_original;
        }
    }
}

void resetar_todos_kits(KIT *kits, int total_kits) {
    for (int i = 0; i < total_kits; i++) {
        kits[i].estadoKit = KIT_NO_MAPA;
        kits[i].posicao = kits[i].posicao_original;
    }
}