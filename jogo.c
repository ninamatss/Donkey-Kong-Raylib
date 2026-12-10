#include <stdio.h>     
#include <stdlib.h>    
#include "ranking.h" // placar
#include "inimigo.h" // inimigos
#include "jogador.h" // jogador
#include "mapa.h"  // leitura do mapa e escadas
#include "raylib.h"   
#include "desenho.h"  

#define INTERVALO_INIMIGO 0.4f  // de quanto em quanto tempo os inimigos andam (maior = mais lentos)
#define INTERVALO_JOGADOR 0.09f // de quanto em quanto tempo o jogador anda segurando a tecla (menor = mais rapido)
#define PRIMEIRA_FASE 1         // o jogo sempre comeca na fase 1
#define TAM_ARQUIVO 20          // espaco para o nome do arquivo, tipo "mapa1.txt"
#define ARQUIVO_PLACAR "placar.bin" // arquivo onde o ranking fica salvo
#define PRIMEIRO_CARACTERE 32   // primeiro caractere aceito no nome (espaco, na tabela ASCII)
#define ULTIMO_CARACTERE 126    // ultimo caractere aceito no nome (~, na tabela ASCII)
#define FORA_DO_RANKING -1      // posicaoRanking devolve isso quando o tempo nao entra
#define TECLA_PULO KEY_SPACE    // tecla do pulo
#define ARQUIVO_MUSICA "sons/musica.ogg" // musica de fundo: HAPPY CAT, Catastic Adventures (Monarkie, CC-BY 4.0)
#define VOLUME_MUSICA 0.5f      // volume da musica: 0 = mudo, 1 = maximo

// Em que tela o jogo esta. A cada quadro o laco olha isso e decide o que fazer.
#define ESTADO_MENU 0  // menu inicial
#define ESTADO_JOGANDO 1  // jogando
#define ESTADO_PAUSADO 2  // pausado
#define ESTADO_RANKING 3  // tela de ranking
#define ESTADO_FIM 4   // tela de vitoria ou game over
#define ESTADO_NOME 5  // tela para digitar o nome

// Posicao de cada opcao nos menus (0 e a primeira da lista)
#define QTDE_OPCOES 3 // os dois menus tem 3 opcoes
#define OPCAO_NOVO_JOGO 0 // menu inicial
#define OPCAO_RANKING 1 // menu inicial
#define OPCAO_CONTINUAR 0 // menu de pausa
#define OPCAO_VOLTAR_MENU 1  // menu de pausa
#define OPCAO_SAIR 2   // "Sair" e a ultima nos dois menus

// carrega o mapa da fase e coloca o jogador e os inimigos no lugar
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni);
// troca a opcao marcada no menu quando a pessoa aperta cima ou baixo
int navegaMenu(int selecionada, int qtdeOpcoes);

