#include <stdio.h>     
#include <stdlib.h>    
#include "ranking.h"    // biblioteca para o ranking
#include "inimigo.h"    // struct e funcoes dos inimigos
#include "jogador.h"    // struct e funcoes do jogador
#include "mapa.h"       // leitura do mapa e escadas
#include "raylib.h"   
#include "desenho.h"  

#define LIN 30                  // quantidade de linhas do mapa
#define COL 30                  // quantidade de colunas do mapa
#define FDA EOF                 // final do arquivo
#define INTERVALO_INIMIGO 0.4f  // controla velocidade dos inimigos
#define PRIMEIRA_FASE 1         // fase em que o jogo comeca
#define TAM_ARQUIVO 20          // tamanho do nome do arquivo do mapa

// estados do jogo (o que o laco principal faz em cada quadro)
#define ESTADO_MENU 0           // menu inicial
#define ESTADO_JOGANDO 1        // partida em andamento
#define ESTADO_PAUSADO 2        // partida congelada, com o menu de pausa

// opcoes dos menus (posicao de cada uma na lista)
#define QTDE_OPCOES 3           // os dois menus tem 3 opcoes
#define OPCAO_NOVO_JOGO 0       // menu inicial
#define OPCAO_RANKING 1         // menu inicial
#define OPCAO_CONTINUAR 0       // menu de pausa
#define OPCAO_VOLTAR_MENU 1     // menu de pausa
#define OPCAO_SAIR 2            // ultima opcao nos dois menus

//carrega o mapa, o jogador e os inimigos de uma fase
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni);
// muda a opcao selecionada de um menu com as teclas de cima e baixo
int navegaMenu(int selecionada, int qtdeOpcoes);

