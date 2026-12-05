
#ifndef DEQUE_H
#define DEQUE_H

#define CAPACIDADE 8

typedef struct No {
    int valor;
    struct No *prox;
    struct No *ant;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int quantidade;
} Deque;

// Inicializar deque
void inicializarDeque(Deque *deque);

// Inserir elementos
int inserirInicio(Deque *deque, int valor);
int inserirFim(Deque *deque, int valor);

// Remover elementos
int removerInicio(Deque *deque, int *valorRemovido);
int removerFim(Deque *deque, int *valorRemovido);

// Verificar estado
int dequeVazio(Deque *deque);
int dequeCheio(Deque *deque);

// Liberar memória
void liberarDeque(Deque *deque);

#endif
