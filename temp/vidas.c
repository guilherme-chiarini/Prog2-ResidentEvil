
#include "logica.h"

void iniciarPartida(EstadoPartida *estado) {
    estado->vidas = 3;
    estado->pontuacao = 0;
    estado->pontuacaoEntradaFase = 0;
}

void registrarEntrega(EstadoPartida *estado) {
    estado->pontuacao += 100;
}

bool registrarColisao(EstadoPartida *estado) {
    if (estado->vidas <= 0)
        return false;

    estado->vidas--;

    estado->pontuacao -= 50;

    if (estado->pontuacao < 0)
        estado->pontuacao = 0;

    return estado->vidas > 0;
}

void registrarEntradaFase(EstadoPartida *estado) {
    estado->pontuacaoEntradaFase = estado->pontuacao;
}

void penalizarTempo(EstadoPartida *estado) {
    estado->pontuacao = estado->pontuacaoEntradaFase;
}
