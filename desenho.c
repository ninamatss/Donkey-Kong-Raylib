#include "desenho.h"  // ja inclui a raylib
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

#define ESPACO_LINHAS_INFO 5      // espaco entre a linha da fase e a do tempo
#define FOLGA_PLATAFORMA 4        // a plataforma e um pouco mais baixa que a casa
#define MARGEM_ESCADA 4           // distancia do trilho da escada ate a borda da casa
#define LARGURA_TRILHO 2          // espessura dos trilhos e do degrau da escada
#define MARGEM_INIMIGO 2          // o circulo do inimigo fica um pouco menor que a casa
#define MARGEM_PORTA 3            // distancia da porta ate as laterais da casa
#define MARGEM_JOGADOR_X 3        // distancia do jogador ate as laterais da casa
#define MARGEM_JOGADOR_Y 2        // distancia do jogador ate o topo da casa

#define LARGURA_CAIXA_NOME 300    // largura da caixa onde o nome aparece
#define ALTURA_CAIXA_NOME 40      // altura da caixa onde o nome aparece
#define MARGEM_TEXTO_CAIXA 8      // distancia do nome ate a borda da caixa
#define ESPESSURA_CAIXA 2         // espessura da borda da caixa

#define TAM_BASE_SPRITE 16        // quanto menor, maiores ficam o gato e os ratos
#define TAM_BASE_PEIXE 40        // tamanho do peixe: quanto maior o numero, menor ele fica (76 = cabe numa casa)
#define TEMPO_QUADRO 0.12f        // quanto tempo cada quadro da animacao aparece (maior = animacao mais lenta)

// imagens que baixamos do itch.io (Carysaurus), ficam na pasta sprites do lado do .exe
#define ARQUIVO_GATO_PARADO "sprites/OrangeTabby-Idle.png"
#define ARQUIVO_GATO_CORRENDO "sprites/OrangeTabby-Run.png"
#define ARQUIVO_RATO_BRANCO "sprites/Rat-White-Walk.png"
#define ARQUIVO_RATO_CANELA "sprites/Rat-Cinnamon-Walk.png"
#define ARQUIVO_PEIXE "sprites/Salmon.png" // peixe que baixamos
#define PEIXE_PARADO 1            // o peixe nao muda de lado, entao a direcao e sempre a mesma


// carrega as imagens. tem que ser depois do InitWindow, senao a raylib nao consegue
void carregaSprites(SPRITES *s){
    s->gatoParado = LoadTexture(ARQUIVO_GATO_PARADO);
    s->gatoCorrendo = LoadTexture(ARQUIVO_GATO_CORRENDO);
    s->ratoBranco = LoadTexture(ARQUIVO_RATO_BRANCO);
    s->ratoCanela = LoadTexture(ARQUIVO_RATO_CANELA);
    s->peixe = LoadTexture(ARQUIVO_PEIXE);
}

// devolve a memoria das imagens, a gente chama antes do CloseWindow
void descarregaSprites(SPRITES *s){
    UnloadTexture(s->gatoParado);
    UnloadTexture(s->gatoCorrendo);
    UnloadTexture(s->ratoBranco);
    UnloadTexture(s->ratoCanela);
    UnloadTexture(s->peixe);
}

