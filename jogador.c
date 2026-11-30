#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "jogador.h"
#include "mapa.h"


// Retorna 1 se o jogador pode ir para a posicao (l, c)
int podeAndar(char mapa[LIN][COL + 1], int l, int c){
    int pode = 0; // comeca como "nao pode"

    if (limite(l, c) && limite(l + 1, c)){          // dentro do mapa
        if (mapa[l][c] != 'Z'){                     // nao atravessa plataforma
            if (mapa[l + 1][c] == 'Z' || mapa[l + 1][c] == 'H'){ // tem apoio
                pode = 1;
            }
        }
    }

    return pode;
}

// Faz o movimento horizontal do jogador.
void movimentoJogador (JOGADOR *player, char mov, char mapa [LIN][COL + 1]){
    switch (mov){ // escolhe a direcao de acordo com a tecla
        case 'A': case 'a': // esquerda (maiuscula ou minuscula)
            // testa a mesma linha, uma coluna antes
            if (podeAndar(mapa, player->linhaJog, player->colunaJog - 1)){
                player->colunaJog--; // anda uma coluna para a esquerda
            }
            break; // sai do switch
        case 'D': case 'd': // direita (maiuscula ou minuscula)
            // testa a mesma linha, uma coluna depois
            if (podeAndar(mapa, player->linhaJog, player->colunaJog + 1)){
                player->colunaJog++; // anda uma coluna para a direita
            }
            break;
    } // qualquer outra tecla nao move o jogador
}



// Procura a posicao inicial do jogador (letra P) no mapa.
// Retorna 1 se encontrou e 0 se nao encontrou.
int encontraJogador (char mapa[LIN][COL + 1], JOGADOR *player){
    int i, j;
    for (i=0; i<LIN; i++){
        for (j=0; j<COL; j++){
            if (mapa[i][j] == 'P'){
                player->linhaJog = i;
                player->colunaJog = j;
                mapa[i][j] = ' '; //apaga o jogador do mapa e permite que ele se movimente
                return 1;
            }
        }
    }
    return 0;
}


