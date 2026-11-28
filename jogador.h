#include <stdio.h>

#define LIN 30
#define COL 30  
#include "mapa.h"

typedef struct{
    int linhaJog, colunaJog; //posicao no mapa, jogador linha e coluna, depois vemos
    int vida;
    int pontos;
    double tempo; // ranking por tempo e pontos eu acho
}JOGADOR;

void movimentoJogador (int *playerLinha, int *playerColuna, char mov,char mapa[LIN][COL + 1]);//para modificar o conteudo do endereco
int encontraJogador (char mapa[LIN][COL + 1], int *jogadorLinha, int *jogadorColuna);
