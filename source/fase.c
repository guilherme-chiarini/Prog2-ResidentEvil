#include "logica.h"

void iniciarPartida(JOGADOR *jogador) {
    jogador->vida = 3;
    jogador->pontuacao = 0;
    jogador->topo = -1;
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
    jogo->jogador.topo = -1;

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

    return true;
}

bool mesmaPosicao(POSICAO a, POSICAO b) {
    return a.linha == b.linha &&
           a.coluna == b.coluna;
}

bool detectarContato(JOGO *jogo) {
    for (int i = 0; i < jogo->quantidadeZumbis; i++) {

        ZUMBI *zumbi = &jogo->zumbis[i];

        if (mesmaPosicao(jogo->jogador.posicao, zumbi->posicao))
            return true;

        if (mesmaPosicao(jogo->jogador.posicaoAnterior, zumbi->posicao) &&
            mesmaPosicao(jogo->jogador.posicao, zumbi->posicaoAnterior))
            return true;
    }

    return false;
}

bool registrarColisao(JOGADOR *jogador) {
    if (jogador->vida <= 0)
        return false;

    jogador->vida--;

    jogador->pontuacao -= 50;

    if (jogador->pontuacao < 0)
        jogador->pontuacao = 0;

    return jogador->vida > 0;
}

bool resolverColisao(JOGO *jogo) {
    if (!detectarContato(jogo))
        return false;

    jogo->jogador.posicao = jogo->mapa.posicaoInicial;
    jogo->jogador.posicaoAnterior = jogo->mapa.posicaoInicial;

    return true;
}