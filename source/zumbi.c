#include "logica.h"
#include "raylib.h"

static POSICAO proximaPosicao(POSICAO atual, DIRECAO direcao) {
    POSICAO nova = atual;

    if (direcao == CIMA)
        nova.linha--;
    else if (direcao == BAIXO)
        nova.linha++;
    else if (direcao == ESQUERDA)
        nova.coluna--;
    else if (direcao == DIREITA)
        nova.coluna++;

    return nova;
}

static bool posicaoLivre(MAPA *mapa, PORTAO portoes[],
                         int quantidadePortoes, POSICAO posicao) {

    if (posicao.linha < 0 || posicao.linha >= mapa->linhas ||
        posicao.coluna < 0 || posicao.coluna >= mapa->colunas)
        return false;

    char celula = mapa->terreno[posicao.linha][posicao.coluna];

    if (celula == '#')
        return false;

    if (celula == 'D') {
        for (int i = 0; i < quantidadePortoes; i++) {
            if (mesmaPosicao(portoes[i].posicao, posicao))
                return portoes[i].estadoPortao == false;
        }

        return false;
    }

    return true;
}

static DIRECAO direcaoOposta(DIRECAO direcao) {
    if (direcao == CIMA) return BAIXO;
    if (direcao == BAIXO) return CIMA;
    if (direcao == ESQUERDA) return DIREITA;
    return ESQUERDA;
}

void iniciarZumbi(ZUMBI *zumbi, MAPA *mapa,
                  PORTAO portoes[], int quantidadePortoes) {

    zumbi->posicao = zumbi->posicaoInicial;
    zumbi->posicaoAnterior = zumbi->posicaoInicial;
    zumbi->tempoMovimento = 0;
    zumbi->intervaloMovimento = 0.5f;

    DIRECAO opcoes[4];
    int quantidade = 0;

    for (int i = 0; i < 4; i++) {
        POSICAO destino = proximaPosicao(zumbi->posicao, i);

        if (posicaoLivre(mapa, portoes, quantidadePortoes, destino))
            opcoes[quantidade++] = i;
    }

    if (quantidade > 0)
        zumbi->direcao = opcoes[GetRandomValue(0, quantidade - 1)];
}

static void moverZumbi(ZUMBI *zumbi, JOGO *jogo) {
    POSICAO destino = proximaPosicao(zumbi->posicao, zumbi->direcao);

    if (posicaoLivre(&jogo->mapa, jogo->portoes,
                     jogo->quantidadePortoes, destino)) {

        zumbi->posicaoAnterior = zumbi->posicao;
        zumbi->posicao = destino;
        return;
    }

    DIRECAO opcoes[4];
    int quantidade = 0;

    for (int i = 0; i < 4; i++) {
        DIRECAO direcao = i;

        if (direcao == direcaoOposta(zumbi->direcao))
            continue;

        destino = proximaPosicao(zumbi->posicao, direcao);

        if (posicaoLivre(&jogo->mapa, jogo->portoes,
                         jogo->quantidadePortoes, destino))
            opcoes[quantidade++] = direcao;
    }

    if (quantidade == 0) {
        for (int i = 0; i < 4; i++) {
            destino = proximaPosicao(zumbi->posicao, i);

            if (posicaoLivre(&jogo->mapa, jogo->portoes,
                             jogo->quantidadePortoes, destino))
                opcoes[quantidade++] = i;
        }
    }

    if (quantidade == 0)
        return;

    zumbi->direcao = opcoes[GetRandomValue(0, quantidade - 1)];

    zumbi->posicaoAnterior = zumbi->posicao;
    zumbi->posicao = proximaPosicao(zumbi->posicao, zumbi->direcao);
}

void atualizarZumbis(JOGO *jogo, bool simulacaoAtiva) {
    if (!simulacaoAtiva)
        return;

    float delta = GetFrameTime();

    for (int i = 0; i < jogo->quantidadeZumbis; i++) {
        ZUMBI *zumbi = &jogo->zumbis[i];

        zumbi->tempoMovimento += delta;

        while (zumbi->tempoMovimento >= zumbi->intervaloMovimento) {
            zumbi->tempoMovimento -= zumbi->intervaloMovimento;
            moverZumbi(zumbi, jogo);
        }
    }
}