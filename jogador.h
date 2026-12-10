#ifndef JOGADOR_H // protecao contra inclusao repetida: se JOGADOR_H ainda nao existe
#define JOGADOR_H // define agora e le o resto do arquivo

#include <stdio.h>
#include "mapa.h"// traz LIN E COL
  
#define JOGADOR_ATIVO 1//estado do jogador, se ele esta vivo ou morto
#define JOGADOR_MORTO 0 //estado do jogador, se ele esta vivo ou morto
#define ALTURA_PULO 1   // quantas casas o gato sobe no pulo
#define TEMPO_NO_AR 0.35f  // quanto tempo ele fica la em cima antes de cair
#define INTERVALO_QUEDA 0.08f  // tempo para cair cada casa (menor = cai mais rapido)

typedef struct{
    int linhaJog, colunaJog; //posicao no mapa (linha e coluna)
    int estado;   //JOGADOR_ATIVO ou JOGADOR_MORTO
    double tempo; //tempo de jogo em segundos (o ranking e por tempo)
    int direcao;  //pra onde o gato esta virado: -1 esquerda, +1 direita
    int andando; //1 enquanto anda (usa a animacao de correr), 0 parado
    int noAr;   //1 enquanto esta pulando ou caindo
    float tempoAr;  //cronometro do pulo
}JOGADOR;


void movimentoJogador (JOGADOR *player, char mov, char mapa [LIN][COL + 1]);
int encontraJogador (char mapa[LIN][COL + 1], JOGADOR *player);
int subidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]);
int descidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]);
int iniciaPulo (JOGADOR *player, char mapa[LIN][COL + 1]);
void atualizaPulo (JOGADOR *player, char mapa[LIN][COL + 1], float dt);

#endif // fim da protecao contra inclusao repetida
