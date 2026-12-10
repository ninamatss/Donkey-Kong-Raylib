#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mapa.h"

int carregaMapa(const char *arquivo, char mapa[LIN][COL + 1]){
    FILE *m = fopen(arquivo, "r"); // Abre o arquivo para leitura. Se nao achar, fopen devolve NULL.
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

int limite (int l, int c){
    return (l >= 0 && l < LIN && c >= 0 && c < COL); //retorna 1 se estiver dentro do mapa e 0 se estiver fora
}

int ehEscada(char c){ // so verifica se o caractere eh uma escada (S, D ou H)
    return (c == 'H' || c == 'S' || c == 'D');
}