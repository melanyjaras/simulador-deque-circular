
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <SDL3/SDL.h>
#include "deque.h"

#define LARGURA 1000
#define ALTURA 600
#define TAM_ENTRADA 12

#define DURACAO_ANIMACAO 350

typedef struct {
    int ativa;
    int tipo;       // 1 = inserção | 2 = remoção
    int lado;       // 0 = início | 1 = final
    int valor;
    Uint64 inicio;
} Animacao;

void iniciarAnimacao(Animacao *animacao, int tipo,
                     int lado, int valor) {
    animacao->ativa = 1;
    animacao->tipo = tipo;
    animacao->lado = lado;
    animacao->valor = valor;
    animacao->inicio = SDL_GetTicks();
}


void desenharTexto(SDL_Renderer *renderer, float x, float y,
                   const char *texto) {
    SDL_RenderDebugText(renderer, x, y, texto);
}


void desenharBloco(SDL_Renderer *renderer, float x, float y,
                   int valor, int lado) {

    SDL_FRect bloco = {
        x, y, 82, 65
    };

    if (lado == 0) {
        SDL_SetRenderDrawColor(renderer, 35, 150, 105, 255);
    } else if (lado == 1) {
        SDL_SetRenderDrawColor(renderer, 190, 125, 45, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 65, 100, 160, 255);
    }

    SDL_RenderFillRect(renderer, &bloco);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderRect(renderer, &bloco);

    char numero[20];
    snprintf(numero, sizeof(numero), "%d", valor);

    desenharTexto(renderer, x + 28, y + 28, numero);
}


void desenharLinha(SDL_Renderer *renderer,
                   float x1, float y1,
                   float x2, float y2) {

    SDL_RenderLine(renderer, x1, y1, x2, y2);
}

void desenharSeta(SDL_Renderer *renderer, int x1, int y1,
                  int x2, int y2, int sentido) {
    SDL_RenderLine(renderer, x1, y1, x2, y2);

    if (sentido == 1) {
        SDL_RenderLine(renderer, x2, y2, x2 - 6, y2 - 4);
        SDL_RenderLine(renderer, x2, y2, x2 - 6, y2 + 4);
    } else {
        SDL_RenderLine(renderer, x2, y2, x2 + 6, y2 - 4);
        SDL_RenderLine(renderer, x2, y2, x2 + 6, y2 + 4);
    }
}

void desenharPonteiros(SDL_Renderer *renderer, int x, int y,
                       int larguraBloco) {
    SDL_SetRenderDrawColor(renderer, 80, 180, 230, 255);
    desenharSeta(renderer, x + larguraBloco, y + 20,
                 x + larguraBloco + 14, y + 20, 1);

    SDL_SetRenderDrawColor(renderer, 230, 170, 75, 255);
    desenharSeta(renderer, x + larguraBloco + 14, y + 45,
                 x + larguraBloco, y + 45, 0);
}

void desenharConexaoCircular(SDL_Renderer *renderer,
                             int x1, int x2, int y,
                             int direcao) {
    SDL_RenderLine(renderer, x1, y, x2, y);

    // direcao: -1 = seta para esquerda | 1 = seta para direita
    if (direcao == -1) {
        SDL_RenderLine(renderer, x2, y, x2 + 7, y - 5);
        SDL_RenderLine(renderer, x2, y, x2 + 7, y + 5);
    } else {
        SDL_RenderLine(renderer, x2, y, x2 - 7, y - 5);
        SDL_RenderLine(renderer, x2, y, x2 - 7, y + 5);
    }
}



