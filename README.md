# Resident Evil: Supply Run

Projeto desenvolvido em linguagem C para a disciplina de **Programação de Computadores II**, utilizando a biblioteca gráfica **Raylib**.

## 1. Sobre o projeto

Resident Evil: Supply Run é um jogo de exploração e gerenciamento de recursos inspirado na franquia Resident Evil. O jogador assume o papel de um entregador que precisa percorrer diferentes cenários, coletar kits médicos e transportá-los até os abrigos correspondentes, enquanto enfrenta obstáculos, administra o tempo disponível e evita zumbis.

O jogo é organizado em fases consecutivas, cujos mapas são carregados a partir de arquivos externos. Cada mapa define a disposição dos elementos do cenário, como paredes, caminhos, jogador, kits, abrigos, zumbis, portões e saída.

## 2. Requisitos

Para compilar e executar o projeto, são necessários:

- Sistema operacional Windows;
- Compilador GCC;
- Biblioteca Raylib;
- Ambiente MSYS2 com o terminal UCRT64.

## 3. Instalação da Raylib

A biblioteca Raylib é necessária para compilar e executar o jogo. Sua instalação no Windows é realizada por meio do ambiente MSYS2.

### 3.1. Instalação do MSYS2

1. Acesse o site oficial: https://www.msys2.org/.
2. Baixe o instalador do MSYS2.
3. Execute o instalador e siga as instruções apresentadas.
4. Após a instalação, abra o terminal **MSYS2 UCRT64**.

### 3.2. Instalação do GCC e da Raylib

No terminal MSYS2 UCRT64, execute os comandos:

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc
pacman -S mingw-w64-ucrt-x86_64-raylib
```

Aguarde a conclusão da instalação dos pacotes.

### 3.3. Configuração da DLL

Após instalar a Raylib, localize o arquivo `libraylib.dll`, normalmente encontrado no diretório:

`C:\msys64\ucrt64\bin\libraylib.dll`

Copie esse arquivo e cole-o na pasta principal do jogo, no mesmo diretório em que ficará o executável `ResidentEvil.exe`.

Essa etapa é necessária para que o Windows encontre a biblioteca Raylib durante a execução do programa.

## 4. Compilação

1. Abra o terminal **MSYS2 UCRT64**.
2. Acesse a pasta principal do projeto utilizando o comando `cd`.
3. Execute o comando abaixo:

```bash
gcc -Iinclude source/*.c -o ResidentEvil.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

O comando compila os arquivos `.c` localizados na pasta `source`, utiliza os cabeçalhos da pasta `include` e vincula as bibliotecas necessárias para o funcionamento da Raylib.

Se não houver erros, o arquivo `ResidentEvil.exe` será gerado na pasta principal do projeto.

## 5. Execução

Antes de executar o jogo, verifique se os seguintes elementos estão presentes na pasta principal:

- `ResidentEvil.exe`;
- `libraylib.dll`;
- Pasta `assets`;
- Pasta `mapas`.

Para executar pelo terminal MSYS2 UCRT64:

```bash
./ResidentEvil.exe
```

Também é possível iniciar o jogo diretamente pelo arquivo `ResidentEvil.exe`, por meio do Explorador de Arquivos do Windows.

**Observação:** execute o programa a partir da pasta principal do projeto, pois os mapas e recursos gráficos são acessados por caminhos relativos.

## 6. Como jogar

### Menus

A navegação pelos menus é realizada pelas seguintes teclas:

| Tecla | Ação |
|---|---|
| W ou ↑ | Selecionar opção anterior |
| S ou ↓ | Selecionar próxima opção |
| ESPAÇO | Confirmar a opção selecionada (SIM) |
| ESC | Voltar ou cancelar (NÃO) |

No menu inicial, é possível iniciar uma nova partida, carregar um jogo salvo ou sair. Antes de uma nova partida, o jogador pode selecionar um personagem.

Durante a partida, a tecla ESC permite acessar o menu de pausa.

### Objetivo do jogo

O jogador deve coletar kits médicos e entregá-los nos abrigos compatíveis. A mochila possui capacidade limitada a três itens e utiliza o princípio LIFO (*Last In, First Out*), no qual o último item coletado é o primeiro que pode ser retirado.

É necessário evitar os zumbis, observar os portões de contenção e administrar o tempo disponível em cada fase.

A conclusão das entregas necessárias libera a saída do mapa e permite avançar para a próxima fase. Caso o tempo se esgote, o jogador perde uma vida e a fase é reiniciada. A perda de todas as vidas encerra a partida.

## 7. Salvamento

O jogo permite salvar o progresso e carregar uma partida anteriormente armazenada. Os dados são gravados em arquivo binário, identificado como `save.bin`.

O arquivo de salvamento é gerado pelo próprio programa durante a execução.

## 8. Organização do projeto

```text
ResidentEvil-SupplyRun/
│
├── source/
│   ├── main.c
│   ├── jogo.c
│   ├── mapa.c
│   ├── jogador.c
│   ├── kits.c
│   ├── zumbis.c
│   ├── interface.c
│   ├── menu.c
│   ├── eventos.c
│   ├── fase.c
│   ├── colisao.c
│   └── save.c
│
├── include/
│   ├── tipos.h
│   ├── jogo.h
│   ├── mapa.h
│   ├── jogador.h
│   ├── kits.h
│   ├── zumbis.h
│   ├── interface.h
│   ├── menu.h
│   ├── eventos.h
│   ├── fase.h
│   ├── colisao.h
│   ├── save.h
│   └── logica.h
│
├── assets/
│   ├── personagens/
│   └── kits/
│
├── mapas/
│   ├── mapa1.txt
│   └── mapa2.txt
│
├── saves/
│
└── README.md
```

A estrutura acima apresenta os principais diretórios e arquivos do projeto. O diretório `saves` é utilizado para armazenar os dados das partidas salvas.
