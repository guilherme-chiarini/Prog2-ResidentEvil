
#include <stdio.h>
#include <stdbool.h>

#include "raylib.h"
#include "jogo.h"
#include "interface.h"
#include "menu.h"
#include "save.h"

#define ARQUIVO_SAVE "save.bin"

#define quantidadeMapas 2

int main(void) {

    JOGO jogo = {0};

    const char *mapas[] = {
        "mapas/mapa1.txt",
        "mapas/mapa2.txt",
    };

    bool pausado = false;
    bool temSaveDisponivel = existeSave(ARQUIVO_SAVE);
    bool jogoCarregado = false;
    bool jogoSalvoFeedback = false;

    inicializarJanela();

    while (!WindowShouldClose()) {

        bool escPressionado = IsKeyPressed(KEY_ESCAPE);

        // Alternar pausa
        if (jogoCarregado && escPressionado) {
            pausado = !pausado;
        }

        // MENU INICIAL
        if (!jogoCarregado) {

            ACAO_MENU acao = atualizarDesenharMenuInicial(
                temSaveDisponivel
            );

            switch (acao) {

                case ACAO_NOVO_JOGO:

                    if (inicializarJogo(&jogo, mapas[0])) {
                        jogo.fase = 1;
                        jogoCarregado = true;
                        pausado = false;
                    }

                    break;

                case ACAO_CARREGAR_JOGO:

                    if (carregarJogo(&jogo, ARQUIVO_SAVE)) {

                        // Validar fase recuperada
                        if (jogo.fase >= 1 &&
                            jogo.fase <= quantidadeMapas) {

                            jogoCarregado = true;
                            pausado = false;

                        } else {
                            liberarJogo(&jogo);
                        }
                    }

                    break;

                default:
                    break;
            }
        }

        // PARTIDA EM ANDAMENTO
        else if (!pausado) {

            float delta = GetFrameTime();

            atualizarJogo(&jogo, delta, true);

            desenharJogo(&jogo);

            // FIM DA FASE
            if (jogo.partidaEncerrada) {

                int proximaFase = jogo.fase;

                if (jogo.vitoria) {
                    proximaFase++;
                } else {
                    proximaFase--;
                }

                liberarJogo(&jogo);

                // Verificar se existe próxima fase
                if (proximaFase >= 1 &&
                    proximaFase <= quantidadeMapas) {

                    if (inicializarJogo(
                        &jogo,
                        mapas[proximaFase - 1]
                    )) {
                        jogo.fase = proximaFase;
                        jogoCarregado = true;
                    } else {
                        jogoCarregado = false;
                    }

                } else {

                    // Campanha concluída ou perdida
                    jogoCarregado = false;
                    pausado = false;
                    temSaveDisponivel = false;

                    jogo.fase = 1;

                    remove(ARQUIVO_SAVE);

                    printf("Campanha encerrada!\n");
                }
            }
        }

        // MENU DE PAUSA
        else {

            ACAO_MENU acao = atualizarDesenharMenuPausa(
                jogoSalvoFeedback
            );

            jogoSalvoFeedback = false;

            switch (acao) {

                case ACAO_CONTINUAR:
                    pausado = false;
                    break;

                case ACAO_SALVAR_JOGO:

                    if (salvarJogo(&jogo, ARQUIVO_SAVE)) {
                        jogoSalvoFeedback = true;
                        temSaveDisponivel = true;
                    }

                    break;

                case ACAO_VOLTAR_MENU:

                    liberarJogo(&jogo);

                    jogoCarregado = false;
                    pausado = false;

                    temSaveDisponivel = existeSave(ARQUIVO_SAVE);

                    break;

                default:
                    break;
            }
        }
    }

    liberarJogo(&jogo);

    encerrarJanela();

    return 0;
}