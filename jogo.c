// jogo.c
// Arquivo principal do jogo. Aqui a gente abre a janela, controla em que
// tela o jogo esta (menu, partida ou pausa) e chama as funcoes dos outros arquivos.

#include <stdio.h>     
#include <stdlib.h>    
#include "ranking.h"    // placar
#include "inimigo.h"    // inimigos
#include "jogador.h"    // jogador
#include "mapa.h"       // leitura do mapa e escadas
#include "raylib.h"   
#include "desenho.h"  

#define LIN 30                  // o mapa tem 30 linhas
#define COL 30                  // e 30 colunas
#define FDA EOF                 // final do arquivo
#define INTERVALO_INIMIGO 0.4f  // de quanto em quanto tempo os inimigos andam (maior = mais lentos)
#define INTERVALO_JOGADOR 0.09f // de quanto em quanto tempo o jogador anda segurando a tecla (menor = mais rapido)
#define PRIMEIRA_FASE 1         // o jogo sempre comeca na fase 1
#define TAM_ARQUIVO 20          // espaco para o nome do arquivo, tipo "mapa1.txt"

// Em que tela o jogo esta. A cada quadro o laco olha isso e decide o que fazer.
#define ESTADO_MENU 0           // menu inicial
#define ESTADO_JOGANDO 1        // jogando
#define ESTADO_PAUSADO 2        // pausado
#define ESTADO_RANKING 3        // tela de ranking

// Posicao de cada opcao nos menus (0 e a primeira da lista)
#define QTDE_OPCOES 3           // os dois menus tem 3 opcoes
#define OPCAO_NOVO_JOGO 0       // menu inicial
#define OPCAO_RANKING 1         // menu inicial
#define OPCAO_CONTINUAR 0       // menu de pausa
#define OPCAO_VOLTAR_MENU 1     // menu de pausa
#define OPCAO_SAIR 2            // "Sair" e a ultima nos dois menus

// carrega o mapa da fase e coloca o jogador e os inimigos no lugar
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni);
// troca a opcao marcada no menu quando a pessoa aperta cima ou baixo
int navegaMenu(int selecionada, int qtdeOpcoes);

