#include "raylib.h"
#include "jogo.h"
#include "interface.h"
#include "menu.h"
#include "save.h"

#include <stdio.h>
#include <stdbool.h>

#define ARQUIVO_SAVE "saves/save.dat"
#define QUANTIDADE_MAPAS 3

int main(void) {
    JOGO jogo = {0};

    const char *mapas[] = {
        "mapas/mapa3.txt",
        "mapas/mapa4.txt", 
        "mapas/mapa5.txt",
    };

    ESTADO_TELA telaAtual = TELA_MENU_INICIAL;
    bool temSaveDisponivel = existeSave(ARQUIVO_SAVE);
    bool jogoSalvoFeedback = false;
    bool campanhaVencida = false;
    int pontuacaoFinal = 0;
    const char *motivoDerrota = "Voce nao sobreviveu a missao.";

    inicializarJanela();

    while (!WindowShouldClose() && telaAtual != TELA_SAIR) {

        if (telaAtual == TELA_MENU_INICIAL) {
            ACAO_MENU acao = atualizarDesenharMenuInicial(temSaveDisponivel);

            switch (acao) {
                case ACAO_NOVO_JOGO:
                    if (inicializarJogo(&jogo, mapas[0])) {
                        jogo.fase = 1;
                        telaAtual = TELA_JOGANDO;
                    }
                    break;

                case ACAO_CARREGAR_JOGO:
                    if (carregarJogo(&jogo, ARQUIVO_SAVE)) {
                        if (jogo.fase >= 1 && jogo.fase <= QUANTIDADE_MAPAS) {
                            telaAtual = TELA_JOGANDO;
                        } else {
                            liberarJogo(&jogo);
                        }
                    }
                    break;

                case ACAO_SAIR:
                    telaAtual = TELA_SAIR;
                    break;

                default:
                    break;
            }
        }
        else if (telaAtual == TELA_JOGANDO) {
            float delta = GetFrameTime();

            atualizarJogo(&jogo, delta, true);
            desenharJogo(&jogo);

            if (IsKeyPressed(KEY_ESCAPE)) {
                jogoSalvoFeedback = false;
                telaAtual = TELA_PAUSA;
            }
            else if (jogo.partidaEncerrada) {
                pontuacaoFinal = jogo.jogador.pontuacao;

                if (jogo.vitoria) {
                    int proximaFase = jogo.fase + 1;
                    liberarJogo(&jogo);

                    if (proximaFase <= QUANTIDADE_MAPAS && inicializarJogo(&jogo, mapas[proximaFase - 1])) {
                        jogo.fase = proximaFase;
                    } else {
                        // Venceu todas as fases!
                        campanhaVencida = true;
                        remove(ARQUIVO_SAVE);
                        temSaveDisponivel = false;
                        telaAtual = TELA_VITORIA;
                    }
                } else {
                    // Derrota (vidas zeradas)
                    motivoDerrota = (jogo.jogador.vida <= 0) ? "Suas vidas acabaram!" : "Tempo esgotado!";
                    liberarJogo(&jogo);
                    campanhaVencida = false;
                    remove(ARQUIVO_SAVE);
                    temSaveDisponivel = false;
                    telaAtual = TELA_DERROTA;
                }
            }
        }
        else if (telaAtual == TELA_PAUSA) {
            // Atualiza apenas eventos temporais sem descontar cronometro (simulacaoAtiva = false)
            atualizarJogo(&jogo, GetFrameTime(), false);

            ACAO_MENU acao = atualizarDesenharMenuPausa(jogoSalvoFeedback);

            if (IsKeyPressed(KEY_ESCAPE) || acao == ACAO_CONTINUAR) {
                jogoSalvoFeedback = false;
                telaAtual = TELA_JOGANDO;
            } else if (acao == ACAO_SALVAR_JOGO) {
                if (salvarJogo(&jogo, ARQUIVO_SAVE)) {
                    jogoSalvoFeedback = true;
                    temSaveDisponivel = true;
                }
            } else if (acao == ACAO_VOLTAR_MENU) {
                liberarJogo(&jogo);
                jogoSalvoFeedback = false;
                temSaveDisponivel = existeSave(ARQUIVO_SAVE);
                telaAtual = TELA_MENU_INICIAL;
            }
        }
        else if (telaAtual == TELA_VITORIA || telaAtual == TELA_DERROTA) {
            ACAO_MENU acao = atualizarDesenharTelaFim(campanhaVencida, pontuacaoFinal, motivoDerrota);

            if (acao == ACAO_VOLTAR_MENU) {
                temSaveDisponivel = existeSave(ARQUIVO_SAVE);
                telaAtual = TELA_MENU_INICIAL;
            } else if (acao == ACAO_SAIR) {
                telaAtual = TELA_SAIR;
            }
        }
    }

    liberarJogo(&jogo);
    encerrarJanela();

    return 0;
}