void desenharDeque(SDL_Renderer *renderer, Deque *deque,
                   int largura, const char *entrada,
                   const char *mensagem, Animacao *animacao) {

    SDL_SetRenderDrawColor(renderer, 24, 29, 43, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    desenharTexto(renderer, 30, 30,
                  "SIMULADOR DE DEQUE CIRCULAR");

    desenharTexto(renderer, 30, 65,
                  "ESTRUTURA DE DADOS - LISTA DUPLAMENTE ENCADEADA");

    char info[100];

    snprintf(info, sizeof(info), "Elementos: %d / %d",
             deque->quantidade, CAPACIDADE);

    desenharTexto(renderer, 30, 110, info);
    desenharTexto(renderer, 30, 140, mensagem);

    // Campo de entrada
    desenharTexto(renderer, 30, 190,
                  "DIGITE O VALOR QUE DESEJA INSERIR:");

    SDL_FRect campo = {30, 210, 220, 45};

    SDL_SetRenderDrawColor(renderer, 42, 52, 72, 255);
    SDL_RenderFillRect(renderer, &campo);

    SDL_SetRenderDrawColor(renderer, 120, 150, 190, 255);
    SDL_RenderRect(renderer, &campo);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    SDL_SetRenderDrawColor(renderer, 80, 180, 230, 255);
    desenharTexto(renderer, 550, 465, "AZUL: PROX");

    SDL_SetRenderDrawColor(renderer, 230, 170, 75, 255);
    desenharTexto(renderer, 550, 490, "LARANJA: ANT");

    desenharTexto(renderer, 45, 228,
                  entrada[0] ? entrada : "Digite aqui...");

    desenharTexto(renderer, 30, 290, "INICIO");
    desenharTexto(renderer, largura - 100, 290, "FIM");

    if (dequeVazio(deque)) {

        desenharTexto(renderer, largura / 2 - 75, 350,
                      "Deque vazia!");

    } else {

        int larguraBloco = 82;
        int espacamento = 14;

        int larguraTotal =
            CAPACIDADE * larguraBloco +
            (CAPACIDADE - 1) * espacamento;

        int xInicial = (largura - larguraTotal) / 2;
        int y = 340;

        No *atual = deque->inicio;

        
        

        Uint64 agora = SDL_GetTicks();

        float progresso = 1.0f;

        if (animacao->ativa) {
            progresso = (float)(agora - animacao->inicio)
                        / DURACAO_ANIMACAO;

            if (progresso >= 1.0f) {
                progresso = 1.0f;
                animacao->ativa = 0;
            }
        }

        // Suavizar o movimento
        float suave = progresso * progresso *
                      (3.0f - 2.0f * progresso);

        int esconder = animacao->ativa &&
                       animacao->tipo == 1;

        for (int i = 0; i < deque->quantidade; i++) {

            int x = xInicial + i * (larguraBloco + espacamento);

            int novoElemento =
                esconder &&
                ((animacao->lado == 0 && i == 0) ||
                 (animacao->lado == 1 &&
                  i == deque->quantidade - 1));

            if (!novoElemento) {
                int lado = 2;

                if (i == 0) lado = 0;
                else if (i == deque->quantidade - 1) lado = 1;

                desenharBloco(renderer, (float)x,
                              (float)y, atual->valor, lado);
                // Indicacao da ligacao circular
                SDL_SetRenderDrawColor(renderer, 80, 180, 230, 255);

            }

            // Mostrar ligacoes entre os nos
            if (i < deque->quantidade - 1) {
                desenharPonteiros(
                    renderer,
                    x,
                    y,
                    larguraBloco
                );
            }

            atual = atual->prox;
        }

        // Conexoes circulares
if (deque->quantidade > 1) {

    int primeiro = xInicial + 41;
    int ultimo = xInicial +
                 (deque->quantidade - 1) *
                 (larguraBloco + espacamento) + 41;

    // PROX: ultimo -> primeiro (parte superior)
    SDL_SetRenderDrawColor(renderer, 80, 180, 230, 255);

    desenharConexaoCircular(renderer,
                            ultimo, primeiro, 315, -1);

    SDL_RenderLine(renderer, primeiro, 315,
                   primeiro, 340);

    SDL_RenderLine(renderer, ultimo, 315,
                   ultimo, 340);

    // ANT: primeiro -> ultimo (parte inferior)
    SDL_SetRenderDrawColor(renderer, 230, 170, 75, 255);

    desenharConexaoCircular(renderer,
                            primeiro, ultimo, 425, 1);

    SDL_RenderLine(renderer, primeiro, 405,
                   primeiro, 425);

    SDL_RenderLine(renderer, ultimo, 405,
                   ultimo, 425);
}

        // Desenhar o bloco que está sendo animado
        if (animacao->ativa) {

            float alvo;
            float origem;

            if (animacao->tipo == 1) {
                // Inserção
                if (animacao->lado == 0) {
                    alvo = (float)xInicial;
                    origem = alvo - 110;
                } else {
                    alvo = (float)(xInicial +
                            (deque->quantidade - 1) *
                            (larguraBloco + espacamento));
                    origem = alvo + 110;
                }
            } else {
                // Remoção
                if (animacao->lado == 0) {
                    origem = (float)xInicial;
                    alvo = origem - 110;
                } else {
                    origem = (float)(xInicial +
                            deque->quantidade *
                            (larguraBloco + espacamento));
                    alvo = origem + 110;
                }
            }

            float x = origem + (alvo - origem) * suave;

            desenharBloco(renderer, x, (float)y,
                          animacao->valor, animacao->lado);
        }

    }

    // Controles
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);

    desenharTexto(renderer, 30, 465,
                  "A - Inserir no inicio");

    desenharTexto(renderer, 30, 490,
                  "D - Inserir no final");

    desenharTexto(renderer, 30, 515,
                  "Q - Remover do inicio");

    desenharTexto(renderer, 30, 540,
                  "E - Remover do final");

    desenharTexto(renderer, 30, 570,
                  "ENTER - Inserir no final | ESC - Sair");
}

