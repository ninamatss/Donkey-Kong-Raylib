#ifndef INIMIGO_H  // protecao contra inclusao repetida: se INIMIGO_H ainda nao existe
#define INIMIGO_H // define agora e le o resto do arquivo

#include "mapa.h" //traz linhas e colunas do mapa

typedef struct{
    int linhaIni, colunaIni; //linhas e colunas da matriz 
    int direcao; //  -1 esquerda +1 direita 
}INIMIGO;

int contarInimigos(char mapa[LIN][COL + 1]);
void moveInimigo(INIMIGO *enemy, char mapa[LIN][COL + 1]);
int encontraInimigo(char mapa[LIN][COL + 1], int quantosIni, INIMIGO enemy[]);
int bateuInimigo(int linhaJog, int colunaJog, INIMIGO enemy[], int quantosIni);

#endif // fim da protecao contra inclusao repetida