int main()
{
    JOGADOR player;
    player.linhaJog = -1; // -1 significa "ainda nao achamos o jogador no mapa"
    player.colunaJog = -1;
    player.estado = JOGADOR_ATIVO;
    player.tempo = 0; // o tempo da partida fica dentro do jogador

    int i; // contador do for dos inimigos
    char mapa[LIN][COL + 1]; // o mapa; o +1 e para o '\0' no fim de cada linha
    TIPO_PLACAR ranking[TAM_RANKING]; // os resultados do placar 
    int qtdeRegistros = 0; // quantos registros vieram do arquivo
    int quantosIni = 0; // quantos inimigos tem na fase
    float tempoInimigo = 0; // cronometro que controla o passo dos inimigos
    float tempoAnimacao = 0; // relogio das animacoes (para quando pausa)
    SPRITES sprites; // imagens do gato e dos ratos
    Music musica; // musica de fundo (tocada aos poucos, em stream)
    float tempoJogador = 0; // cronometro do passo do jogador com a tecla segurada
    int fase = PRIMEIRA_FASE; // fase atual
    INIMIGO *enemy = NULL; // vetor de inimigos; o tamanho depende do mapa

    int estado = ESTADO_MENU; // o jogo abre no menu
    int selecionada = 0; // opcao marcada em amarelo no menu
    int sair = 0; // vira 1 quando a pessoa escolhe "Sair"
    int venceu = 0; // na tela de fim: 1 se venceu, 0 se perdeu
    int posRanking = FORA_DO_RANKING; // posicao em que o tempo entra no ranking
    char nome[TAM_NOME] = ""; // nome que a pessoa esta digitando
    int tamNome = 0; // quantas letras ja foram digitadas
    int tecla;  // caractere lido do teclado na tela de nome

    // os textos que aparecem em cada menu
    const char *opcoesMenu[QTDE_OPCOES] = {"Novo jogo", "Ranking", "Sair"};
    const char *opcoesPausa[QTDE_OPCOES] = {"Continuar", "Voltar ao menu", "Sair"};

    // ja carregamos a fase 1 aqui para conferir se o mapa existe.
    // passamos os enderecos, porque a funcao precisa mudar essas variaveis.
    if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
        printf("Erro ao carregar a primeira fase!\n");
        return 1; // sem mapa nao tem como jogar
    }

    // le o placar que ja estava salvo. Se o placar.bin nao existir, a funcao devolve 0 e o ranking so comeca vazio.
    qtdeRegistros = carregaRanking(ARQUIVO_PLACAR, ranking);

    // O que cada letra do mapa significa:
    // P Posicao inicial do jogador
    // E Inimigos (1 ou mais)
    // Z Plataformas
    // S Subida de escada
    // D Descida de escada
    // F Porta (Final da Fase)
    // H Escada (Nenhum efeito apenas sprite visual)

    // a janela tem exatamente o tamanho do mapa
    InitWindow(COL * TAM_CELULA, LIN * TAM_CELULA, "Miau Kong");
    carregaSprites(&sprites); // so da pra carregar as imagens depois de abrir a janela
    SetTargetFPS(60); // 60 quadros por segundo

    InitAudioDevice(); // liga o som (depois do InitWindow)
    musica = LoadMusicStream(ARQUIVO_MUSICA);   
    SetMusicVolume(musica, VOLUME_MUSICA);
    PlayMusicStream(musica); // comeca a tocar e repete sozinha

    // laco principal: cada volta e um quadro. Primeiro atualizamos tudo,
    // depois desenhamos. Para quando aperta ESC, fecha a janela ou escolhe "Sair".
    while (!WindowShouldClose() && !sair) {

        UpdateMusicStream(musica); // tem que chamar todo quadro, senao a musica trava

        if (estado == ESTADO_MENU) {
            // menu inicial: a pessoa escolhe entre "Novo jogo", "Ranking" e "Sair"
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);

            if (IsKeyPressed(KEY_ENTER)) {
                if (selecionada == OPCAO_NOVO_JOGO) {
                    // jogo novo: volta pra fase 1 e zera os tempos
                    fase = PRIMEIRA_FASE;
                    carregaFase(fase, mapa, &player, &enemy, &quantosIni);
                    player.tempo = 0;
                    tempoInimigo = 0;
                    estado = ESTADO_JOGANDO;
                }
                else if (selecionada == OPCAO_RANKING) {
                    estado = ESTADO_RANKING; // abre a tela com os melhores tempos
                }
                else if (selecionada == OPCAO_SAIR) {
                    sair = 1; // faz o while parar
                }
            }
        }
        else if (estado == ESTADO_RANKING) {
            // ranking
            // (quem desenha e o desenhaRanking, la embaixo) ate a pessoa apertar ENTER.
            // Nao da conflito com o ENTER que abriu a tela, porque naquele quadro o programa entrou no bloco do menu, e nao neste
            if (IsKeyPressed(KEY_ENTER)) {
                estado = ESTADO_MENU;
            }
        }
        else if (estado == ESTADO_FIM) {
            // tela de vitoria ou game over: espera o ENTER
            if (IsKeyPressed(KEY_ENTER)) {
                if (venceu && posRanking != FORA_DO_RANKING) {
                    // venceu e o tempo entrou no top 10: vai digitar o nome
                    nome[0] = '\0';
                    tamNome = 0;
                    estado = ESTADO_NOME;
                } else {
                    estado = ESTADO_MENU;
                    selecionada = 0;
                }
            }
        }
        else if (estado == ESTADO_NOME) {
            // GetCharPressed devolve uma tecla digitada por vez (0 quando acabaram)
            tecla = GetCharPressed();
            while (tecla > 0) {
                // aceita so caracteres visiveis e para quando o nome encher
                if (tecla >= PRIMEIRO_CARACTERE && tecla <= ULTIMO_CARACTERE && tamNome < TAM_NOME - 1) {
                    nome[tamNome] = (char)tecla;
                    tamNome++;
                    nome[tamNome] = '\0'; // mantem o nome como string
                }
                tecla = GetCharPressed();
            }
            // apaga a ultima letra
            if (IsKeyPressed(KEY_BACKSPACE) && tamNome > 0) {
                tamNome--;
                nome[tamNome] = '\0';
            }
            // confirma: coloca no ranking, salva o arquivo e volta ao menu
            if (IsKeyPressed(KEY_ENTER) && tamNome > 0) {
                insereRanking(ranking, &qtdeRegistros, posRanking, nome, player.tempo);
                salvaRanking(ARQUIVO_PLACAR, ranking, qtdeRegistros);
                estado = ESTADO_MENU;
                selecionada = 0;
            }
        }
        else if (estado == ESTADO_PAUSADO) {
            // pausa
            // aqui a gente nao mexe em nada da partida, entao tudo fica parado e o jogador volta exatamente de onde estava.
            selecionada = navegaMenu(selecionada, QTDE_OPCOES);

            if (IsKeyPressed(KEY_TAB)) {
                estado = ESTADO_JOGANDO; // apertar TAB de novo tambem volta pro jogo
            }
            else if (IsKeyPressed(KEY_ENTER)) {
                if (selecionada == OPCAO_CONTINUAR) {
                    estado = ESTADO_JOGANDO;
                }
                else if (selecionada == OPCAO_VOLTAR_MENU) {
                    estado = ESTADO_MENU;
                    selecionada = 0; // o menu abre com "Novo jogo" marcado
                }
                else if (selecionada == OPCAO_SAIR) {
                    sair = 1;
                }
            }
        }
        else if (estado == ESTADO_JOGANDO) {
            // partida
            if (IsKeyPressed(KEY_TAB)) {
                estado = ESTADO_PAUSADO;
                selecionada = 0; // a pausa abre com "Continuar" marcado
            }
            else {
                // GetFrameTime diz quanto tempo durou o ultimo quadro, somando, temos o tempo total
                player.tempo += GetFrameTime();
                tempoAnimacao += GetFrameTime(); // as animacoes so andam durante a partida

                // escadas: W ou seta pra cima sobe, S ou seta pra baixo desce
                if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
                    subidaEscada(&player, mapa); // so funciona em cima de um S
                }
                if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
                    descidaEscada(&player, mapa); // so funciona em cima de um D
                }
                // Andar para os lados: o primeiro passo e na hora que aperta e segurando a tecla ele continua andando sozinho.
                if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) {
                    movimentoJogador(&player, 'a', mapa);   // primeiro passo pra esquerda
                    tempoJogador = 0;  // zera o cronometro do proximo passo
                }
                else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) {
                    movimentoJogador(&player, 'd', mapa);   // primeiro passo pra direita
                    tempoJogador = 0;
                }
                else if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) ||
                         IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) {
                    // tecla segurada: da mais um passo cada vez que o cronometro chega no intervalo
                    tempoJogador += GetFrameTime();
                    if (tempoJogador >= INTERVALO_JOGADOR) {
                        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) {
                            movimentoJogador(&player, 'a', mapa);
                        } else {
                            movimentoJogador(&player, 'd', mapa);
                        }
                        tempoJogador = 0; // comeca a contar de novo
                    }
                }
                // enquanto alguma tecla de andar estiver apertada o gato aparece correndo
                player.andando = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) ||
                                 IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);

                // pulo: comeca com a tecla e a gravidade eh cuidada todo quadro
                if (IsKeyPressed(TECLA_PULO)) {
                    iniciaPulo(&player, mapa);
                }
                atualizaPulo(&player, mapa, GetFrameTime());

                // chegou na porta(peixe),passa de fase
                if (mapa[player.linhaJog][player.colunaJog] == 'F') {
                    fase++;

                    // se nao existe o proximo mapa, acabaram as fases= vitoria
                    if (!carregaFase(fase, mapa, &player, &enemy, &quantosIni)) {
                        venceu = 1;
                        posRanking = posicaoRanking(ranking, qtdeRegistros, player.tempo);
                        estado = ESTADO_FIM;
                    }
                    tempoInimigo = 0; // inimigos da fase nova comecam do zero
                }

                // so continua a partida se o jogo nao acabou agora
                if (estado == ESTADO_JOGANDO) {
                    // o jogador andou para cima de um inimigo
                    if (bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni)) {
                        player.estado = JOGADOR_MORTO;
                    }

                    // Os inimigos nao andam todo quadro, seria muito rapido.
                    // Esse cronometro faz eles darem um passo a cada INTERVALO_INIMIGO.
                    tempoInimigo += GetFrameTime();

                    if (player.estado == JOGADOR_ATIVO && tempoInimigo >= INTERVALO_INIMIGO) {
                        for (i = 0; i < quantosIni; i++) {
                            moveInimigo(&enemy[i], mapa); // cada inimigo da um passo
                        }
                        tempoInimigo = 0; // comeca a contar de novo

                        // agora o contrario: algum inimigo andou para cima do jogador
                        if (bateuInimigo(player.linhaJog, player.colunaJog, enemy, quantosIni)) {
                            player.estado = JOGADOR_MORTO;
                        }
                    }

                    // morreu: mostra o game over. O "Novo jogo" do menu
                    // recomeca da fase 1 com o tempo zerado
                    if (player.estado == JOGADOR_MORTO) {
                        venceu = 0;
                        posRanking = FORA_DO_RANKING;
                        estado = ESTADO_FIM;
                    }
                }
            }
        }

        // desenho

        BeginDrawing();
        ClearBackground(BLACK); // limpa o quadro anterior

        if (estado == ESTADO_MENU) {
            desenhaMenu("MIAU KONG", opcoesMenu, QTDE_OPCOES, selecionada);
        }
        else if (estado == ESTADO_RANKING) {
            // passamos o vetor e quantos resultados ele tem, pra so desenhar os que existem
            desenhaRanking(ranking, qtdeRegistros);
        }
        else if (estado == ESTADO_FIM) {
            desenhaFim(venceu, player.tempo, posRanking != FORA_DO_RANKING);
        }
        else if (estado == ESTADO_NOME) {
            desenhaNome(nome);
        }
        else {
            // jogando ou pausado, o mapa aparece igual
            desenhaJogo(mapa, player, enemy, quantosIni, &sprites, tempoAnimacao);
            desenhaTempoFase(fase, player.tempo);

            if (estado == ESTADO_PAUSADO) {
                desenhaMenu("PAUSADO", opcoesPausa, QTDE_OPCOES, selecionada); // o menu fica por cima do mapa
            }
        }

        EndDrawing(); // mostra o quadro na tela
    }

    descarregaSprites(&sprites); // libera as imagens antes de fechar a janela
    UnloadMusicStream(musica); // libera a musica
    CloseAudioDevice(); // desliga o som antes de fechar a janela
    CloseWindow();
    printf("Jogo encerrado!\n");

    free(enemy); // devolve a memoria que pegamos com malloc
    return 0;
}

