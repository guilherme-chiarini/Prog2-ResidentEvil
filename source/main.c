#include <stdio.h>
#include <stdbool.h>

#include "raylib.h"
#include "jogo.h"
#include "interface.h"
#include "menu.h"

int main() {

    JOGO jogo = {0};

    bool pausado = false;
    bool temSaveDisponivel = false;
    bool jogoCarregado = false;
    bool jogoSalvoFeedback = false;

    inicializarJanela();

while (!WindowShouldClose()) {

    // Detecta ESC uma única vez por frame.
    bool escPressionado = IsKeyPressed(KEY_ESCAPE);

    // Alterna o estado de pausa.
    if (jogoCarregado && escPressionado) {
        pausado = !pausado;
    }

    // MENU INICIAL
    if (!jogoCarregado) {

        ACAO_MENU acao =
            atualizarDesenharMenuInicial(temSaveDisponivel);

        switch (acao) {

            case ACAO_NOVO_JOGO:

                if (carregarMapa("mapas/mapa2.txt", &jogo)) {
                    jogoCarregado = true;
                    pausado = false;
                    printf("Novo jogo iniciado!\n");
                } else {
                    printf("Erro ao carregar mapa!\n");
                }

                break;

            case ACAO_CARREGAR_JOGO:

                printf("Carregamento ainda nao implementado.\n");
                break;

            case ACAO_SAIR:

                liberarDadosMapa(&jogo);
                encerrarJanela();
                return 0;

            default:
                break;
        }
    }

    // JOGO
    else if (!pausado) {
        desenharJogo(&jogo);
    }

    // MENU DE PAUSA
    else {

        ACAO_MENU acao = atualizarDesenharMenuPausa(jogoSalvoFeedback);
        jogoSalvoFeedback = false;

        switch (acao) {

            case ACAO_CONTINUAR:
                pausado = false;
                printf("Jogo retomado!\n");
                break;

            case ACAO_SALVAR_JOGO:
                printf("Salvamento ainda nao implementado.\n");
                break;

            case ACAO_VOLTAR_MENU:
                liberarDadosMapa(&jogo);
                jogo = (JOGO){0};

                jogoCarregado = false;
                pausado = false;

                printf("Voltando ao menu inicial!\n");
                break;

            default:
                break;
        }
    }
}
    
    liberarDadosMapa(&jogo);
    encerrarJanela();

    return 0;
}