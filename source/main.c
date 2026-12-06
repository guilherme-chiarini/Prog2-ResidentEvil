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
    TEXTURAS texturas = {0};

    const char *mapas[] = {
        "mapas/mapa1.txt",
        "mapas/mapa2.txt", 
        "mapas/mapa3.txt",
    };

    ESTADO_TELA telaAtual = TELA_MENU_INICIAL;
    bool temSaveDisponivel = existeSave(ARQUIVO_SAVE);
    bool jogoSalvoFeedback = false;
    bool campanhaVencida = false;

    PERSONAGEM personagemSelecionado = PROFESSOR_MARCOS;

    int pontuacaoFinal = 0;
    const char *motivoDerrota = "Voce nao sobreviveu a missao.";

    inicializarJanela();
    
    carregarTexturas(&texturas);

    while (!WindowShouldClose() && telaAtual != TELA_SAIR) {

        if (telaAtual == TELA_MENU_INICIAL) {
            ACAO_MENU acao = atualizarDesenharMenuInicial(temSaveDisponivel);

            switch (acao) {
                case ACAO_NOVO_JOGO:
                    personagemSelecionado = PROFESSOR_MARCOS;
                    telaAtual = TELA_SELECAO_PERSONAGEM;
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

        else if (telaAtual == TELA_SELECAO_PERSONAGEM) {
            ACAO_MENU acao = atualizarDesenharSelecaoPersonagem(
                &texturas,
                &personagemSelecionado
            );

            if (acao == ACAO_CONFIRMAR_PERSONAGEM) {
                
                // Inicializar nova partida
                if (inicializarJogo(&jogo, mapas[0])) {
                    jogo.fase = 1;

                    jogo.jogador.personagem = personagemSelecionado;

                    telaAtual = TELA_JOGANDO;
                }
            }

            else if (acao == ACAO_VOLTAR_MENU) {
                telaAtual = TELA_MENU_INICIAL;
            }
        }

        else if (telaAtual == TELA_JOGANDO) {
            float delta = GetFrameTime();

            atualizarJogo(&jogo, delta, true);

            desenharJogo(&jogo, &texturas);

            if (IsKeyPressed(KEY_ESCAPE)) {
                jogoSalvoFeedback = false;
                telaAtual = TELA_PAUSA;
            }
            else if (jogo.partidaEncerrada) {
                pontuacaoFinal = jogo.jogador.pontuacao;

                if (jogo.vitoria) {
                    int proximaFase = jogo.fase + 1;

                    int pontuacaoAtual = jogo.jogador.pontuacao;
                    int vidasAtuais = jogo.jogador.vida;
                    PERSONAGEM personagemAtual = jogo.jogador.personagem;

                    liberarJogo(&jogo);

                    if (proximaFase <= QUANTIDADE_MAPAS && inicializarJogo(&jogo, mapas[proximaFase - 1])) {

                        jogo.fase = proximaFase;

                        jogo.jogador.pontuacao = pontuacaoAtual;
                        jogo.jogador.vida = vidasAtuais;
                        jogo.jogador.personagem = personagemAtual;

                        registrarEntradaFase(&jogo);

                    } else {
                        campanhaVencida = true;
                        remove(ARQUIVO_SAVE);
                        temSaveDisponivel = false;
                        telaAtual = TELA_VITORIA;
                    }

                } else {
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
    liberarTexturas(&texturas);

    encerrarJanela();

    return 0;
}