// desenha um quadro da animacao na casa (linha, coluna).
// cada PNG e uma tira com os quadros um do lado do outro, e todos sao quadrados,
// entao a altura da imagem e o tamanho de um quadro e largura / altura = quantos quadros tem.
// se a largura nao for multiplo da altura, nao e uma tira: e uma imagem sozinha (tipo o salmao),
// ai a gente usa ela inteira, sem animacao.
// se a direcao for -1 a largura da origem fica negativa e a raylib desenha espelhado,
// assim o bicho vira pro lado que esta andando.
// o desenho fica no meio da casa e com os pes em cima da plataforma.
// tamBase diz quantos px do desenho cabem em uma casa (assim o peixe pode ter tamanho proprio).
// devolve 0 se a imagem nao carregou (tipo se faltar o PNG na pasta)
int desenhaQuadro(Texture2D tira, int linha, int coluna, int direcao, float tempoAnimacao, int tamBase){
    int larguraQuadro, alturaQuadro, qtdeQuadros, quadro;
    float larguraTela, alturaTela;
    Rectangle origem, destino;

    if (tira.id == 0) return 0; // sem imagem, nao desenha nada

    alturaQuadro = tira.height;
    if (tira.width % tira.height == 0){
        larguraQuadro = tira.height; // tira de quadros quadrados
    } else {
        larguraQuadro = tira.width;  // imagem sozinha: usa ela inteira
    }
    qtdeQuadros = tira.width / larguraQuadro;
    quadro = (int)(tempoAnimacao / TEMPO_QUADRO) % qtdeQuadros; // o % faz voltar pro primeiro quadro no fim

    // regra de tres pra ficar do tamanho certo na casa (sem achatar a imagem)
    larguraTela = larguraQuadro * (float)TAM_CELULA / tamBase;
    alturaTela = alturaQuadro * (float)TAM_CELULA / tamBase;

    origem = (Rectangle){quadro * larguraQuadro, 0, larguraQuadro * direcao, alturaQuadro};
    destino = (Rectangle){coluna * TAM_CELULA + (TAM_CELULA - larguraTela) / 2, // no meio da casa
                          (linha + 1) * TAM_CELULA - alturaTela,                // pes no fundo da casa (em cima da plataforma)
                          larguraTela, alturaTela};
    DrawTexturePro(tira, origem, destino, (Vector2){0, 0}, 0, WHITE);
    return 1;
}

// desenha o mapa (plataformas, escadas e porta), depois os ratos e por ultimo o gato.
// o player vem por copia porque aqui a gente so le os dados dele.
// os sprites vem por endereco (ponteiro) pra nao copiar a struct inteira todo quadro.
// se alguma imagem nao carregar, desenha o quadrado/circulo que tinha antes
void desenhaJogo(char mapa[LIN][COL + 1], JOGADOR player, INIMIGO enemy[], int quantosIni,
                 SPRITES *s, float tempoAnimacao){
    int i, j, t = TAM_CELULA;
    Texture2D rato, gato;

    // mapa. os inimigos nao sao desenhados aqui, e sim pelo vetor la embaixo
    for (i = 0; i < LIN; i++){
        for (j = 0; j < COL; j++){
            int x = j * t, y = i * t; // coluna vira x, linha vira y
            char c = mapa[i][j];
            if (c == 'Z') DrawRectangle(x, y, t, t - FOLGA_PLATAFORMA, MAROON); // plataforma
            if (ehEscada(c)){                                    // escada: dois trilhos e um degrau
                DrawRectangle(x + MARGEM_ESCADA, y, LARGURA_TRILHO, t, SKYBLUE);
                DrawRectangle(x + t - MARGEM_ESCADA - LARGURA_TRILHO, y, LARGURA_TRILHO, t, SKYBLUE);
                DrawRectangle(x + MARGEM_ESCADA, y + t/2, t - 2 * MARGEM_ESCADA, LARGURA_TRILHO, SKYBLUE);
            }
            if (c == 'F'){ // porta: agora e o peixe que o gato tem que pegar
                if (!desenhaQuadro(s->peixe, i, j, PEIXE_PARADO, tempoAnimacao, TAM_BASE_PEIXE)){
                    DrawRectangle(x + MARGEM_PORTA, y, t - 2 * MARGEM_PORTA, t, GREEN); // sem imagem: o retangulo verde de antes
                }
            }
        }
    }

    // ratos: par e branco, impar e canela, e cada um vira pro lado que esta indo
    for (i = 0; i < quantosIni; i++){
        if (i % 2 == 0){
            rato = s->ratoBranco;
        } else {
            rato = s->ratoCanela;
        }
        if (!desenhaQuadro(rato, enemy[i].linhaIni, enemy[i].colunaIni, enemy[i].direcao, tempoAnimacao, TAM_BASE_SPRITE)){
            DrawCircle(enemy[i].colunaIni * t + t/2, enemy[i].linhaIni * t + t/2,
                       t/2 - MARGEM_INIMIGO, ORANGE); // sem imagem: o circulo laranja de antes
        }
    }

    // gato: se esta andando usa a animacao de correr, senao a de parado
    if (player.andando){
        gato = s->gatoCorrendo;
    } else {
        gato = s->gatoParado;
    }
    if (!desenhaQuadro(gato, player.linhaJog, player.colunaJog, player.direcao, tempoAnimacao, TAM_BASE_SPRITE)){
        DrawRectangle(player.colunaJog * t + MARGEM_JOGADOR_X, player.linhaJog * t + MARGEM_JOGADOR_Y,
                      t - 2 * MARGEM_JOGADOR_X, t - MARGEM_JOGADOR_Y, BLUE); // sem imagem: o quadrado azul de antes
    }
}