int main()
{
    JOGADOR player;
    player.linhaJog = -1;   // -1 significa "ainda nao achamos o jogador no mapa"
    player.colunaJog = -1;

    int i;                          // contador do for dos inimigos
    char mapa[LIN][COL + 1];        // o mapa; o +1 e para o '\0' no fim de cada linha
    TIPO_PLACAR ranking[TAM_RANKING]; // os resultados do placar (struct pedida no enunciado)
    int qtdeRegistros = 0;          // quantos registros vieram do arquivo
    int quantosIni = 0;             // quantos inimigos tem na fase
    int morreu = 0;                 // vira 1 quando o jogador encosta em um inimigo
    float tempoInimigo = 0;         // cronometro que controla o passo dos inimigos
    float tempoJogo = 0;            // o tempo que aparece na tela
    float tempoJogador = 0;         // cronometro do passo do jogador com a tecla segurada
    int fase = PRIMEIRA_FASE;       // fase atual
    INIMIGO *enemy = NULL;          // vetor de inimigos; o tamanho depende do mapa

    int estado = ESTADO_MENU;       // o jogo abre no menu
    int selecionada = 0;            // opcao marcada em amarelo no menu
    int sair = 0;                   // vira 1 quando a pessoa escolhe "Sair"

    // os textos que aparecem em cada menu
    const char *opcoesMenu[QTDE_OPCOES] = {"Novo jogo", "Ranking", "Sair"};
    const char *opcoesPausa[QTDE_OPCOES] = {"Continuar", "Voltar ao menu", "Sair"};

    // Ja carregamos a fase 1 aqui para conferir se o mapa existe.
    // Passamos os enderecos (&) porque a funcao precisa mudar essas variaveis.
    if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
        printf("Erro ao carregar a primeira fase!\n");
        return 1; // sem mapa nao tem como jogar
    }

    // Le o placar que ja estava salvo. Se o placar.bin nao existir,
    // a funcao devolve 0 e o ranking so comeca vazio.
    qtdeRegistros = registraRanking("placar.bin", ranking);

    // O que cada letra do mapa significa:
    // P Posicao inicial do jogador
    // E Inimigos (1 ou mais)
    // Z Plataformas
    // S Subida de escada
    // D Descida de escada
    // F Porta (Final da Fase)
    // H Escada (Nenhum efeito apenas sprite visual)

    // a janela tem exatamente o tamanho do mapa
    InitWindow(COL * TAM_CELULA, LIN * TAM_CELULA, "Donkey Kong");
    SetTargetFPS(60); // 60 quadros por segundo

    // Laco principal: cada volta e um quadro. Primeiro atualizamos tudo,
    // depois desenhamos. Para quando aperta ESC, fecha a janela ou escolhe "Sair".
    while (!WindowShouldClose() && !sair) {

        // ================= ATUALIZACAO =================

        if (estado == ESTADO_MENU) {
            // ---------- menu inicial ----------
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);

            if (IsKeyPressed(KEY_ENTER)) {
                if (selecionada == OPCAO_NOVO_JOGO) {
                    // jogo novo: volta pra fase 1 e zera os tempos
                    fase = PRIMEIRA_FASE;
                    carregaFase(fase, mapa, &player, &enemy, &quantosIni);
                    tempoJogo = 0;
                    tempoInimigo = 0;
                    estado = ESTADO_JOGANDO;
                }
                else if (selecionada == OPCAO_RANKING) {
                    estado = ESTADO_RANKING; // abre a tela com os melhores tempos
                }
                else if (selecionada == OPCAO_SAIR) {
                    sair = 1; // faz o while parar
                }
            }
        }
        else if (estado == ESTADO_RANKING) {
            // ranking 
            // Essa tela nao tem logica nenhuma: so fica mostrando a lista
            // (quem desenha e o desenhaRanking, la embaixo) ate a pessoa apertar ENTER.
            // Nao da conflito com o ENTER que abriu a tela, porque naquele quadro
            // o programa entrou no bloco do menu, e nao neste.
            if (IsKeyPressed(KEY_ENTER)) {
                estado = ESTADO_MENU;
            }
        }
        else if (estado == ESTADO_PAUSADO) {
            // pausa
            // Aqui a gente nao mexe em nada da partida, entao tudo fica parado
            // e o jogador volta exatamente de onde estava.
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);

            if (IsKeyPressed(KEY_TAB)) {
                estado = ESTADO_JOGANDO; // apertar TAB de novo tambem volta pro jogo
            }
            else if (IsKeyPressed(KEY_ENTER)) {
                if (selecionada == OPCAO_CONTINUAR) {
                    estado = ESTADO_JOGANDO;
                }
                else if (selecionada == OPCAO_VOLTAR_MENU) {
                    estado = ESTADO_MENU;
                    selecionada = 0; // o menu abre com "Novo jogo" marcado
                }
                else if (selecionada == OPCAO_SAIR) {
                    sair = 1;
                }
            }
        }
        else if (estado == ESTADO_JOGANDO) {
            // partida
            if (IsKeyPressed(KEY_TAB)) {
                estado = ESTADO_PAUSADO;
                selecionada = 0; // a pausa abre com "Continuar" marcado
            }
            else {
                // GetFrameTime diz quanto tempo durou o ultimo quadro; somando, temos o tempo total
                tempoJogo += GetFrameTime();

                // escadas: W ou seta pra cima sobe, S ou seta pra baixo desce
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
                    subidaEscada(&player, mapa);            // so funciona em cima de um S
                }
                if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
                    descidaEscada(&player, mapa);           // so funciona em cima de um D
                }
                // Andar para os lados: o primeiro passo e na hora que aperta,
                // e segurando a tecla ele continua andando sozinho.
                if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
                    movimentoJogador(&player, 'a', mapa);   // primeiro passo pra esquerda
                    tempoJogador = 0;                       // zera o cronometro do proximo passo
                }
                else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
                    movimentoJogador(&player, 'd', mapa);   // primeiro passo pra direita
                    tempoJogador = 0;
                }
                else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) ||
                         IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
                    // tecla segurada: da mais um passo cada vez que o cronometro chega no intervalo
                    tempoJogador += GetFrameTime();
                    if (tempoJogador >= INTERVALO_JOGADOR) {
                        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
                            movimentoJogador(&player, 'a', mapa);
                        } else {
                            movimentoJogador(&player, 'd', mapa);
                        }
                        tempoJogador = 0; // comeca a contar de novo
                    }
                }

                // chegou na porta,passa de fase
                if (mapa[player.linhaJog][player.colunaJog] == 'F') {
                    fase++;

                    // se nao existe o proximo mapa, acabaram as fases
                    if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
                        printf("Voce ganhou!\n");
                        break; // sai do while
                    }
                    tempoInimigo = 0; // inimigos da fase nova comecam do zero
                }

                // o jogador andou para cima de um inimigo
                morreu = bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni);

                // Os inimigos nao andam todo quadro (seria rapido demais).
                // Esse cronometro faz eles darem um passo a cada INTERVALO_INIMIGO.
                tempoInimigo += GetFrameTime();

                if (!morreu && tempoInimigo >= INTERVALO_INIMIGO) {
                    for (i = 0; i < quantosIni; i++) {
                        moveInimigo(&enemy[i], mapa); // cada inimigo da um passo
                    }
                    tempoInimigo = 0; // comeca a contar de novo

                    // agora o contrario: algum inimigo andou para cima do jogador
                    morreu = bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni);
                }

                // morreu: volta pra fase 1 com o tempo zerado, como o enunciado pede
                if (morreu) {
                    printf("Voce morreu! Reiniciando o jogo...\n");
                    fase = PRIMEIRA_FASE;
                    carregaFase(fase, mapa, &player, &enemy, &quantosIni);
                    tempoInimigo = 0;
                    tempoJogo = 0;
                }
            }
        }

        // desenho

        BeginDrawing();
        ClearBackground(BLACK);   // limpa o quadro anterior

        if (estado == ESTADO_MENU) {
            desenhaMenu("DONKEY KONG", opcoesMenu, QTDE_OPCOES, selecionada);
        }
        else if (estado == ESTADO_RANKING) {
            // passamos o vetor e quantos resultados ele tem, pra so desenhar os que existem
            desenhaRanking(ranking, qtdeRegistros);
        }
        else {
            // jogando ou pausado, o mapa aparece igual
            desenhaJogo(mapa, player.linhaJog, player.colunaJog);
            desenhaTempoFase(fase, tempoJogo);

            if (estado == ESTADO_PAUSADO) {
                desenhaMenu("PAUSADO", opcoesPausa, QTDE_OPCOES, selecionada); // o menu fica por cima do mapa
            }
        }

        EndDrawing(); // mostra o quadro na tela
    }

    CloseWindow();
    printf("Jogo encerrado!\n");

    free(enemy); // devolve a memoria que pegamos com malloc
    return 0;
}

