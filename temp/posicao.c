#include "logica.h"


bool mesmaPosicao(Posicao a, Posicao b) {
    return a.linha == b.linha &&
           a.coluna == b.coluna;
}

bool detectarContato(Movimento jogador, Movimento zumbis[], int quantidade) {

    for (int i = 0; i < quantidade; i++) {

        
        if (mesmaPosicao(jogador.atual, zumbis[i].atual)) {
            return true;
        }

        
        if (mesmaPosicao(jogador.anterior, zumbis[i].atual) &&
            mesmaPosicao(jogador.atual, zumbis[i].anterior)) {
            return true;
        }
    }

    return false;
}

   void reposicionarJogador(Movimento *jogador, Posicao posicaoInicial) {
        jogador->atual = posicaoInicial;
         jogador->anterior = posicaoInicial;
}

bool resolverColisao(
    Movimento *jogador,
    Movimento zumbis[],
    int quantidade,
    Posicao posicaoInicial
) {
    if (detectarContato(*jogador, zumbis, quantidade)) {
        reposicionarJogador(jogador, posicaoInicial);
        return true;
    }

    return false;
}