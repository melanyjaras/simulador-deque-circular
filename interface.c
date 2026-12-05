
#include <SDL3/SDL.h>
#include <stdio.h>
#include "deque.h"

#define LARGURA_JANELA 900
#define ALTURA_JANELA 600

void desenharDeque(SDL_Renderer *renderizador, Deque *deque) {

    SDL_FRect caixa;

    No *atual = deque->inicio;

    for (int i = 0; i < CAPACIDADE; i++) {

        caixa.x = 90 + (i * 90);
        caixa.y = 250;
        caixa.w = 70;
        caixa.h = 70;

        if (i < deque->quantidade) {
            SDL_SetRenderDrawColor(renderizador, 40, 150, 120, 255);
        } else {
            SDL_SetRenderDrawColor(renderizador, 60, 75, 100, 255);
        }

        SDL_RenderFillRect(renderizador, &caixa);

        SDL_SetRenderDrawColor(renderizador, 255, 255, 255, 255);
        SDL_RenderRect(renderizador, &caixa);

        if (i < deque->quantidade) {
            printf(""); // Os valores serão desenhados na próxima etapa.
            atual = atual->prox;
        }
    }
}

int main() {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("Erro ao iniciar SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *janela = SDL_CreateWindow(
        "Deque Circular - Trabalho LP2",
        LARGURA_JANELA,
        ALTURA_JANELA,
        0
    );

    if (janela == NULL) {
        printf("Erro ao criar janela: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderizador = SDL_CreateRenderer(janela, NULL);

    if (renderizador == NULL) {
        printf("Erro ao criar renderizador: %s\n", SDL_GetError());
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }

    Deque deque;
    inicializarDeque(&deque);

    inserirFim(&deque, 10);
    inserirFim(&deque, 20);
    inserirFim(&deque, 30);

    int executando = 1;
    SDL_Event evento;

    while (executando) {

        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT) {
                executando = 0;
            }
        }

        SDL_SetRenderDrawColor(renderizador, 25, 30, 45, 255);
        SDL_RenderClear(renderizador);

        desenharDeque(renderizador, &deque);

        SDL_RenderPresent(renderizador);
    }

    liberarDeque(&deque);
    SDL_DestroyRenderer(renderizador);
    SDL_DestroyWindow(janela);
    SDL_Quit();

    return 0;
}