// le o mapa, acha o jogador e monta o vetor de inimigos.
// O enemy e ponteiro para ponteiro porque a funcao cria um vetor novo
// e precisa trocar o vetor que esta la no main.
// Devolve 1 se deu tudo certo e 0 se algo falhou (por exemplo, o mapa nao existe).
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni){
    char arquivo[TAM_ARQUIVO];
    sprintf(arquivo, "mapa%d.txt", fase); // monta o nome: mapa1.txt, mapa2.txt...

    if (!carregaMapa(arquivo, mapa)) return 0;       // nao achou o arquivo

    if (!encontraJogador(mapa, player)) return 0;    // mapa sem P

    // cada mapa pode ter um numero diferente de inimigos,
    // entao jogamos fora o vetor antigo e criamos um do tamanho certo
    *quantosIni = contarInimigos(mapa);
    free(*enemy);
    *enemy = malloc(*quantosIni * sizeof(INIMIGO));
    if (*enemy == NULL) return 0;                    // faltou memoria

    encontraInimigo(mapa, *quantosIni, *enemy);      // preenche posicao e direcao de cada um
    return 1;
}

// Cuida das setas no menu: sobe ou desce a opcao marcada.
// Se passar da ultima, volta pra primeira (e vice-versa).
// A opcao chega por copia, a funcao muda e devolve o valor novo.
int navegaMenu(int selecionada, int qtdeOpcoes){
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        selecionada--;
        if (selecionada < 0) selecionada = qtdeOpcoes - 1;
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        selecionada++;
        if (selecionada >= qtdeOpcoes) selecionada = 0;
    }
    return selecionada;
}