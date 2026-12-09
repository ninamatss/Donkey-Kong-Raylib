#include "mapa.h"
#define TAM_CELULA 22 // tamanho de cada casa, em pixels
#include "ranking.h"  // traz a struct TIPO_PLACAR
void desenhaJogo(char mapa[LIN][COL + 1], int linhaJog, int colunaJog);// desenha o mapa inteiro (plataformas, escadas, inimigos, porta) e o jogador
void desenhaTempoFase(int fase, float tempo);// escreve a fase atual e o tempo de jogo no canto superior esquerdo
void desenhaMenu(const char *titulo, const char *opcoes[], int qtdeOpcoes, int selecionada);// desenha um menu centralizado com titulo e opcoes, destacando a selecionada
void desenhaRanking(TIPO_PLACAR ranking[], int qtdeRegistros);// desenha a tela de ranking com os resultados salvos