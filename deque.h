// https://github.com/rianjoner1-dot/trabalho-lab2-rianjoner
#ifndef DEQUE_H
#define DEQUE_H

#include <stdlib.h>
#include <stdbool.h>

typedef struct No {
    int valor;
    struct No *ant;
    struct No *prox;
    // Posições para animação suave na tela
    float x, y;
    float alvoX, alvoY;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int tamanho;
} Deque;

void inicializarDeque(Deque *d) {
    d->inicio = NULL;
    d->fim = NULL;
    d->tamanho = 0;
}

bool inserirInicio(Deque *d, int valor, float xInicial, float yInicial) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) return false;

    novo->valor = valor;
    novo->x = xInicial;
    novo->y = yInicial;
    novo->alvoX = xInicial;
    novo->alvoY = yInicial;

    if (d->tamanho == 0) {
        novo->prox = novo;
        novo->ant = novo;
        d->inicio = novo;
        d->fim = novo;
    } else {
        novo->prox = d->inicio;
        novo->ant = d->fim;
        d->inicio->ant = novo;
        d->fim->prox = novo;
        d->inicio = novo;
    }
    d->tamanho++;
    return true;
}

bool inserirFim(Deque *d, int valor, float xInicial, float yInicial) {
    No *novo = (No *)malloc(sizeof(No));
    if (!novo) return false;

    novo->valor = valor;
    novo->x = xInicial;
    novo->y = yInicial;
    novo->alvoX = xInicial;
    novo->alvoY = yInicial;

    if (d->tamanho == 0) {
        novo->prox = novo;
        novo->ant = novo;
        d->inicio = novo;
        d->fim = novo;
    } else {
        novo->prox = d->inicio;
        novo->ant = d->fim;
        d->fim->prox = novo;
        d->inicio->ant = novo;
        d->fim = novo;
    }
    d->tamanho++;
    return true;
}

bool removerInicio(Deque *d, int *valorRemovido) {
    if (d->tamanho == 0) return false;

    No *removido = d->inicio;
    if (valorRemovido) *valorRemovido = removido->valor;

    if (d->tamanho == 1) {
        d->inicio = NULL;
        d->fim = NULL;
    } else {
        d->inicio = removido->prox;
        d->inicio->ant = d->fim;
        d->fim->prox = d->inicio;
    }
    free(removido);
    d->tamanho--;
    return true;
}

bool removerFim(Deque *d, int *valorRemovido) {
    if (d->tamanho == 0) return false;

    No *removido = d->fim;
    if (valorRemovido) *valorRemovido = removido->valor;

    if (d->tamanho == 1) {
        d->inicio = NULL;
        d->fim = NULL;
    } else {
        d->fim = removido->ant;
        d->fim->prox = d->inicio;
        d->inicio->ant = d->fim;
    }
    free(removido);
    d->tamanho--;
    return true;
}

void liberarDeque(Deque *d) {
    int dummy;
    while (d->tamanho > 0) {
        removerInicio(d, &dummy);
    }
}

#endif