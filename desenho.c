#include "raylib.h"
#include "desenho.h"
#define TAM_FONTE_INFO 20   // tamanho da fonte do texto de tempo e fase
#define MARGEM_INFO 10      // distancia do texto ate a borda da janela
#define TAM_FONTE_TITULO 40       // tamanho da fonte do titulo dos menus
#define TAM_FONTE_OPCAO 25        // tamanho da fonte das opcoes dos menus
#define DISTANCIA_TITULO 80       // espaco entre o titulo e a primeira opcao
#define ESPACO_OPCOES 40          // espaco vertical entre uma opcao e outra

void desenhaJogo(char mapa[LIN][COL + 1], int linhaJog, int colunaJog){
    int i, j, t = TAM_CELULA;
    for (i = 0; i < LIN; i++){
        for (j = 0; j < COL; j++){
            int x = j * t, y = i * t; // coluna vira x, linha vira y
            char c = mapa[i][j];
            if (c == 'Z') DrawRectangle(x, y, t, t - 4, MAROON); // plataforma
            if (ehEscada(c)){                                    // escada
                DrawRectangle(x + 4, y, 2, t, SKYBLUE);
                DrawRectangle(x + t - 6, y, 2, t, SKYBLUE);
                DrawRectangle(x + 4, y + t/2, t - 8, 2, SKYBLUE);
            }
            if (c == 'E') DrawCircle(x + t/2, y + t/2, t/2 - 2, ORANGE); // inimigo
            if (c == 'F') DrawRectangle(x + 3, y, t - 6, t, GREEN);      // porta
        }
    }
    // jogador
    DrawRectangle(colunaJog * t + 3, linhaJog * t + 2, t - 6, t - 2, BLUE);
}

// Escreve a fase atual e o tempo decorrido no canto superior esquerdo
void desenhaTempoFase(int fase, float tempo)
{
    DrawText(TextFormat("Fase: %d", fase), MARGEM_INFO, MARGEM_INFO, TAM_FONTE_INFO, WHITE);
    DrawText(TextFormat("Tempo: %.1f s", tempo), MARGEM_INFO, MARGEM_INFO + TAM_FONTE_INFO + 5, TAM_FONTE_INFO, WHITE);
}

// Desenha um menu centralizado: um titulo e uma lista de opcoes.
// A opcao selecionada aparece em amarelo e as outras em cinza.
void desenhaMenu(const char *titulo, const char *opcoes[], int qtdeOpcoes, int selecionada){
    int i, y;
    int largura = GetScreenWidth();         // largura da janela, em pixels
    int yTitulo = GetScreenHeight() / 4;    // titulo a um quarto da altura
    Color cor;                              // cor da opcao que esta sendo desenhada

    // MeasureText devolve a largura do texto em pixels; usamos para centralizar
    DrawText(titulo, (largura - MeasureText(titulo, TAM_FONTE_TITULO)) / 2,
             yTitulo, TAM_FONTE_TITULO, WHITE);

    for (i = 0; i < qtdeOpcoes; i++){
        if (i == selecionada){
            cor = YELLOW;   // opcao escolhida no momento
        } else {
            cor = GRAY;     // demais opcoes
        }
        y = yTitulo + DISTANCIA_TITULO + i * ESPACO_OPCOES; // cada opcao uma linha abaixo
        DrawText(opcoes[i], (largura - MeasureText(opcoes[i], TAM_FONTE_OPCAO)) / 2,
                 y, TAM_FONTE_OPCAO, cor);
    }
}