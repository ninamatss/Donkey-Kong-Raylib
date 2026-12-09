#include "raylib.h"
#include "desenho.h"
#define TAM_FONTE_INFO 20   // tamanho da fonte do texto de tempo e fase
#define MARGEM_INFO 10      // distancia do texto ate a borda da janela
#define TAM_FONTE_TITULO 40       // tamanho da fonte do titulo dos menus
#define TAM_FONTE_OPCAO 25        // tamanho da fonte das opcoes dos menus
#define DISTANCIA_TITULO 80       // espaco entre o titulo e a primeira opcao
#define ESPACO_OPCOES 40          // espaco vertical entre uma opcao e outra

#define TAM_FONTE_RANKING 22      // tamanho da fonte das linhas do ranking
#define TOPO_RANKING 60           // altura do titulo da tela de ranking
#define INICIO_LISTA 140          // altura da primeira linha da lista
#define ESPACO_RANKING 36         // distancia entre uma linha e outra da lista
#define COLUNA_POSICAO 120        // onde fica o numero da posicao (1., 2., ...)
#define COLUNA_NOME 170           // onde comeca o nome
#define COLUNA_TEMPO 430          // onde fica o tempo
#define DISTANCIA_RODAPE 60       // distancia do aviso "ENTER para voltar" ate o fim da tela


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

// Mostra a lista dos melhores tempos: posicao, nome e tempo de cada um.
// Se ainda nao tem ninguem no placar, avisa isso no lugar da lista.
void desenhaRanking(TIPO_PLACAR ranking[], int qtdeRegistros){
    int i, y;
    int largura = GetScreenWidth();
    const char *titulo = "RANKING";
    const char *rodape = "ENTER para voltar";

    // titulo centralizado
    DrawText(titulo, (largura - MeasureText(titulo, TAM_FONTE_TITULO)) / 2,
             TOPO_RANKING, TAM_FONTE_TITULO, WHITE);

    if (qtdeRegistros == 0) {
        DrawText("Nenhum resultado ainda", COLUNA_NOME, INICIO_LISTA, TAM_FONTE_RANKING, GRAY);
    }

    // uma linha para cada resultado salvo
    for (i = 0; i < qtdeRegistros; i++){
        y = INICIO_LISTA + i * ESPACO_RANKING;
        DrawText(TextFormat("%d.", i + 1), COLUNA_POSICAO, y, TAM_FONTE_RANKING, YELLOW);
        DrawText(ranking[i].nome, COLUNA_NOME, y, TAM_FONTE_RANKING, WHITE);
        DrawText(TextFormat("%.1f s", ranking[i].tempo), COLUNA_TEMPO, y, TAM_FONTE_RANKING, WHITE);
    }

    // aviso no rodape, centralizado
    DrawText(rodape, (largura - MeasureText(rodape, TAM_FONTE_OPCAO)) / 2,
             GetScreenHeight() - DISTANCIA_RODAPE, TAM_FONTE_OPCAO, GRAY);
}