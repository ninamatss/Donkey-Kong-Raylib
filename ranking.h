#include<stdio.h>
#include<stdlib.h>

#ifndef RANKING_H
#define RANKING_H

#define TAM_NOME 20
#define TAM_RANKING 10 //placar guarda os 10 melhores

typedef struct {
    char nome[TAM_NOME];
    int pontos;
    double tempo;
    double pontuacao; // pontos / tempo
}TIPO_PLACAR;

int registraRanking(const char *arquivo, TIPO_PLACAR ranking[TAM_RANKING]);

#endif
 