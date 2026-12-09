#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"


// Abre o placar.bin em modo binario ("rb") e le ate 10 resultados.
// O fread copia os bytes do arquivo direto para o vetor de structs.
// Se o arquivo ainda nao existe, o ranking so comeca vazio (devolve 0).
int registraRanking(const char *arquivo, TIPO_PLACAR ranking[TAM_RANKING]){
    int qtde = 0;
    FILE *placar = fopen(arquivo, "rb");
    if (placar == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 0;
    }
    qtde = fread(ranking, sizeof(TIPO_PLACAR), TAM_RANKING, placar);
    fclose(placar);
    return qtde; //retorna a quantidade de registros lidos do arquivo
}