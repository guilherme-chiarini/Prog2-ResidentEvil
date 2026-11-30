#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "jogo.h"

/*
 * Protótipo do carregador de mapas.
 *
 * Formato esperado:
 *   primeira linha: tempo da fase em segundos
 *   linhas seguintes: mapa formado pelos caracteres definidos no enunciado
 *
 * O JOGO passado deve estar vazio/inicializado com:
 *   JOGO jogo = {0};
 *
 * Ao carregar com sucesso, os dados dinâmicos passam a pertencer a jogo.
 */

#define TAMANHO_LINHA 512
#define INTERVALO_ZUMBI 0.5f
#define DURACAO_ESTADO_PORTAO 4.0f

static int adicionarKit(JOGO *jogo, KIT kit)
{
    KIT *novo = realloc(
        jogo->kits,
        (jogo->quantidadeKits + 1) * sizeof(KIT)
    );

    if (novo == NULL)
        return 0;

    jogo->kits = novo;
    jogo->kits[jogo->quantidadeKits] = kit;
    jogo->quantidadeKits++;

    return 1;
}

static int adicionarAbrigo(JOGO *jogo, ABRIGO abrigo)
{
    ABRIGO *novo = realloc(
        jogo->abrigos,
        (jogo->quantidadeAbrigos + 1) * sizeof(ABRIGO)
    );

    if (novo == NULL)
        return 0;

    jogo->abrigos = novo;
    jogo->abrigos[jogo->quantidadeAbrigos] = abrigo;
    jogo->quantidadeAbrigos++;

    return 1;
}

static int adicionarZumbi(JOGO *jogo, ZUMBI zumbi)
{
    ZUMBI *novo = realloc(
        jogo->zumbis,
        (jogo->quantidadeZumbis + 1) * sizeof(ZUMBI)
    );

    if (novo == NULL)
        return 0;

    jogo->zumbis = novo;
    jogo->zumbis[jogo->quantidadeZumbis] = zumbi;
    jogo->quantidadeZumbis++;

    return 1;
}

static int adicionarPortao(JOGO *jogo, PORTAO portao)
{
    PORTAO *novo = realloc(
        jogo->portoes,
        (jogo->quantidadePortoes + 1) * sizeof(PORTAO)
    );

    if (novo == NULL)
        return 0;

    jogo->portoes = novo;
    jogo->portoes[jogo->quantidadePortoes] = portao;
    jogo->quantidadePortoes++;

    return 1;
}

static void liberarDadosInternos(JOGO *jogo)
{
    int i;

    if (jogo == NULL)
        return;

    if (jogo->mapa.terreno != NULL) {
        for (i = 0; i < jogo->mapa.linhas; i++)
            free(jogo->mapa.terreno[i]);

        free(jogo->mapa.terreno);
    }

    free(jogo->kits);
    free(jogo->abrigos);
    free(jogo->zumbis);
    free(jogo->portoes);

    jogo->mapa.terreno = NULL;
    jogo->mapa.linhas = 0;
    jogo->mapa.colunas = 0;
    jogo->mapa.temSaida = false;

    jogo->kits = NULL;
    jogo->quantidadeKits = 0;

    jogo->abrigos = NULL;
    jogo->quantidadeAbrigos = 0;

    jogo->zumbis = NULL;
    jogo->quantidadeZumbis = 0;

    jogo->portoes = NULL;
    jogo->quantidadePortoes = 0;
}

/* Converte a primeira linha do arquivo em um tempo inteiro positivo. */
static int lerTempo(const char *linha, int *tempo)
{
    char *fim;
    long valor;

    errno = 0;
    valor = strtol(linha, &fim, 10);

    if (errno != 0 || fim == linha || valor <= 0)
        return 0;

    /* Depois do numero, permite apenas espacos e tabulacoes. */
    while (*fim == ' ' || *fim == '\t' || *fim == '\r' || *fim == '\n')
        fim++;

    if (*fim != '\0')
        return 0;

    *tempo = (int)valor;
    return 1;
}