int main()
{
    JOGADOR player;         // cria o jogador
    player.linhaJog = -1;   // valor usado caso o jogador nao seja encontrado
    player.colunaJog = -1;

    int i;                          // contador para percorrer os inimigos
    char mapa[LIN][COL + 1];        // matriz do mapa (+1 para o '\0' de cada linha)
    REGISTRO ranking[TAM_RANKING];  // vetor de registros para o ranking
    int qtdeRegistros = 0;          // quantidade de registros lidos do ranking
    int quantosIni = 0;             // quantidade de inimigos no mapa
    int morreu = 0;                 // vale 1 quando o jogador bate em um inimigo
    float tempoInimigo = 0;         // tempo acumulado desde o ultimo passo dos inimigos
    float tempoJogo = 0;            // tempo desde o inicio do jogo ou da ultima morte
    int fase = PRIMEIRA_FASE;       // numero da fase atual
    INIMIGO *enemy = NULL;          // vetor de inimigos, alocado em carregaFase

    int estado = ESTADO_MENU;       // o jogo abre no menu inicial
    int selecionada = 0;            // opcao destacada no menu aberto
    int sair = 0;                   // vale 1 quando o jogador escolhe "Sair"

    // textos das opcoes de cada menu
    const char *opcoesMenu[QTDE_OPCOES] = {"Novo jogo", "Ranking", "Sair"};
    const char *opcoesPausa[QTDE_OPCOES] = {"Continuar", "Voltar ao menu", "Sair"};

    // carrega a primeira fase; passa enderecos para a funcao alterar as variaveis
    if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
        printf("Erro ao carregar a primeira fase!\n");
        return 1; // sem mapa nao ha jogo
    }

    // le o placar salvo no arquivo binario
    qtdeRegistros = registraRanking("placar.bin", ranking);

    // Significado dos caracteres do mapa:
    // P Posicao inicial do jogador
    // E Inimigos (1 ou mais)
    // Z Plataformas
    // S Subida de escada
    // D Descida de escada
    // F Porta (Final da Fase)
    // H Escada (Nenhum efeito apenas sprite visual)

    // abre a janela com o tamanho exato do mapa
    InitWindow(COL * TAM_CELULA, LIN * TAM_CELULA, "Donkey Kong");
    SetTargetFPS(60); // limita o jogo a 60 quadros por segundo

    // laco principal do jogo: cada repeticao e um quadro
    while (!WindowShouldClose() && !sair) { // ESC, o X da janela ou "Sair" encerram

        tempoJogo += GetFrameTime(); // soma a duracao do ultimo quadro


        if (estado == ESTADO_MENU) {
            // ---------- menu inicial ----------
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);

            if (IsKeyPressed(KEY_ENTER)) {
                if (selecionada == OPCAO_NOVO_JOGO) {
                    // comeca do zero: primeira fase e tempos zerados
                    fase = PRIMEIRA_FASE;
                    carregaFase(fase, mapa, &player, &enemy, &quantosIni);
                    tempoJogo = 0;
                    tempoInimigo = 0;
                    estado = ESTADO_JOGANDO;
                }
                else if (selecionada == OPCAO_RANKING) {
                    // tela de ranking: proximo passo do trabalho
                }
                else if (selecionada == OPCAO_SAIR) {
                    sair = 1; // encerra o laco principal
                }
            }
        }
        else if (estado == ESTADO_PAUSADO) {
        
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);
            
            // menu de pausa 
            // nada do jogo e atualizado aqui, por isso tudo fica congelado
        }

        // teclado (WASD ou setas)
        if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
            subidaEscada(&player, mapa);            // so sobe se estiver em um S
        }
        if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
            descidaEscada(&player, mapa);           // so desce se estiver em um D
        }
        if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
            movimentoJogador(&player, 'a', mapa);   // anda para a esquerda
        }
        if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
            movimentoJogador(&player, 'd', mapa);   // anda para a direita
        }

        // vitoria: o jogador chegou na porta
        if (mapa[player.linhaJog][player.colunaJog] == 'F') {
            fase++; // avanca para a proxima fase

            // se nao conseguir carregar, as fases acabaram
            if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
                printf("Voce ganhou!\n");
                break; // sai do laco principal
            }
            tempoInimigo = 0; // reinicia a contagem dos inimigos
        }

        // colisao: o jogador andou ate um inimigo?
        morreu = bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni);

        // movimento dos inimigos
        tempoInimigo += GetFrameTime(); // soma a duracao do ultimo quadro

        // so move se o jogador esta vivo e o intervalo ja passou
        if (!morreu && tempoInimigo >= INTERVALO_INIMIGO) {
            for (i = 0; i < quantosIni; i++) {
                moveInimigo(&enemy[i], mapa); // cada inimigo anda um passo
            }
            tempoInimigo = 0; // recomeca a contagem

            // um inimigo andou ate o jogador
            morreu = bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni);
        }

        // morte: reinicia o jogo desde a primeira fase
        if (morreu) {
            printf("Voce morreu! Reiniciando o jogo...\n");
            fase = PRIMEIRA_FASE;
            carregaFase(fase, mapa, &player, &enemy, &quantosIni);
            tempoInimigo = 0; // reinicia a contagem dos inimigos
            tempoJogo = 0;    // reinicia o tempo do jogo
        }

        BeginDrawing();           // comeca a desenhar o quadro
        ClearBackground(BLACK);   // apaga o quadro anterior

        if (estado == ESTADO_MENU) {
            desenhaMenu("DONKEY KONG - INF", opcoesMenu, QTDE_OPCOES, selecionada);
        }
        else {
            // jogando ou pausado, o mapa aparece nos dois casos
            desenhaJogo(mapa, player.linhaJog, player.colunaJog);
            desenhaTempoFase(fase, tempoJogo); // texto por cima do mapa

            if (estado == ESTADO_PAUSADO) {
                desenhaMenu("PAUSADO", opcoesPausa, QTDE_OPCOES, selecionada); // por cima de tudo
            }
        }

        EndDrawing();  // mostra o quadro na janela
    }

    CloseWindow(); // fecha a janela
    printf("Jogo encerrado!\n");

    free(enemy); // libera a memoria dos inimigos
    return 0;
}

// Carrega o mapa da fase e posiciona o jogador e os inimigos.
// enemy e um ponteiro para ponteiro, pois a funcao troca o vetor de inimigos.
// Retorna 1 se deu certo e 0 se nao foi possivel carregar.
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni){
    char arquivo[TAM_ARQUIVO];
    sprintf(arquivo, "mapa%d.txt", fase); // monta mapa1.txt, mapa2.txt...

    // le o arquivo; falha se o mapa nao existir
    if (!carregaMapa(arquivo, mapa)) return 0;

    // procura a posicao inicial do jogador
    if (!encontraJogador(mapa, player)) return 0;

    // cada mapa pode ter uma quantidade diferente de inimigos
    *quantosIni = contarInimigos(mapa);
    free(*enemy);                                    // libera o vetor da fase anterior
    *enemy = malloc(*quantosIni * sizeof(INIMIGO));  // aloca o novo vetor
    if (*enemy == NULL) return 0;                    // falha na alocacao

    // guarda a posicao e a direcao de cada inimigo
    encontraInimigo(mapa, *quantosIni, *enemy);
    return 1; // fase carregada com sucesso
}

// Muda a opcao selecionada de um menu com W/S ou as setas.
// Passando do topo vai para a ultima opcao, e da ultima volta ao topo.
// Recebe a opcao atual por copia e retorna a nova.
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