#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
}// 1 se tem algo embaixo que segura o gato (plataforma ou escada)
int estaNoChao(char mapa[LIN][COL + 1], int l, int c){
    return limite(l + 1, c) && (mapa[l + 1][c] == 'Z' || mapa[l + 1][c] == 'H');
}

// no ar o gato pode ir para qualquer casa que nao seja plataforma
int podeAndarNoAr(char mapa[LIN][COL + 1], int l, int c){
    return limite(l, c) && mapa[l][c] != 'Z';
}

// escolhe a regra certa: no chao precisa de apoio, no ar nao
int podeMover(JOGADOR *player, char mapa[LIN][COL + 1], int c){
    if (player->noAr){
        return podeAndarNoAr(mapa, player->linhaJog, c);
    }
    return podeAndar(mapa, player->linhaJog, c);
}

// Faz o movimento horizontal do jogador.
void movimentoJogador (JOGADOR *player, char mov, char mapa [LIN][COL + 1]){
    switch (mov){ // escolhe a direcao de acordo com a tecla
        case 'A': case 'a': // esquerda (maiuscula ou minuscula)
            player->direcao = -1; // vira o gato pra esquerda
            // testa a mesma linha, uma coluna antes (no chao precisa de apoio, no ar nao)
            if (podeMover(player, mapa, player->colunaJog - 1)){
                player->colunaJog--; // anda uma coluna para a esquerda
            }
            break; // sai do switch
        case 'D': case 'd': // direita (maiuscula ou minuscula)
            player->direcao = 1;  // vira o gato pra direita
            // testa a mesma linha, uma coluna depois (no chao precisa de apoio, no ar nao)
            if (podeMover(player, mapa, player->colunaJog + 1)){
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
                player->estado = JOGADOR_ATIVO; //comeca a fase vivo
                player->direcao = 1;   //comeca virado pra direita
                player->andando = 0; //parado
                player->noAr = 0;  //comeca no chao
                player->tempoAr = 0; //cronometro do pulo comeca zerado
                mapa[i][j] = ' '; //apaga o jogador do mapa e permite que ele se movimente
                return 1;
            }
        }
    }
    return 0;
}

// Sobe: jogador precisa estar sobre 'S'; vai para o primeiro 'D' acima na mesma coluna
int subidaEscada (JOGADOR *player, char mapa[LIN][COL + 1]){
    int i;
    if(player->noAr){
        return 0; // nao pode subir se estiver no ar
    }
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
    if(player->noAr){
        return 0; // nao pode descer se estiver no ar
    }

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

// Comeca o pulo: so funciona se o gato estiver apoiado.
// Sobe ate ALTURA_PULO casas, parando antes de bater numa plataforma.
int iniciaPulo (JOGADOR *player, char mapa[LIN][COL + 1]){
    int subiu = 0;
    if (player->noAr || !estaNoChao(mapa, player->linhaJog, player->colunaJog)){
        return 0;
    }
    while (subiu < ALTURA_PULO && podeAndarNoAr(mapa, player->linhaJog - 1, player->colunaJog)){
        player->linhaJog--;
        subiu++;
    }
    if (subiu > 0){
        player->noAr = 1;
        player->tempoAr = 0;
    }
    return subiu > 0;
}

// Chamada todo quadro. Depois de TEMPO_NO_AR la em cima, o gato cai
// uma casa a cada INTERVALO_QUEDA ate ter apoio embaixo.
void atualizaPulo (JOGADOR *player, char mapa[LIN][COL + 1], float dt){
    if (!player->noAr) return;
    player->tempoAr += dt;
    if (player->tempoAr >= TEMPO_NO_AR){
        if (!estaNoChao(mapa, player->linhaJog, player->colunaJog)){
            player->linhaJog++;  // cai uma casa
            player->tempoAr = TEMPO_NO_AR - INTERVALO_QUEDA;  // proxima casa daqui a INTERVALO_QUEDA
        }
        if (estaNoChao(mapa, player->linhaJog, player->colunaJog)){
            player->noAr = 0; // pousou
        }
    }
}
