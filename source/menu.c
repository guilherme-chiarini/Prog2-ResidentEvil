#include "menu.h"
#include "interface.h"
#include "raylib.h"

#include <stdio.h>

static bool desenharBotao(Rectangle ret, const char *texto, bool habilitado) {
    Vector2 mouse = GetMousePosition();
    bool hover = habilitado && CheckCollisionPointRec(mouse, ret);

    Color corFundo = !habilitado ? (Color){40, 40, 45, 255}
                   : hover       ? (Color){180, 40, 40, 255}
                                 : (Color){60, 60, 70, 255};
    Color corTexto = habilitado ? RAYWHITE : GRAY;

    DrawRectangleRec(ret, corFundo);
    DrawRectangleLinesEx(ret, 2, hover ? RED : DARKGRAY);

    int larguraTexto = MeasureText(texto, 24);
    DrawText(texto, ret.x + (ret.width - larguraTexto) / 2, ret.y + (ret.height - 24) / 2, 24, corTexto);

    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

ACAO_MENU atualizarDesenharSelecaoPersonagem(
    const TEXTURAS *texturas,
    PERSONAGEM *personagemSelecionado
) {
    const char *nomes[] = {
        "MARCOS",
        "ANDRE",
        "FERNANDO",
        "MARIA"
    };

    Texture2D sprites[] = {
        texturas->jogadorMarcos,
        texturas->jogadorAndre,
        texturas->jogadorFernando,
        texturas->jogadorMaria
    };

    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
        *personagemSelecionado = (*personagemSelecionado + 1) % 4;
    }

    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
        *personagemSelecionado = (*personagemSelecionado + 3) % 4;
    }

    if (IsKeyPressed(KEY_SPACE)) return ACAO_CONFIRMAR_PERSONAGEM;

    if (IsKeyPressed(KEY_END)) return ACAO_VOLTAR_MENU;

    BeginDrawing();

    ClearBackground((Color){15, 18, 25, 255});

    int largura = GetScreenWidth();
    int altura = GetScreenHeight();

    DrawText("SELECIONE SEU PERSONAGEM", largura / 2 - 250, 60, 35, WHITE);

    int larguraCartao = 170;
    int alturaCartao = 220;
    int espacamento = 25;

    int inicioX = (largura - (4 * larguraCartao + 3 * espacamento)) / 2;

    int y = altura / 2 - 130;

    for (int i = 0; i < 4; i++) {

        int x = inicioX + i * (larguraCartao + espacamento);

        Color corBorda = (i == *personagemSelecionado)
            ? RED : DARKGRAY;

        Color corFundo = (i == *personagemSelecionado)
            ? (Color){55, 25, 30, 255}
            : (Color){30, 33, 42, 255};

        DrawRectangle(x, y, larguraCartao,
                      alturaCartao, corFundo);

        DrawRectangleLinesEx(
            (Rectangle){x, y, larguraCartao, alturaCartao},
            3, corBorda
        );

        DrawTexturePro(
            sprites[i],
            (Rectangle){0, 0,sprites[i].width, sprites[i].height},
            (Rectangle){x + 20, y + 20, larguraCartao - 40, 140},
            (Vector2){0, 0},
            0, WHITE
        );

        int tamanhoTexto = MeasureText(nomes[i], 20);

        DrawText(
            nomes[i],
            x + (larguraCartao - tamanhoTexto) / 2,
            y + 175,
            20,
            WHITE
        );
    }

    int indice = *personagemSelecionado;

    DrawRectangle(
        largura / 2 - 230,
        altura - 150,
        460, 55,
        DARKGRAY
    );

    const char *instrucoes = "SETAS: SELECIONAR   SPACE: CONFIRMAR   ESC: VOLTAR";

    int larguraTexto = MeasureText(instrucoes, 16);

    DrawText(
        instrucoes,
        (largura - larguraTexto) / 2,
        altura - 45,
        16,
        LIGHTGRAY
    );

    EndDrawing();

    return ACAO_NENHUMA;
}