static void removerQuebraDeLinha(char *linha)
{
    linha[strcspn(linha, "\r\n")] = '\0';
}

/*
 * Adiciona uma linha ao terreno e interpreta seus caracteres.
 * Os elementos moveis sao cadastrados nos vetores de JOGO.
 */

bool processarLinha(JOGO *jogo, const char *linha,
                          int numeroLinha,
                          int *encontrouJogador, int *encontrouSaida)
{
    int coluna;
    int indiceTerreno = numeroLinha;

    for (coluna = 0; coluna < COL; coluna++) {
        char caractere = linha[coluna];
        POSICAO posicao = {numeroLinha, coluna};

        jogo->mapa.terreno[indiceTerreno][coluna] = caractere;

        switch (caractere) {
            case ' ':
            case '#':
                break;

            case 'P':
                if (*encontrouJogador)
                    return false;

                jogo->mapa.posicaoInicial = posicao;
                *encontrouJogador = true;
                jogo->mapa.terreno[indiceTerreno][coluna] = ' ';
                break;

            case 'Z': {
                ZUMBI zumbi = {0};

                zumbi.movimento.posicaoAtual = posicao;
                zumbi.movimento.posicaoAnterior = posicao;
                zumbi.posicaoInicial = posicao;
                zumbi.tempoMovimento = 0.0f;
                zumbi.intervaloMovimento = INTERVALO_ZUMBI;

                if (!adicionarZumbi(jogo, zumbi))
                    return false;

                jogo->mapa.terreno[indiceTerreno][coluna] = ' ';
                break;
            }

            case 'a':
            case 'b':
            case 'c': {
                KIT kit = {0};

                kit.id = jogo->quantidadeKits;
                kit.posicao = posicao;
                kit.estadoKit = KIT_NO_MAPA;

                if (caractere == 'a')
                    kit.tipo = KIT_TIPO_A;
                else if (caractere == 'b')
                    kit.tipo = KIT_TIPO_B;
                else
                    kit.tipo = KIT_TIPO_C;

                if (!adicionarKit(jogo, kit))
                    return false;

                jogo->mapa.terreno[indiceTerreno][coluna] = ' ';
                break;
            }

            case 'A':
            case 'B':
            case 'C': {
                ABRIGO abrigo = {0};

                abrigo.posicao = posicao;

                if (caractere == 'A')
                    abrigo.tipoAceito = KIT_TIPO_A;
                else if (caractere == 'B')
                    abrigo.tipoAceito = KIT_TIPO_B;
                else
                    abrigo.tipoAceito = KIT_TIPO_C;

                if (!adicionarAbrigo(jogo, abrigo))
                    return false;

                jogo->mapa.terreno[indiceTerreno][coluna] = ' ';
                break;
            }

            case 'D': {
                PORTAO portao = {0};

                portao.posicao = posicao;
                portao.estadoPortao = false;
                portao.tempoEstado = 0.0f;
                portao.duracaoEstado = DURACAO_ESTADO_PORTAO;

                if (!adicionarPortao(jogo, portao))
                    return false;

                jogo->mapa.terreno[indiceTerreno][coluna] = ' ';
                break;
            }

            case 'S':
                if (*encontrouSaida)
                    return false;

                jogo->mapa.posicaoSaida = posicao;
                jogo->mapa.temSaida = true;
                *encontrouSaida = true;
                break;

            default:
                fprintf(stderr,
                        "Caractere invalido '%c' na linha %d, coluna %d.\n",
                        caractere, numeroLinha + 1, coluna + 1);
                return false;
        }
    }

    jogo->mapa.terreno[indiceTerreno][COL] = '\0';

    return true;
}

