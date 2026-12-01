
#include "logica.h"

void iniciarPortoes(Portoes *portoes) {
    portoes->abertos = true;
    portoes->tempoAcumulado = 0.0f;
}

void atualizarPortoes(Portoes *portoes, bool simulacaoAtiva) {
    if (!simulacaoAtiva)
        return;

    portoes->tempoAcumulado += GetFrameTime();

    while (portoes->tempoAcumulado >= 4.0f) {
        portoes->tempoAcumulado -= 4.0f;
        portoes->abertos = !portoes->abertos;
    }
}

bool podeEntrarPortao(Portoes *portoes) {
    return portoes->abertos;
}