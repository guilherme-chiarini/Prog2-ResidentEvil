#include "jogo.h"
#include "logica.h"
#include "kits.h"
#include "jogador.h"

#include <stdlib.h>
#include <stdio.h>

bool inicializarJogo(JOGO *jogo, const char *caminhoMapa) {
    if (jogo == NULL || caminhoMapa == NULL)
        return false;

    *jogo = (JOGO){0};

    if (!carregarMapa(caminhoMapa, jogo)) {
        return false;
    }

    // Inicializa o jogador
    inicializar_jogador(&jogo->jogador, jogo->mapa.posicaoInicial);

    // Inicializa a partida
    iniciarPartida(&jogo->jogador);

    // Inicializa os portões
    iniciarPortoes(jogo);

    // Inicializa os zumbis
    for (int i = 0; i < jogo->quantidadeZumbis; i++) {
        iniciarZumbi(
            &jogo->zumbis[i],
            &jogo->mapa,
            jogo->portoes,
            jogo->quantidadePortoes
        );
    }

    // Inicializa o cronômetro
    iniciarCronometro(jogo, jogo->tempoRestante);

    // Registra a pontuação inicial da fase
    registrarEntradaFase(jogo);

    return true;
}

void atualizarJogo(JOGO *jogo, float delta, bool simulacaoAtiva) {

    if (jogo == NULL || !simulacaoAtiva)
        return;

    // Atualiza os portões
    atualizarPortoes(jogo, delta, simulacaoAtiva);

    bool portoes_abertos = true;

    if (jogo->quantidadePortoes > 0)
        portoes_abertos = !jogo->portoes[0].estadoPortao;
    else
        portoes_abertos = false;

    // Atualiza o jogador
    atualizar_movimento_jogador(&jogo->jogador, jogo->mapa.terreno, portoes_abertos, delta);

    // Processa interação com kits e abrigos
    interagir_espaco(
        &jogo->jogador,
        jogo->kits,
        jogo->quantidadeKits,
        jogo->abrigos,
        jogo->quantidadeAbrigos
    );

    // Atualiza os zumbis
    atualizarZumbis(jogo, simulacaoAtiva);

    // Verifica colisões
    resolverColisao(jogo);

    // Atualiza o feedback
    atualizar_feedback_kits(&jogo->jogador, delta);

    // Verifica derrota por colisão
    if (jogo->jogador.vida <= 0) {
        jogo->partidaEncerrada = true;
        jogo->vitoria = false;
        return;
    }

    // Atualiza o cronômetro
    if (atualizarCronometro(jogo, delta, true)) {
        if (!reiniciarFasePorTempo(jogo)) {
            // Partida encerrada por falta de vidas
            jogo->partidaEncerrada = true;
            jogo->vitoria = false;
        }
    }

    // Verifica vitória
    if (jogo->mapa.temSaida &&
        saida_liberada(jogo->kits, jogo->quantidadeKits) &&
        mesmaPosicao(jogo->jogador.posicao, jogo->mapa.posicaoSaida)) {

        jogo->partidaEncerrada = true;
        jogo->vitoria = true;
    }
}

void liberarJogo(JOGO *jogo) {

    if (jogo == NULL)
        return;

    liberarDadosMapa(jogo);
}