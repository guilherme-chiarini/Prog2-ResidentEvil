#include "interface.h"
#include "raylib.h"

#include <math.h>
#include <stdio.h>
// para ter som 
#include <stdbool.h>
#include <stdlib.h>

#ifndef PI
#define PI 3.14159265358979323846f
#endif

static Sound somColeta;
static Sound somEntrega;
static Sound somSaidaAberta;
static Sound somDano;
static bool audioInicializado = false;

static Sound gerarSomNotas(const float *frequencias, int qtdNotas, float duracaoNota, float volume, bool ondaQuadrada) {
    int sampleRate = 44100;
    int amostrasPorNota = (int)(sampleRate * duracaoNota);
    int totalAmostras = amostrasPorNota * qtdNotas;

    short *dados = (short *)malloc(totalAmostras * sizeof(short));
    if (dados == NULL) return (Sound){0};

    int idx = 0;
    for (int n = 0; n < qtdNotas; n++) {
        float freq = frequencias[n];
        for (int i = 0; i < amostrasPorNota; i++) {
            float t = (float)i / (float)sampleRate;
            float envelope = 1.0f - ((float)i / (float)amostrasPorNota);
            float sinal = sinf(2.0f * PI * freq * t);
            if (ondaQuadrada) sinal = (sinal >= 0.0f) ? 1.0f : -1.0f;
            dados[idx++] = (short)(sinal * envelope * volume * 32767.0f);
        }
    }

    Wave wave = {
        .frameCount = (unsigned int)totalAmostras,
        .sampleRate = (unsigned int)sampleRate,
        .sampleSize = 16,
        .channels = 1,
        .data = dados
    };

    Sound som = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return som;
}

static void inicializarSons(void) {
    InitAudioDevice();
    if (!IsAudioDeviceReady()) return;

    const float notasColeta[]  = { 587.33f, 880.00f };
    const float notasEntrega[] = { 523.25f, 659.25f, 783.99f };
    const float notasSaida[]   = { 523.25f, 659.25f, 783.99f, 1046.50f };
    const float notasDano[]    = { 220.00f, 146.83f, 110.00f };

    somColeta      = gerarSomNotas(notasColeta, 2, 0.06f, 0.25f, false);
    somEntrega     = gerarSomNotas(notasEntrega, 3, 0.08f, 0.30f, false);
    somSaidaAberta = gerarSomNotas(notasSaida, 4, 0.10f, 0.35f, false);
    somDano        = gerarSomNotas(notasDano, 3, 0.11f, 0.30f, true);
    audioInicializado = true;
}

static void encerrarSons(void) {
    if (!audioInicializado) return;
    UnloadSound(somColeta);
    UnloadSound(somEntrega);
    UnloadSound(somSaidaAberta);
    UnloadSound(somDano);
    CloseAudioDevice();
    audioInicializado = false;
}

static void verificarEventosSonoros(const JOGO *jogo) {
    if (!audioInicializado || jogo == NULL) return;

    static int faseAnterior = -1;
    static int vidaAnterior = -1;
    static int pontuacaoAnterior = -1;
    static int cargaAnterior = -1;
    static bool saidaEstavaLiberada = false;

    int cargaAtual = jogo->jogador.pilha.topo + 1;

    bool todosEntregues = (jogo->quantidadeKits > 0);
    for (int i = 0; i < jogo->quantidadeKits; i++) {
        if (jogo->kits[i].estadoKit != KIT_ENTREGUE) {
            todosEntregues = false;
            break;
        }
    }

    if (jogo->fase != faseAnterior || vidaAnterior == -1) {
        faseAnterior = jogo->fase;
        vidaAnterior = jogo->jogador.vida;
        pontuacaoAnterior = jogo->jogador.pontuacao;
        cargaAnterior = cargaAtual;
        saidaEstavaLiberada = todosEntregues;
        return;
    }

    if (jogo->jogador.vida < vidaAnterior) {
        PlaySound(somDano);
    } else if (todosEntregues && !saidaEstavaLiberada) {
        PlaySound(somSaidaAberta);
    } else if (jogo->jogador.pontuacao > pontuacaoAnterior) {
        PlaySound(somEntrega);
    } else if (cargaAtual > cargaAnterior && jogo->jogador.vida == vidaAnterior) {
        PlaySound(somColeta);
    }

    vidaAnterior = jogo->jogador.vida;
    pontuacaoAnterior = jogo->jogador.pontuacao;
    cargaAnterior = cargaAtual;
    saidaEstavaLiberada = todosEntregues;
}


