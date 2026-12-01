
#include "logica.h"

bool reiniciarFasePorTempo(
    EstadoPartida *estado,
    Cronometro *cronometro,
    Portoes *portoes,
    double limite
) {
    estado->vidas--;

    if (estado->vidas <= 0)
        return false;

    estado->pontuacao = estado->pontuacaoEntradaFase;

    iniciarCronometro(cronometro, limite);
    iniciarPortoes(portoes);

    return true;
}
