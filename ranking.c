#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"

int registraRanking(const char *arquivo, REGISTRO ranking[TAM_RANKING]){
    int qtde = 0;
    FILE *placar = fopen(arquivo, "rb");
    if (placar == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 0;
    }
    qtde = fread(ranking, sizeof(REGISTRO), TAM_RANKING, placar);
    fclose(placar);
    return qtde; //retorna a quantidade de registros lidos do arquivo
}