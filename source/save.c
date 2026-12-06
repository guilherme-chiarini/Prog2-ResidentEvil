#include "save.h"
#include <stdio.h>
#include <stdlib.h>

bool existeSave(const char *caminhoArquivo) {
    if (caminhoArquivo == NULL) return false;

    FILE *arq = fopen(caminhoArquivo, "rb");
    if (arq == NULL) return false;

    fseek(arq, 0, SEEK_END);
    long tamanho = ftell(arq);
    fclose(arq);

    return tamanho > 0;
}

bool salvarJogo(const JOGO *jogo, const char *caminhoArquivo) {
    if (jogo == NULL || caminhoArquivo == NULL) return false;

    FILE *arq = fopen(caminhoArquivo, "wb");
    if (arq == NULL) return false;

    bool ok = true;

    // 1. Dados gerais da partida e do jogador
    ok &= (fwrite(&jogo->fase, sizeof(int), 1, arq) == 1);
    ok &= (fwrite(&jogo->tempoInicial, sizeof(float), 1, arq) == 1);
    ok &= (fwrite(&jogo->tempoRestante, sizeof(float), 1, arq) == 1);
    ok &= (fwrite(&jogo->partidaEncerrada, sizeof(bool), 1, arq) == 1);
    ok &= (fwrite(&jogo->vitoria, sizeof(bool), 1, arq) == 1);
    ok &= (fwrite(&jogo->jogador, sizeof(JOGADOR), 1, arq) == 1);
    ok &= (fwrite(&jogo->jogador.personagem, sizeof(PERSONAGEM), 1, arq) == 1);

    // 2. Dimensoes, posicao inicial e matriz dinamica do mapa
    ok &= (fwrite(&jogo->mapa.linhas, sizeof(int), 1, arq) == 1);
    ok &= (fwrite(&jogo->mapa.colunas, sizeof(int), 1, arq) == 1);
    ok &= (fwrite(&jogo->mapa.posicaoInicial, sizeof(POSICAO), 1, arq) == 1);

    for (int i = 0; i < jogo->mapa.linhas && ok; i++) {
        ok &= (fwrite(jogo->mapa.terreno[i], sizeof(char), jogo->mapa.colunas, arq) == (size_t)jogo->mapa.colunas);
    }

    // 3. Kits
    ok &= (fwrite(&jogo->quantidadeKits, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeKits > 0) {
        ok &= (fwrite(jogo->kits, sizeof(KIT), jogo->quantidadeKits, arq) == (size_t)jogo->quantidadeKits);
    }

    // 4. Abrigos
    ok &= (fwrite(&jogo->quantidadeAbrigos, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeAbrigos > 0) {
        ok &= (fwrite(jogo->abrigos, sizeof(ABRIGO), jogo->quantidadeAbrigos, arq) == (size_t)jogo->quantidadeAbrigos);
    }

    // 5. Zumbis
    ok &= (fwrite(&jogo->quantidadeZumbis, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeZumbis > 0) {
        ok &= (fwrite(jogo->zumbis, sizeof(ZUMBI), jogo->quantidadeZumbis, arq) == (size_t)jogo->quantidadeZumbis);
    }

    // 6. Portoes
    ok &= (fwrite(&jogo->quantidadePortoes, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadePortoes > 0) {
        ok &= (fwrite(jogo->portoes, sizeof(PORTAO), jogo->quantidadePortoes, arq) == (size_t)jogo->quantidadePortoes);
    }

    fclose(arq);
    return ok;
}

bool carregarJogo(JOGO *jogo, const char *caminhoArquivo) {
    if (jogo == NULL || caminhoArquivo == NULL) return false;

    FILE *arq = fopen(caminhoArquivo, "rb");
    if (arq == NULL) return false;

    // Libera memoria anterior caso ja exista uma partida carregada
    liberarJogo(jogo);

    bool ok = true;

    // 1. Dados gerais da partida e do jogador
    ok &= (fread(&jogo->fase, sizeof(int), 1, arq) == 1);
    ok &= (fread(&jogo->tempoInicial, sizeof(float), 1, arq) == 1);
    ok &= (fread(&jogo->tempoRestante, sizeof(float), 1, arq) == 1);
    ok &= (fread(&jogo->partidaEncerrada, sizeof(bool), 1, arq) == 1);
    ok &= (fread(&jogo->vitoria, sizeof(bool), 1, arq) == 1);
    ok &= (fread(&jogo->jogador, sizeof(JOGADOR), 1, arq) == 1);
    ok &= (fread(&jogo->jogador.personagem, sizeof(PERSONAGEM), 1, arq) == 1);

    // 2. Mapa
    ok &= (fread(&jogo->mapa.linhas, sizeof(int), 1, arq) == 1);
    ok &= (fread(&jogo->mapa.colunas, sizeof(int), 1, arq) == 1);
    ok &= (fread(&jogo->mapa.posicaoInicial, sizeof(POSICAO), 1, arq) == 1);

    if (!ok || jogo->mapa.linhas <= 0 || jogo->mapa.colunas <= 0) {
        fclose(arq);
        return false;
    }

    jogo->mapa.terreno = (char **)calloc(jogo->mapa.linhas, sizeof(char *));
    if (jogo->mapa.terreno == NULL) {
        fclose(arq);
        return false;
    }

    for (int i = 0; i < jogo->mapa.linhas; i++) {
        jogo->mapa.terreno[i] = (char *)malloc(jogo->mapa.colunas * sizeof(char));
        if (jogo->mapa.terreno[i] == NULL ||
            fread(jogo->mapa.terreno[i], sizeof(char), jogo->mapa.colunas, arq) != (size_t)jogo->mapa.colunas) {
            liberarJogo(jogo);
            fclose(arq);
            return false;
        }
    }

    // 3. Kits
    ok &= (fread(&jogo->quantidadeKits, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeKits > 0) {
        jogo->kits = (KIT *)malloc(jogo->quantidadeKits * sizeof(KIT));
        if (jogo->kits == NULL || fread(jogo->kits, sizeof(KIT), jogo->quantidadeKits, arq) != (size_t)jogo->quantidadeKits) {
            liberarJogo(jogo);
            fclose(arq);
            return false;
        }
    }

    // 4. Abrigos
    ok &= (fread(&jogo->quantidadeAbrigos, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeAbrigos > 0) {
        jogo->abrigos = (ABRIGO *)malloc(jogo->quantidadeAbrigos * sizeof(ABRIGO));
        if (jogo->abrigos == NULL || fread(jogo->abrigos, sizeof(ABRIGO), jogo->quantidadeAbrigos, arq) != (size_t)jogo->quantidadeAbrigos) {
            liberarJogo(jogo);
            fclose(arq);
            return false;
        }
    }

    // 5. Zumbis
    ok &= (fread(&jogo->quantidadeZumbis, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadeZumbis > 0) {
        jogo->zumbis = (ZUMBI *)malloc(jogo->quantidadeZumbis * sizeof(ZUMBI));
        if (jogo->zumbis == NULL || fread(jogo->zumbis, sizeof(ZUMBI), jogo->quantidadeZumbis, arq) != (size_t)jogo->quantidadeZumbis) {
            liberarJogo(jogo);
            fclose(arq);
            return false;
        }
    }

    // 6. Portoes
    ok &= (fread(&jogo->quantidadePortoes, sizeof(int), 1, arq) == 1);
    if (ok && jogo->quantidadePortoes > 0) {
        jogo->portoes = (PORTAO *)malloc(jogo->quantidadePortoes * sizeof(PORTAO));
        if (jogo->portoes == NULL || fread(jogo->portoes, sizeof(PORTAO), jogo->quantidadePortoes, arq) != (size_t)jogo->quantidadePortoes) {
            liberarJogo(jogo);
            fclose(arq);
            return false;
        }
    }

    fclose(arq);

    if (!ok) {
        liberarJogo(jogo);
        return false;
    }

    return true;
}
