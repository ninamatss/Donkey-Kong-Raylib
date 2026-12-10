#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ranking.h"


// abre o placar.bin e le ate 10 resultados.
// o fread copia os bytes do arquivo direto para o vetor de structs.
// se o arquivo ainda nao existe, o ranking so comeca vazio (devolve 0).
int carregaRanking(const char *arquivo, TIPO_PLACAR ranking[TAM_RANKING]){
    int qtde = 0;
    FILE *placar = fopen(arquivo, "rb");
    if (placar == NULL) {
        return 0;
    }
    qtde = fread(ranking, sizeof(TIPO_PLACAR), TAM_RANKING, placar);
    fclose(placar);
    return qtde; //retorna a quantidade de registros lidos do arquivo
}

// descobre em que posicao (0 a 9) o tempo entraria no ranking.
// o ranking eh por tempo: o menor tempo fica em primeiro.
// devolve -1 se o tempo nao entra entre os 10 melhores.
int posicaoRanking(TIPO_PLACAR ranking[], int qtde, double tempo){
    int pos = 0;
    while (pos < qtde && ranking[pos].tempo <= tempo){ // pula quem foi mais rapido (ou empatou)
        pos++;
    }
    if (pos >= TAM_RANKING){
        return -1; // ficou depois do 10o lugar
    }
    return pos;
}

// coloca o novo resultado na posicao pos e empurra os de baixo uma casa.
// se o ranking ja tinha 10, o ultimo sai da lista.
// qtde vem por referencia porque a quantidade pode aumentar.
void insereRanking(TIPO_PLACAR ranking[], int *qtde, int pos, const char *nome, double tempo){
    int i;
    if (*qtde < TAM_RANKING){
        (*qtde)++; // ainda cabe, a lista cresce
    }
    for (i = *qtde - 1; i > pos; i--){
        ranking[i] = ranking[i - 1]; // desce cada resultado uma posicao
    }
    strncpy(ranking[pos].nome, nome, TAM_NOME - 1);
    ranking[pos].nome[TAM_NOME - 1] = '\0'; // garante o fim da string
    ranking[pos].time = (int)tempo;
    ranking[pos].tempo = tempo;
    ranking[pos].pontuacao = tempo;
}

// grava o ranking no placar.bin, ja ordenado.
// o fwrite faz o contrario do fread: copia o vetor de structs para o arquivo.
// devolve 1 se salvou e 0 se nao conseguiu abrir o arquivo.
int salvaRanking(const char *arquivo, TIPO_PLACAR ranking[], int qtde){
    FILE *placar = fopen(arquivo, "wb");
    if (placar == NULL) {
        printf("Erro ao salvar o placar!\n");
        return 0;
    }
    fwrite(ranking, sizeof(TIPO_PLACAR), qtde, placar);
    fclose(placar);
    return 1;
}