#include "logica.h"
#include <math.h>

void iniciarCronometro(Cronometro *c, double limite) {
    c->tempoRestante = limite;
    c->encerrado = false;
}

bool atualizarCronometro(Cronometro *c, float delta, bool simulacaoAtiva) {

    if (c->encerrado || !simulacaoAtiva) {
        return false;
    }

    c->tempoRestante -= delta;

    if (c->tempoRestante <= 0) {
        c->tempoRestante = 0;
        c->encerrado = true;
        return true;
    }

    return false;
}

int obterTempoExibido(Cronometro *c) {
    return (int)ceil(c->tempoRestante);
}
