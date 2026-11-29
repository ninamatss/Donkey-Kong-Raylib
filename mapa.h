#include <stdio.h>

#define LIN 30
#define COL 30
#define FDA EOF //final do arquivo

int carregaMapa(const char *arquivo, char mapa[LIN][COL + 1]);
void imprimeMapa (int jogadorLinha, int jogadorColuna, char mapa[LIN][COL + 1]);
int limite (int l, int c); //verifica se a posicao l,c esta dentro do mapa, retorna 1 se sim e 0 se nao
int descidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]);
int subidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]);