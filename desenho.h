#ifndef DESENHO_H // protecao contra inclusao repetida: se DESENHO_H ainda nao existe
#define DESENHO_H // define agora e le o resto do arquivo

#include "ranking.h"  // traz a struct TIPO_PLACAR
#include "mapa.h"
#define TAM_CELULA 22 // tamanho de cada casa, em pixels

void desenhaJogo(char mapa[LIN][COL + 1], int linhaJog, int colunaJog);// desenha o mapa inteiro (plataformas, escadas, inimigos, porta) e o jogador
void desenhaTempoFase(int fase, double tempo);// escreve a fase atual e o tempo de jogo no canto superior esquerdo
void desenhaMenu(const char *titulo, const char *opcoes[], int qtdeOpcoes, int selecionada);// desenha um menu centralizado com titulo e opcoes, destacando a selecionada
void desenhaRanking(TIPO_PLACAR ranking[], int qtdeRegistros);// desenha a tela de ranking com os resultados salvos
void desenhaFim(int venceu, double tempo, int entrouRanking);// desenha a tela de vitoria ou de game over
void desenhaNome(const char *nome);// desenha a tela para digitar o nome do jogador

#endif // fim da protecao contra inclusao repetida