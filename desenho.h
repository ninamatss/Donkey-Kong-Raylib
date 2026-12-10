#ifndef DESENHO_H  // protecao contra inclusao repetida
#define DESENHO_H // define agora e le o resto do arquivo

#include "raylib.h" // pro tipo Texture2D (imagem carregada)
#include "mapa.h" // traz LIN e COL
#include "ranking.h" // traz a struct TIPO_PLACAR
#include "jogador.h" // traz a struct JOGADOR
#include "inimigo.h" // traz a struct INIMIGO

#define TAM_CELULA 22 // tamanho de cada casa, em pixels

// imagens do jogo. cada PNG e uma tira com os quadros da animacao um do lado do outro
typedef struct {
    Texture2D gatoParado;  // gato parado
    Texture2D gatoCorrendo; // gato andando
    Texture2D ratoBranco; // ratos de numero par
    Texture2D ratoCanela; // ratos de numero impar
    Texture2D peixe; // fica no lugar da porta (F)
} SPRITES;

void carregaSprites(SPRITES *s);  // carrega os PNGs (depois do InitWindow)
void descarregaSprites(SPRITES *s);// libera as imagens (antes do CloseWindow)
void desenhaJogo(char mapa[LIN][COL + 1], JOGADOR player, INIMIGO enemy[], int quantosIni,
                 SPRITES *s, float tempoAnimacao);// desenha o mapa, os inimigos e o jogador
void desenhaTempoFase(int fase, double tempo);// escreve a fase atual e o tempo de jogo no canto superior esquerdo
void desenhaMenu(const char *titulo, const char *opcoes[], int qtdeOpcoes, int selecionada);// desenha um menu centralizado com titulo e opcoes, destacando a selecionada
void desenhaRanking(TIPO_PLACAR ranking[], int qtdeRegistros);// desenha a tela de ranking com os resultados salvos
void desenhaFim(int venceu, double tempo, int entrouRanking);// desenha a tela de vitoria ou de game over
void desenhaNome(const char *nome);// desenha a tela para digitar o nome do jogador

#endif // fim da protecao contra inclusao repetida