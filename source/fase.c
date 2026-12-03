#include "logica.h"

void iniciarPartida(JOGADOR *jogador) {
    jogador->vida = 3;
    jogador->pontuacao = 0;
    jogador->pilha.topo = -1;
    jogador->pontuacao_entrada = 0;
}

void registrarEntradaFase(JOGO *jogo) {
    jogo->jogador.pontuacao_entrada = jogo->jogador.pontuacao;
}

void penalizarTempo(JOGO *jogo) {
    jogo->jogador.pontuacao = jogo->jogador.pontuacao_entrada;
}

void registrarEntrega(JOGADOR *jogador) {
    jogador->pontuacao += 100;
}

bool reiniciarFasePorTempo(JOGO *jogo) {
    jogo->jogador.vida--;

    if (jogo->jogador.vida <= 0)
        return false;

    penalizarTempo(jogo);

    jogo->jogador.posicao = jogo->jogador.posicaoInicial;
    jogo->jogador.posicaoAnterior = jogo->jogador.posicaoInicial;
    jogo->jogador.pilha.topo = -1;

    resetar_todos_os_kits(jogo->kits, jogo->quantidadeKits);

    iniciarPortoes(jogo);

    for (int i = 0; i < jogo->quantidadeZumbis; i++) {
        iniciarZumbi(
            &jogo->zumbis[i],
            &jogo->mapa,
            jogo->portoes,
            jogo->quantidadePortoes
        );
    }

    jogo->tempoRestante = jogo->tempoInicial;

    return true;
}