ACAO_MENU atualizarDesenharMenuInicial(bool temSaveDisponivel) {
    ACAO_MENU acao = ACAO_NENHUMA;

    BeginDrawing();
    ClearBackground((Color){15, 15, 18, 255});

    const char *titulo = "RESIDENT EVIL: SUPPLY RUN";
    DrawText(titulo, (LARGURA_TELA - MeasureText(titulo, 44)) / 2, 160, 44, RED);

    float btnW = 320, btnH = 55;
    float btnX = (LARGURA_TELA - btnW) / 2.0f;

    if (desenharBotao((Rectangle){btnX, 300, btnW, btnH}, "NOVO JOGO", true)) {
        acao = ACAO_NOVO_JOGO;
    }
    if (desenharBotao((Rectangle){btnX, 375, btnW, btnH}, "CARREGAR JOGO", temSaveDisponivel)) {
        acao = ACAO_CARREGAR_JOGO;
    }
    if (desenharBotao((Rectangle){btnX, 450, btnW, btnH}, "SAIR", true)) {
        acao = ACAO_SAIR;
    }

    EndDrawing();
    return acao;
}


ACAO_MENU atualizarDesenharMenuPausa(bool jogoSalvoFeedback) {
    ACAO_MENU acao = ACAO_NENHUMA;

    BeginDrawing();
    ClearBackground((Color){15, 15, 18, 255});

    const char *titulo = "JOGO PAUSADO";
    DrawText(titulo, (LARGURA_TELA - MeasureText(titulo, 40)) / 2, 150, 40, GOLD);

    if (jogoSalvoFeedback) {
        const char *msg = "Progresso salvo com sucesso!";
        DrawText(msg, (LARGURA_TELA - MeasureText(msg, 22)) / 2, 215, 22, GREEN);
    }

    float btnW = 320, btnH = 55;
    float btnX = (LARGURA_TELA - btnW) / 2.0f;

    if (desenharBotao((Rectangle){btnX, 270, btnW, btnH}, "CONTINUAR", true)) {
        acao = ACAO_CONTINUAR;
    }
    if (desenharBotao((Rectangle){btnX, 345, btnW, btnH}, "SALVAR JOGO", true)) {
        acao = ACAO_SALVAR_JOGO;
    }
    if (desenharBotao((Rectangle){btnX, 420, btnW, btnH}, "MENU INICIAL", true)) {
        acao = ACAO_VOLTAR_MENU;
    }

    EndDrawing();
    return acao;
}

ACAO_MENU atualizarDesenharTelaFim(bool vitoria, int pontuacaoFinal, const char *motivoDerrota) {
    ACAO_MENU acao = ACAO_NENHUMA;

    BeginDrawing();
    ClearBackground((Color){15, 15, 18, 255});

    const char *titulo = vitoria ? "MISSAO CONCLUIDA!" : "FIM DE JOGO";
    Color corTitulo = vitoria ? GREEN : RED;
    DrawText(titulo, (LARGURA_TELA - MeasureText(titulo, 46)) / 2, 170, 46, corTitulo);

    if (!vitoria && motivoDerrota != NULL) {
        DrawText(motivoDerrota, (LARGURA_TELA - MeasureText(motivoDerrota, 24)) / 2, 240, 24, LIGHTGRAY);
    }

    const char *txtPontos = TextFormat("PONTUACAO FINAL: %d", pontuacaoFinal);
    DrawText(txtPontos, (LARGURA_TELA - MeasureText(txtPontos, 30)) / 2, 300, 30, GOLD);

    float btnW = 320, btnH = 55;
    float btnX = (LARGURA_TELA - btnW) / 2.0f;

    if (desenharBotao((Rectangle){btnX, 400, btnW, btnH}, "VOLTAR AO MENU", true)) {
        acao = ACAO_VOLTAR_MENU;
    }
    if (desenharBotao((Rectangle){btnX, 475, btnW, btnH}, "SAIR", true)) {
        acao = ACAO_SAIR;
    }

    EndDrawing();
    return acao;
}