// le o mapa, acha o jogador e monta o vetor de inimigos.
// O enemy e ponteiro para ponteiro porque a funcao cria um vetor novo e precisa trocar o vetor que esta la no main.
// Devolve 1 se deu tudo certo e 0 se algo falhou
int carregaFase(int fase, char mapa[LIN][COL + 1], JOGADOR *player, INIMIGO **enemy, int *quantosIni){
    char arquivo[TAM_ARQUIVO];
    sprintf(arquivo, "mapa%d.txt", fase); // monta o nome: mapa1.txt, mapa2.txt...

    if (!carregaMapa(arquivo, mapa)) return 0; // nao achou o arquivo

    if (!encontraJogador(mapa, player)) return 0; // mapa sem P

    // cada mapa pode ter um numero diferente de inimigos,jogamos fora o vetor antigo e criamos um do tamanho certo
    *quantosIni = contarInimigos(mapa);
    free(*enemy);
    *enemy = NULL; // mapa sem inimigos fica sem vetor

    if (*quantosIni > 0) {
        *enemy = malloc(*quantosIni * sizeof(INIMIGO));
        if (*enemy == NULL) return 0; // faltou memoria

        encontraInimigo(mapa, *quantosIni, *enemy); // preenche posicao e direcao de cada um
    }
    return 1;
}

// Cuida das setas no menu: sobe ou desce a opcao marcada.
// Se passar da ultima, volta pra primeira e vice-versa
// A opcao chega por copia, a funcao muda e devolve o valor novo.
int navegaMenu(int selecionada, int qtdeOpcoes){
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) {
        selecionada--;
        if (selecionada < 0) selecionada = qtdeOpcoes - 1;
    }
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) {
        selecionada++;
        if (selecionada >= qtdeOpcoes) selecionada = 0;
    }
    return selecionada;
}