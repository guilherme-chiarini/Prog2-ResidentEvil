#include "jogo.h"
#include "logica.h"

#include <math.h>

void iniciarPortoes(JOGO *jogo) {
    for (int i = 0; i < jogo->quantidadePortoes; i++) {
        jogo->portoes[i].estadoPortao = false;
        jogo->portoes[i].tempoEstado = 0;
        jogo->portoes[i].duracaoEstado = 4.0f;
    }
}

void atualizarPortoes(JOGO *jogo, float delta, bool simulacaoAtiva) {
    if (!simulacaoAtiva)
        return;

    for (int i = 0; i < jogo->quantidadePortoes; i++) {
        PORTAO *portao = &jogo->portoes[i];

        portao->tempoEstado += delta;

        while (portao->tempoEstado >= portao->duracaoEstado) {
            portao->tempoEstado -= portao->duracaoEstado;

            if (portao->estadoPortao == false)
                portao->estadoPortao = true;
            else
                portao->estadoPortao = false;
        }
    }
}

bool podeEntrarPortao(JOGO *jogo, POSICAO posicao) {
    for (int i = 0; i < jogo->quantidadePortoes; i++) {
        if (mesmaPosicao(jogo->portoes[i].posicao, posicao))
            return jogo->portoes[i].estadoPortao == false;
    }

    return true;
}


void iniciarCronometro(JOGO *jogo, double limite) {
    jogo->tempoRestante = limite;
}

bool atualizarCronometro(JOGO *jogo, float delta, bool simulacaoAtiva) {
    if (!simulacaoAtiva)
        return false;

    if (jogo->tempoRestante <= 0)
        return false;

    jogo->tempoRestante -= delta;

    if (jogo->tempoRestante <= 0) {
        jogo->tempoRestante = 0;
        return true;
    }

    return false;
}

int obterTempoExibido(const JOGO *jogo) {
    return (int)ceil(jogo->tempoRestante);
}