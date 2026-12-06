#ifndef INTERFACE_H
#define INTERFACE_H

#include "tipos.h"
#include "jogo.h"
#include "raylib.h"

#define LARGURA_TELA 1600
#define ALTURA_TELA 880
#define ALTURA_HUD 80

typedef struct {
    Texture2D jogadorAndre;
    Texture2D jogadorFernando;
    Texture2D jogadorMaria;
    Texture2D jogadorMarcos;

    Texture2D zumbi;

    Texture2D kit_a;
    Texture2D kit_b;
    Texture2D kit_c;
} TEXTURAS;

// Inicializa e encerra a janela Raylib
void inicializarJanela(void);
void encerrarJanela(void);

// Desenha o estado atual do jogo (mapa, entidades e HUD)
void desenharJogo(const JOGO *jogo, const TEXTURAS *texturas);

void carregarTexturas(TEXTURAS *texturas);
void liberarTexturas(TEXTURAS *texturas);

#endif