static int alocarTerreno(JOGO *jogo)
{
    int i;

    jogo->mapa.terreno = malloc(LIN * sizeof(char *));

    if (jogo->mapa.terreno == NULL)
        return 0;

    jogo->mapa.linhas = LIN;
    jogo->mapa.colunas = COL;

    for (i = 0; i < LIN; i++) {
        jogo->mapa.terreno[i] = NULL;
    }

    for (i = 0; i < LIN; i++) {
        jogo->mapa.terreno[i] = malloc((COL + 1) * sizeof(char));

        if (jogo->mapa.terreno[i] == NULL)
            return 0;
    }

    return 1;
}

bool carregarMapa(const char *caminhoArquivo, JOGO *jogo)
{
    FILE *arquivo;
    char linha[TAMANHO_LINHA];
    int tempo;
    int encontrouJogador = false;
    int encontrouSaida = false;
    int numeroLinha = 0;

    JOGO novo = {0};

    if (caminhoArquivo == NULL || jogo == NULL)
        return false;

    arquivo = fopen(caminhoArquivo, "r");

    if (arquivo == NULL) {
        fprintf(stderr, "Nao foi possivel abrir o mapa: %s\n",
                caminhoArquivo);
        return false;
    }

    /* A primeira linha contem o tempo limite da fase. */
    if (fgets(linha, sizeof(linha), arquivo) == NULL) {
        fprintf(stderr, "Arquivo de mapa vazio.\n");
        fclose(arquivo);
        return false;
    }

    removerQuebraDeLinha(linha);

    if (!lerTempo(linha, &tempo)) {
        fprintf(stderr, "Tempo invalido na primeira linha do mapa.\n");
        fclose(arquivo);
        return false;
    }

    novo.tempoRestante = (float)tempo;

    /* Aloca previamente o terreno de dimensoes fixas. */
    if (!alocarTerreno(&novo)) {
        fprintf(stderr, "Erro ao alocar terreno.\n");
        goto erro;
    }

    /* Leitura das 20 linhas do mapa. */
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        size_t tamanho;

        removerQuebraDeLinha(linha);
        tamanho = strlen(linha);

        if (numeroLinha >= LIN) {
            fprintf(stderr, "Mapa possui mais de %d linhas.\n", LIN);
            goto erro;
        }

        if (tamanho != COL) {
            fprintf(stderr,
                    "Linha %d possui tamanho incorreto. Esperado: %d.\n",
                    numeroLinha + 1, COL);
            goto erro;
        }

        if (!processarLinha(&novo, linha, numeroLinha, &encontrouJogador, &encontrouSaida)) {
            fprintf(stderr,
                    "Erro ao processar a linha %d do mapa.\n",
                    numeroLinha + 1);
            goto erro;
        }

        numeroLinha++;
    }

    if (ferror(arquivo)) {
        fprintf(stderr, "Erro durante a leitura do arquivo.\n");
        goto erro;
    }

    /* Verifica se foram lidas exatamente 20 linhas. */
    if (numeroLinha != LIN) {
        fprintf(stderr,
                "Mapa deve possuir exatamente %d linhas.\n", LIN);
        goto erro;
    }

    if (!encontrouJogador) {
        fprintf(stderr, "O mapa nao possui posicao inicial (P).\n");
        goto erro;
    }

    if (!encontrouSaida) {
        fprintf(stderr, "O mapa nao possui ponto de evacuacao (S).\n");
        goto erro;
    }

    /* Inicializacao basica do jogador. */
    novo.jogador.movimento.posicaoAtual = novo.mapa.posicaoInicial;
    novo.jogador.movimento.posicaoAnterior = novo.mapa.posicaoInicial;
    novo.jogador.posicaoInicial = novo.mapa.posicaoInicial;

    novo.jogador.vida = 3;
    novo.jogador.pontuacao = 0;
    novo.jogador.topo = -1;

    fclose(arquivo);

    /* Transfere os dados carregados para o jogo. */
    *jogo = novo;

    return true;

erro:
    fclose(arquivo);
    liberarDadosInternos(&novo);
    return false;
}

void liberarDadosMapa(JOGO *jogo)
{
    liberarDadosInternos(jogo);
}