int main(void) {

    Deque deque;
    inicializarDeque(&deque);

    char entrada[TAM_ENTRADA] = "";
    char mensagem[150] = "Bem-vindo ao simulador!";
    Animacao animacao = {0};

    int executando = 1;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("Erro ao inicializar SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *janela = SDL_CreateWindow(
        "Simulador de Deque Circular",
        LARGURA,
        ALTURA,
        0
    );

    if (janela == NULL) {
        printf("Erro ao criar janela: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(janela, NULL);

    if (renderer == NULL) {
        printf("Erro ao criar renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }

    SDL_StartTextInput(janela);

    SDL_Event evento;

    while (executando) {

        while (SDL_PollEvent(&evento)) {

            if (evento.type == SDL_EVENT_QUIT) {
                executando = 0;
            }

            // Receber texto digitado
            if (evento.type == SDL_EVENT_TEXT_INPUT) {

                size_t atual = strlen(entrada);
                size_t novo = strlen(evento.text.text);

                if (atual + novo < TAM_ENTRADA - 1) {

                    int valido = 1;

                    for (size_t i = 0; i < novo; i++) {
                        if (!isdigit((unsigned char)evento.text.text[i])) {
                            valido = 0;
                            break;
                        }
                    }

                    if (valido) {
                        strcat(entrada, evento.text.text);
                    }
                }
            }

            if (evento.type == SDL_EVENT_KEY_DOWN &&
                !evento.key.repeat) {

                SDL_Keycode tecla = evento.key.key;

                if (tecla == SDLK_ESCAPE) {
                    executando = 0;
                }

                else if (tecla == SDLK_BACKSPACE) {

                    size_t tamanho = strlen(entrada);

                    if (tamanho > 0) {
                        entrada[tamanho - 1] = '\0';
                    }
                }

                // Inserir no inicio
                else if (tecla == SDLK_A) {

                    if (entrada[0] != '\0') {
                       

                        int valor = atoi(entrada);

                        if (inserirInicio(&deque, valor)) {
                             iniciarAnimacao(&animacao, 1, 0, valor);
                            snprintf(mensagem, sizeof(mensagem),
                                     "Inserido %d no inicio!", valor);
                        } else {
                            snprintf(mensagem, sizeof(mensagem),
                                     "Deque cheia!");
                        }

                        entrada[0] = '\0';

                    } else {
                        snprintf(mensagem, sizeof(mensagem),
                                 "Digite um numero antes de inserir!");
                    }
                }

                // Inserir no final
                else if (tecla == SDLK_D || tecla == SDLK_RETURN ||
                         tecla == SDLK_KP_ENTER) {

                    if (entrada[0] != '\0') {
                        

                        int valor = atoi(entrada);

                        if (inserirFim(&deque, valor)) {
                            iniciarAnimacao(&animacao, 1, 1, valor);
                            snprintf(mensagem, sizeof(mensagem),
                                     "Inserido %d no final!", valor);
                        } else {
                            snprintf(mensagem, sizeof(mensagem),
                                     "Deque cheia!");
                        }

                        entrada[0] = '\0';

                    } else {
                        snprintf(mensagem, sizeof(mensagem),
                                 "Digite um numero antes de inserir!");
                    }
                }

                // Remover do inicio
                else if (tecla == SDLK_Q) {

                    int removido;

                    if (removerInicio(&deque, &removido)) {
                        iniciarAnimacao(&animacao, 2, 0, removido);
                        snprintf(mensagem, sizeof(mensagem),
                                 "Removido %d do inicio!", removido);
                    } else {
                        snprintf(mensagem, sizeof(mensagem),
                                 "Deque vazia!");
                    }
                }

                // Remover do final
                else if (tecla == SDLK_E) {

                    int removido;

                    if (removerFim(&deque, &removido)) {
                        iniciarAnimacao(&animacao, 2, 1, removido);
                        snprintf(mensagem, sizeof(mensagem),
                                 "Removido %d do final!", removido);
                    } else {
                        snprintf(mensagem, sizeof(mensagem),
                                 "Deque vazia!");
                    }
                }
            }
        }

        int larguraAtual, alturaAtual;

        SDL_GetWindowSize(janela, &larguraAtual, &alturaAtual);

        desenharDeque(renderer, &deque, larguraAtual,
              entrada, mensagem, &animacao);

        SDL_RenderPresent(renderer);

        SDL_Delay(8);
    }

    SDL_StopTextInput(janela);

    liberarDeque(&deque);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(janela);

    SDL_Quit();

    return 0;
}
