#ifndef MAPA_H // protecao contra inclusao repetida: se MAPA_H ainda nao existe
#define MAPA_H // define agora e le o resto do arquivo

#include <stdio.h>

//centralizamos as contantes do mapa aqui, e incluimos mapa.h em todos os arquivos que precisam delas 
#define LIN 30
#define COL 30
#define FDA EOF //final do arquivo

int carregaMapa(const char *arquivo, char mapa[LIN][COL + 1]); //le o mapa do arquivo e coloca na matriz mapa, devolve 1 se deu certo e 0 se nao
int limite (int l, int c); //verifica se a posicao l,c esta dentro do mapa, retorna 1 se sim e 0 se nao
int ehEscada(char c); //verifica se eh escada (S, D ou H), devolve 1 se sim e 0 se nao

#endif // fim da protecao contra inclusao repetida