void inicializarJanela(void) {
    InitWindow(LARGURA_TELA, ALTURA_TELA, "Prog2 - Resident Evil");
    SetTargetFPS(60);
    // Desativa o fechamento automatico pelo ESC para podermos abrir o menu de pausa
    SetExitKey(KEY_NULL);
    inicializarSons();
}

void encerrarJanela(void) {
    encerrarSons();
    CloseWindow();
}

void carregarTexturas(TEXTURAS *texturas) {
    texturas->jogadorMarcos = LoadTexture("assets/personagens/professor_marcos.png");
    texturas->jogadorAndre = LoadTexture("assets/personagens/monitor_andre.png");
    texturas->jogadorFernando = LoadTexture("assets/personagens/monitor_fernando.png");
    texturas->jogadorMaria = LoadTexture("assets/personagens/monitor_maria.png");

    texturas->zumbi = LoadTexture("assets/personagens/zumbi.png");

    texturas->kit_a = LoadTexture("assets/kits/kit_a.png");
    texturas->kit_b = LoadTexture("assets/kits/kit_b.png");
    texturas->kit_c = LoadTexture("assets/kits/kit_c.png");
}

void liberarTexturas(TEXTURAS *texturas) {
    UnloadTexture(texturas->jogadorMarcos);
    UnloadTexture(texturas->jogadorAndre);
    UnloadTexture(texturas->jogadorFernando);
    UnloadTexture(texturas->jogadorMaria);

    UnloadTexture(texturas->zumbi);

    UnloadTexture(texturas->kit_a);
    UnloadTexture(texturas->kit_b);
    UnloadTexture(texturas->kit_c);
}

static void desenharHUD(const JOGO *jogo) {
    DrawRectangle(0, 0, LARGURA_TELA, ALTURA_HUD, (Color){20, 20, 25, 255});
    DrawLine(0, ALTURA_HUD, LARGURA_TELA, ALTURA_HUD, DARKGRAY);

    // Tempo arredondado para cima, limitado a zero
    int tempoExibido = (jogo->tempoRestante > 0.0f) ? (int)ceilf(jogo->tempoRestante) : 0;
    Color corTempo = (tempoExibido <= 10) ? RED : RAYWHITE;

    DrawText(TextFormat("FASE: %d", jogo->fase), 20, 15, 22, GOLD);
    DrawText(TextFormat("VIDAS: %d", jogo->jogador.vida), 20, 45, 22, RED);
    DrawText(TextFormat("PONTOS: %d", jogo->jogador.pontuacao), 200, 15, 22, RAYWHITE);
    DrawText(TextFormat("TEMPO: %02ds", tempoExibido), 200, 45, 22, corTempo);

    // Carga (Pilha LIFO de kits)
    int qtdCarga = jogo->jogador.pilha.topo + 1;
    DrawText(TextFormat("CARGA (%d/%d):", qtdCarga, CAPACIDADE_PILHA), 430, 15, 22, SKYBLUE);

    for (int i = 0; i < CAPACIDADE_PILHA; i++) {
        int boxX = 430 + (i * 55);
        int boxY = 42;
        DrawRectangleLines(boxX, boxY, 45, 28, LIGHTGRAY);

        if (i <= jogo->jogador.pilha.topo) {
            int idKit = jogo->jogador.pilha.mochila[i].chave;
            const char *letra = "?";
            Color corKit = WHITE;

            // Busca o tipo do kit pelo ID
            for (int k = 0; k < jogo->quantidadeKits; k++) {
                if (jogo->kits[k].id == idKit) {
                    if (jogo->kits[k].tipo == KIT_TIPO_A) { letra = "A"; corKit = GREEN; }
                    else if (jogo->kits[k].tipo == KIT_TIPO_B) { letra = "B"; corKit = BLUE; }
                    else if (jogo->kits[k].tipo == KIT_TIPO_C) { letra = "C"; corKit = ORANGE; }
                    break;
                }
            }
            DrawRectangle(boxX + 2, boxY + 2, 41, 24, corKit);
            DrawText(letra, boxX + 15, boxY + 4, 20, BLACK);
        }
    }

    DrawText("[ESC] Pausa", LARGURA_TELA - 150, 30, 20, GRAY);
}

