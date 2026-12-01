#include "logica.h"

bool posicaoLivre(int linha, int coluna, char mapa[LINHAS][COLUNAS], Portoes *portoes) {
    if (linha < 0 || linha >= LINHAS || coluna < 0 || coluna >= COLUNAS)
        return false;

    char celula = mapa[linha][coluna];

    if (celula == '#')
        return false;

    if (celula == 'D' && !podeEntrarPortao(portoes))
        return false;

    return true;
}

Posicao proximaPosicao(Posicao atual, Direcao direcao) {
    Posicao nova = atual;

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

void moverZumbi(Zumbi *zumbi, char mapa[LINHAS][COLUNAS]) {
    Direcao opcoes[4];
    int quantidade = 0;

    Posicao proxima = proximaPosicao(zumbi->movimento.atual, zumbi->direcao);

    if (posicaoLivre(proxima.linha, proxima.coluna, mapa)) {
        zumbi->movimento.anterior = zumbi->movimento.atual;
        zumbi->movimento.atual = proxima;
        return;
    }

    for (int i = 0; i < 4; i++) {
        Direcao direcao = i;
        Posicao destino = proximaPosicao(zumbi->movimento.atual, direcao);

        if (posicaoLivre(destino.linha, destino.coluna, mapa)) {
            if (direcao == CIMA && zumbi->direcao == BAIXO) continue;
            if (direcao == BAIXO && zumbi->direcao == CIMA) continue;
            if (direcao == ESQUERDA && zumbi->direcao == DIREITA) continue;
            if (direcao == DIREITA && zumbi->direcao == ESQUERDA) continue;

            opcoes[quantidade++] = direcao;
        }
    }

    if (quantidade == 0) {
        for (int i = 0; i < 4; i++) {
            Direcao direcao = i;
            Posicao destino = proximaPosicao(zumbi->movimento.atual, direcao);

            if (posicaoLivre(destino.linha, destino.coluna, mapa))
                opcoes[quantidade++] = direcao;
        }
    }

    if (quantidade == 0)
        return;

    zumbi->direcao = opcoes[GetRandomValue(0, quantidade - 1)];

    zumbi->movimento.anterior = zumbi->movimento.atual;
    zumbi->movimento.atual = proximaPosicao(zumbi->movimento.atual, zumbi->direcao);
}

void iniciarZumbi(Zumbi *zumbi, Posicao inicial, char mapa[LINHAS][COLUNAS]) {
    zumbi->movimento.atual = inicial;
    zumbi->movimento.anterior = inicial;
    zumbi->tempoAcumulado = 0;

    Direcao opcoes[4];
    int quantidade = 0;

    for (int i = 0; i < 4; i++) {
        Posicao destino = proximaPosicao(inicial, i);

        if (posicaoLivre(destino.linha, destino.coluna, mapa))
            opcoes[quantidade++] = i;
    }

    if (quantidade > 0)
        zumbi->direcao = opcoes[GetRandomValue(0, quantidade - 1)];
}

void atualizarZumbi(Zumbi *zumbi, char mapa[LINHAS][COLUNAS]) {
    zumbi->tempoAcumulado += GetFrameTime();

    while (zumbi->tempoAcumulado >= 0.5f) {
        zumbi->tempoAcumulado -= 0.5f;
        moverZumbi(zumbi, mapa);
    }
}
