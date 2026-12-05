
#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

void inicializarDeque(Deque *deque) {
    deque->inicio = NULL;
    deque->fim = NULL;
    deque->quantidade = 0;
}

int dequeVazio(Deque *deque) {
    return deque->quantidade == 0;
}

int dequeCheio(Deque *deque) {
    return deque->quantidade >= CAPACIDADE;
}

int inserirInicio(Deque *deque, int valor) {
    if (dequeCheio(deque)) {
        return 0;
    }

    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return 0;
    }

    novo->valor = valor;

    if (dequeVazio(deque)) {
        novo->prox = novo;
        novo->ant = novo;
        deque->inicio = novo;
        deque->fim = novo;
    } else {
        novo->prox = deque->inicio;
        novo->ant = deque->fim;

        deque->inicio->ant = novo;
        deque->fim->prox = novo;

        deque->inicio = novo;
    }

    deque->quantidade++;
    return 1;
}

int inserirFim(Deque *deque, int valor) {
    if (dequeCheio(deque)) {
        return 0;
    }

    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return 0;
    }

    novo->valor = valor;

    if (dequeVazio(deque)) {
        novo->prox = novo;
        novo->ant = novo;
        deque->inicio = novo;
        deque->fim = novo;
    } else {
        novo->prox = deque->inicio;
        novo->ant = deque->fim;

        deque->fim->prox = novo;
        deque->inicio->ant = novo;

        deque->fim = novo;
    }

    deque->quantidade++;
    return 1;
}

int removerInicio(Deque *deque, int *valorRemovido) {
    if (dequeVazio(deque)) {
        return 0;
    }

    No *temporario = deque->inicio;
    *valorRemovido = temporario->valor;

    if (deque->quantidade == 1) {
        deque->inicio = NULL;
        deque->fim = NULL;
    } else {
        deque->inicio = temporario->prox;
        deque->inicio->ant = deque->fim;
        deque->fim->prox = deque->inicio;
    }

    free(temporario);
    deque->quantidade--;

    return 1;
}

int removerFim(Deque *deque, int *valorRemovido) {
    if (dequeVazio(deque)) {
        return 0;
    }

    No *temporario = deque->fim;
    *valorRemovido = temporario->valor;

    if (deque->quantidade == 1) {
        deque->inicio = NULL;
        deque->fim = NULL;
    } else {
        deque->fim = temporario->ant;
        deque->fim->prox = deque->inicio;
        deque->inicio->ant = deque->fim;
    }

    free(temporario);
    deque->quantidade--;

    return 1;
}

void liberarDeque(Deque *deque) {
    int valor;

    while (!dequeVazio(deque)) {
        removerInicio(deque, &valor);
    }
}