void desenharSprite(Texture2D textura, int x, int y,
                    int largura, int altura) {

    Rectangle origem = {
        0, 0,
        textura.width,
        textura.height
    };

    Rectangle destino = {
        x, y,
        largura, altura
    };

    DrawTexturePro(
        textura,
        origem,
        destino,
        (Vector2){0, 0},
        0,
        WHITE
    );
}

void desenharJogo(const JOGO *jogo, const TEXTURAS *texturas) {
    verificarEventosSonoros(jogo);
    BeginDrawing();
    ClearBackground((Color){15, 15, 18, 255});

    desenharHUD(jogo);

    if (jogo->mapa.linhas <= 0 || jogo->mapa.colunas <= 0) {
        EndDrawing();
        return;
    }

    // Calcula tamanho dinamico da celula para caber na tela
    int areaW = LARGURA_TELA - 40;
    int areaH = ALTURA_TELA - ALTURA_HUD - 40;
    int tamCelulaW = areaW / jogo->mapa.colunas;
    int tamCelulaH = areaH / jogo->mapa.linhas;
    int tamCelula = (tamCelulaW < tamCelulaH) ? tamCelulaW : tamCelulaH;

    int offsetX = (LARGURA_TELA - (jogo->mapa.colunas * tamCelula)) / 2;
    int offsetY = ALTURA_HUD + (areaH + 40 - (jogo->mapa.linhas * tamCelula)) / 2;

    // 1. Terreno base (paredes, chao, saida)
    for (int l = 0; l < jogo->mapa.linhas; l++) {
        for (int c = 0; c < jogo->mapa.colunas; c++) {
            int x = offsetX + c * tamCelula;
            int y = offsetY + l * tamCelula;
            char celula = jogo->mapa.terreno[l][c];

            if (celula == '#') {
                DrawRectangle(x, y, tamCelula, tamCelula, DARKGRAY);
            } else if (celula == 'S') {
                DrawRectangle(x, y, tamCelula, tamCelula, (Color){40, 160, 80, 255});
                DrawText("S", x + tamCelula / 3, y + tamCelula / 4, tamCelula / 2, WHITE);
            } else {
                DrawRectangle(x, y, tamCelula, tamCelula, (Color){35, 35, 42, 255});
            }
            DrawRectangleLines(x, y, tamCelula, tamCelula, (Color){25, 25, 30, 255});
        }
    }

    // 2. Abrigos
    for (int i = 0; i < jogo->quantidadeAbrigos; i++) {
        int x = offsetX + jogo->abrigos[i].posicao.coluna * tamCelula;
        int y = offsetY + jogo->abrigos[i].posicao.linha * tamCelula;
        Color cor = WHITE;
        const char *rotulo = "A";

        if (jogo->abrigos[i].tipoAceito == KIT_TIPO_A) { cor = DARKGREEN; rotulo = "A"; }
        else if (jogo->abrigos[i].tipoAceito == KIT_TIPO_B) { cor = DARKBLUE; rotulo = "B"; }
        else if (jogo->abrigos[i].tipoAceito == KIT_TIPO_C) { cor = BROWN; rotulo = "C"; }

        DrawRectangle(x + 2, y + 2, tamCelula - 4, tamCelula - 4, cor);
        DrawText(rotulo, x + tamCelula / 3, y + tamCelula / 4, tamCelula / 2, WHITE);
    }

    // 3. Portoes
    for (int i = 0; i < jogo->quantidadePortoes; i++) {
        int x = offsetX + jogo->portoes[i].posicao.coluna * tamCelula;
        int y = offsetY + jogo->portoes[i].posicao.linha * tamCelula;

        if (jogo->portoes[i].estadoPortao == true) {
            DrawRectangle(x, y, tamCelula, tamCelula, MAROON);
            DrawRectangleLines(x + 2, y + 2, tamCelula - 4, tamCelula - 4, RED);
        } else {
            DrawRectangleLines(x + 2, y + 2, tamCelula - 4, tamCelula - 4, GREEN);
        }
    }

    // 4. Kits no mapa
    for (int i = 0; i < jogo->quantidadeKits; i++) {
        if (jogo->kits[i].estadoKit == KIT_NO_MAPA) {
            int x = offsetX + jogo->kits[i].posicao.coluna * tamCelula;
            int y = offsetY + jogo->kits[i].posicao.linha * tamCelula;

            Color cor = WHITE;


            if (jogo->kits[i].tipo == KIT_TIPO_A) desenharSprite(texturas->kit_a, x, y, tamCelula, tamCelula);
            else if (jogo->kits[i].tipo == KIT_TIPO_B) desenharSprite(texturas->kit_b, x, y, tamCelula, tamCelula);
            else if (jogo->kits[i].tipo == KIT_TIPO_C) desenharSprite(texturas->kit_c, x, y, tamCelula, tamCelula);

            // if (jogo->kits[i].tipo == KIT_TIPO_A) cor = GREEN;
            // else if (jogo->kits[i].tipo == KIT_TIPO_B) cor = SKYBLUE;
            // else if (jogo->kits[i].tipo == KIT_TIPO_C) cor = ORANGE;

            // DrawCircle(cx, cy, tamCelula * 0.28f, cor);
        }
    }

    // 5. Zumbis
    for (int i = 0; i < jogo->quantidadeZumbis; i++) {
        int x = offsetX + jogo->zumbis[i].posicao.coluna * tamCelula;
        int y = offsetY + jogo->zumbis[i].posicao.linha * tamCelula;

        
        desenharSprite(texturas->zumbi, x, y, tamCelula, tamCelula);
        
        // DrawCircle(cx, cy, tamCelula * 0.36f, LIME);
        // DrawCircleLines(cx, cy, tamCelula * 0.36f, DARKGREEN);
    }

    // 6. Jogador (Entregador)
    int x = offsetX + jogo->jogador.posicao.coluna * tamCelula;
    int y = offsetY + jogo->jogador.posicao.linha * tamCelula;

    switch (jogo->jogador.personagem){

        case PROFESSOR_MARCOS: {
            desenharSprite(texturas->jogadorMarcos, x, y, tamCelula, tamCelula);
            break;
        }
        case MONITOR_ANDRE: {
            desenharSprite(texturas->jogadorAndre, x, y, tamCelula, tamCelula);
            break;
        }
        case MONITOR_FERNANDO: {
            desenharSprite(texturas->jogadorFernando, x, y, tamCelula, tamCelula);
            break;
        }
        case MONITOR_MARIA: {
            desenharSprite(texturas->jogadorMaria, x, y, tamCelula, tamCelula);
            break;
        }
    }

    
    // DrawCircle(jx, jy, tamCelula * 0.38f, YELLOW);
    // DrawCircleLines(jx, jy, tamCelula * 0.38f, GOLD);

    EndDrawing();
}