// Escreve a fase atual e o tempo decorrido no canto superior esquerdo
void desenhaTempoFase(int fase, double tempo)
{
    DrawText(TextFormat("Fase: %d", fase), MARGEM_INFO, MARGEM_INFO, TAM_FONTE_INFO, WHITE);
    DrawText(TextFormat("Tempo: %.1f s", tempo), MARGEM_INFO, MARGEM_INFO + TAM_FONTE_INFO + ESPACO_LINHAS_INFO, TAM_FONTE_INFO, WHITE);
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

// Tela de fim de jogo: mostra se venceu ou perdeu.
// Na vitoria mostra o tempo e avisa se ele entrou no ranking.
void desenhaFim(int venceu, double tempo, int entrouRanking){
    int largura = GetScreenWidth();
    int yTitulo = GetScreenHeight() / 4;
    int y = yTitulo + DISTANCIA_TITULO;  // linha logo abaixo do titulo
    const char *titulo;
    const char *rodape = "ENTER para continuar";
    const char *texto;
    Color corTitulo;

    if (venceu){
        titulo = "VOCE VENCEU!";
        corTitulo = GREEN;
    } else {
        titulo = "GAME OVER";
        corTitulo = RED;
    }
    DrawText(titulo, (largura - MeasureText(titulo, TAM_FONTE_TITULO)) / 2,
             yTitulo, TAM_FONTE_TITULO, corTitulo);

    if (venceu){
        texto = TextFormat("Tempo: %.1f s", tempo);
        DrawText(texto, (largura - MeasureText(texto, TAM_FONTE_OPCAO)) / 2, y, TAM_FONTE_OPCAO, WHITE);

        if (entrouRanking){
            texto = "Seu tempo entrou no ranking!";
            y += ESPACO_OPCOES;
            DrawText(texto, (largura - MeasureText(texto, TAM_FONTE_OPCAO)) / 2, y, TAM_FONTE_OPCAO, YELLOW);
        }
    }

    DrawText(rodape, (largura - MeasureText(rodape, TAM_FONTE_OPCAO)) / 2,
             GetScreenHeight() - DISTANCIA_RODAPE, TAM_FONTE_OPCAO, GRAY);
}

// Tela para digitar o nome: mostra o que ja foi digitado dentro de uma caixa.
void desenhaNome(const char *nome){
    int largura = GetScreenWidth();
    int yTitulo = GetScreenHeight() / 4;
    int xCaixa = (largura - LARGURA_CAIXA_NOME) / 2;     // caixa centralizada
    int yCaixa = yTitulo + DISTANCIA_TITULO;
    const char *titulo = "DIGITE SEU NOME";
    const char *rodape = "ENTER para salvar";

    DrawText(titulo, (largura - MeasureText(titulo, TAM_FONTE_TITULO)) / 2,
             yTitulo, TAM_FONTE_TITULO, WHITE);

    DrawRectangleLinesEx((Rectangle){xCaixa, yCaixa, LARGURA_CAIXA_NOME, ALTURA_CAIXA_NOME},
                         ESPESSURA_CAIXA, YELLOW);
    DrawText(nome, xCaixa + MARGEM_TEXTO_CAIXA, yCaixa + MARGEM_TEXTO_CAIXA, TAM_FONTE_OPCAO, WHITE);

    DrawText(rodape, (largura - MeasureText(rodape, TAM_FONTE_OPCAO)) / 2,
             GetScreenHeight() - DISTANCIA_RODAPE, TAM_FONTE_OPCAO, GRAY);
}