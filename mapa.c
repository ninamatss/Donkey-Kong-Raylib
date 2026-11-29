#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "mapa.h"
#include "jogador.h"

int carregaMapa(const char *arquivo, char mapa[LIN][COL + 1]){
    FILE *m = fopen(arquivo, "r"); // Abre o arquivo para leitura ("r"). Se nao achar, fopen devolve NULL.
    int i,j;
    int c = ' '; // fgetc so devolve inteiros, entao precisamos de um inteiro para armazenar o caractere lido do arquivo

    if(m == NULL){
        printf("Erro ao abrir o arquivo!\n");
        return 0;
    }

    for(i=0; i<LIN; i++){
        for(j=0; j<COL; j++){
            if(c != FDA && c != '\n'){ //so le se a linha e o arquivo ainda nao acabaram
                c = fgetc(m); // Le um caractere do arquivo
            }
            if(c == FDA || c == '\n'){ // final do arquivo ou final da linha
                mapa[i][j] = ' ';      // completa com espaco
            }
            else{
                mapa[i][j] = c;
            }
        } //fecha o for das colunas

        mapa[i][COL] = '\0'; //fecha a string da linha

        while(c != '\n' && c != FDA){ //descarta o que sobrou da linha
            c = fgetc(m);
        }
        if(c == '\n'){
            c = ' '; //a proxima linha volta a ler normalmente
        }
    } //fecha o for das linhas

    fclose(m); //fecha o arquivo
    return 1;
}

 void imprimeMapa (int playerLinha, int playerColuna, char mapa[LIN][COL + 1]){
        int i, j;
        for (i=0; i<LIN; i++){
            for (j=0; j<COL; j++){ 
                if ((i == playerLinha) && (j == playerColuna)){
                    printf ("P");}
                else{
                    printf("%c", mapa[i][j]);
                }
        }
        printf ("\n"); }
    }

    int limite (int l, int c){
    return (l >= 0 && l < LIN && c >= 0 && c < COL); //retorna 1 se estiver dentro do mapa e 0 se estiver fora
}

// Sobe: jogador precisa estar sobre 'S'; vai para o primeiro 'D' acima na mesma coluna
int subidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]){
    int i;
    if (mapa[player->linhaJog][player->colunaJog] != 'S'){
        return 0; // nao esta sobre uma escada de subida
    }
    for (i = player->linhaJog - 1; i >= 0; i--){
        if (mapa[i][player->colunaJog] == 'D'){
            player->linhaJog = i;
            return 1; // subiu com sucesso
        }
    }
    return 0; // nao ha D acima
}

// Desce: jogador precisa estar sobre 'D'; vai para o primeiro 'S' abaixo na mesma coluna
int descidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]){
    int i;
    if (mapa[player->linhaJog][player->colunaJog] != 'D'){
        return 0;
    }
    for (i = player->linhaJog + 1; i < LIN; i++){
        if (mapa[i][player->colunaJog] == 'S'){
            player->linhaJog = i;
            return 1;
        }
    }
    return 0;
}

int ehEscada(char mov){
    return (mov== 'H' || mov == 's' || mov == 'S' || mov == 'D' || mov == 'd');
}