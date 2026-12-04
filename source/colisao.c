
#include "logica.h"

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

    registrarColisao(&jogo->jogador);

    jogo->jogador.posicao = jogo->mapa.posicaoInicial;
    jogo->jogador.posicaoAnterior = jogo->mapa.posicaoInicial;

    return true;
}
