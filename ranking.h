#ifndef RANKING_H // protecao contra inclusao repetida: se RANKING_H ainda nao existe
#define RANKING_H // define agora e le o resto do arquivo

#include<stdio.h>
#include<stdlib.h>

#define TAM_NOME 20 // tamanho do nome do jogador (incluindo o '\0')
#define TAM_RANKING 10 //placar guarda os 10 melhores

typedef struct {
    char nome[TAM_NOME];
    int time; // tempo em segundos, inteiro
    double tempo; // tempo em segundos
    double pontuacao; // valor usado para ordenar: o proprio tempo
}TIPO_PLACAR;

int carregaRanking(const char *arquivo, TIPO_PLACAR ranking[TAM_RANKING]);
int posicaoRanking(TIPO_PLACAR ranking[], int qtde, double tempo);
void insereRanking(TIPO_PLACAR ranking[], int *qtde, int pos, const char *nome, double tempo);
int salvaRanking(const char *arquivo, TIPO_PLACAR ranking[], int qtde);

#endif // fim da protecao contra inclusao repetida
 