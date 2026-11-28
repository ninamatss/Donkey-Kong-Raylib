#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "inimigo.h"
#include "mapa.h"

int contarInimigos(char mapa[LIN][COL + 1]){
    int i, j;
    int qtdeInimigos = 0;
    for(i=0; i<LIN; i++){
        for(j=0; j<COL; j++){
            if (mapa[i][j] == 'E'){
                qtdeInimigos++;
            }
        }
    }
    return qtdeInimigos;
}

int encontraInimigo (char mapa[LIN][COL + 1], int quantosIni, INIMIGO enemy[]){
    int i, j;
    int contador = 0; //para percorrer o vetor de inimigos

        for(i=0; i<LIN; i++){
            for(j=0; j<COL; j++){
                if ((mapa[i][j] == 'E') && (contador < quantosIni)) {
                    enemy[contador].linhaIni = i;
                    enemy[contador].colunaIni = j;
                    if (contador % 2 == 0) { //para definir a direcao do inimigo, alternando entre esquerda e direita
                        enemy[contador].direcao = 1; // Direção para a direita
                    } else {
                        enemy[contador].direcao = -1; // Direção para a esquerda
                    }
                    contador++;
                }
            }
        }
        return contador; //retorna a quantidade de inimigos encontrados
    }

//ai chamamos essa funcao dentro de um laço for para cada inimigo, passando o endereco do inimigo e o mapa, para que ele se mova de acordo com a direcao definida
void moveInimigo(INIMIGO *enemy, char mapa[LIN][COL + 1]){
    if  (limite(enemy->linhaIni + 1, enemy->colunaIni + enemy->direcao) &&
        (limite(enemy->linhaIni, enemy->colunaIni + enemy->direcao)) &&
        (mapa[enemy->linhaIni][enemy->colunaIni + enemy->direcao] == ' ') && 
        (mapa[enemy->linhaIni + 1][enemy->colunaIni + enemy->direcao] == 'Z')) { //confere se está vazio e se tem plataforma embaixo e se esta dentro do mapa
        // Move o inimigo na direção atual
        mapa[enemy->linhaIni][enemy->colunaIni] = ' '; // Limpa a posição atual
        enemy->colunaIni += enemy->direcao; // Atualiza a coluna do inimigo
        mapa[enemy->linhaIni][enemy->colunaIni] = 'E'; // Coloca o inimigo na nova posição
    } else {
        // Inverte a direção do inimigo
        enemy->direcao *= -1;
    }
    
}

// se o jogador estiver na mesma posição que algum inimigo, retorna 1, caso contrário retorna 0
int bateuInimigo(int linhaJog, int colunaJog, INIMIGO enemy[], int quantosIni)
{
    int i;
    for (i = 0; i < quantosIni; i++)
    {
        if (enemy[i].linhaIni == linhaJog && enemy[i].colunaIni == colunaJog)
        {
            return 1; // Jogador bateu em um inimigo
        }
    }
    return 0; // Jogador não bateu em nenhum inimigo
}


