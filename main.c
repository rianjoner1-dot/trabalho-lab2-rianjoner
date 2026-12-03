// https://github.com/rianjoner1-dot/trabalho-lab2-rianjoner
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include "deque.h"

#define LARGURA 900
#define ALTURA 600
#define MAX_NOS 12

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void atualizarAlvos(Deque *d) {
    if (d->tamanho == 0) return;
    float centroX = LARGURA / 2.0f;
    float centroY = ALTURA / 2.0f + 20.0f;
    float raio = 180.0f;
    No *atual = d->inicio;
    for (int i = 0; i < d->tamanho; i++) {
        float angulo = (2.0f * (float)M_PI * i) / d->tamanho - ((float)M_PI / 2.0f);
        atual->alvoX = centroX + raio * cosf(angulo);
        atual->alvoY = centroY + raio * sinf(angulo);
        atual = atual->prox;
    }
}

void animarNos(Deque *d) {
    if (d->tamanho == 0) return;
    No *atual = d->inicio;
    for (int i = 0; i < d->tamanho; i++) {
        atual->x += (atual->alvoX - atual->x) * 0.12f;
        atual->y += (atual->alvoY - atual->y) * 0.12f;
        atual = atual->prox;
    }
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("Erro SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *janela = SDL_CreateWindow("Trabalho 2 - Deque Circular (SDL3)", LARGURA, ALTURA, 0);
    if (!janela) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(janela, NULL);
    if (!renderer) {
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }

    Deque deque;
    inicializarDeque(&deque);

    int proximoValor = 10;
    char statusMsg[128] = "Use o teclado para inserir ou remover elementos.";

    bool rodando = true;
    SDL_Event evento;

    while (rodando) {
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT) {
                rodando = false;
            } else if (evento.type == SDL_EVENT_KEY_DOWN) {
                SDL_Keycode tecla = evento.key.key;

                if (tecla == SDLK_1 || tecla == SDLK_I) {
                    if (deque.tamanho < MAX_NOS) {
                        inserirInicio(&deque, proximoValor, LARGURA / 2.0f, 60.0f);
                        snprintf(statusMsg, sizeof(statusMsg), "Inserido %d no INICIO.", proximoValor);
                        proximoValor += 5;
                        atualizarAlvos(&deque);
                    } else {
                        snprintf(statusMsg, sizeof(statusMsg), "Deque cheio (max %d)!", MAX_NOS);
                    }
                } else if (tecla == SDLK_2 || tecla == SDLK_F) {
                    if (deque.tamanho < MAX_NOS) {
                        inserirFim(&deque, proximoValor, LARGURA / 2.0f, ALTURA - 40.0f);
                        snprintf(statusMsg, sizeof(statusMsg), "Inserido %d no FIM.", proximoValor);
                        proximoValor += 5;
                        atualizarAlvos(&deque);
                    } else {
                        snprintf(statusMsg, sizeof(statusMsg), "Deque cheio (max %d)!", MAX_NOS);
                    }
                } else if (tecla == SDLK_3 || tecla == SDLK_Q) {
                    int val;
                    if (removerInicio(&deque, &val)) {
                        snprintf(statusMsg, sizeof(statusMsg), "Removido %d do INICIO.", val);
                        atualizarAlvos(&deque);
                    } else {
                        snprintf(statusMsg, sizeof(statusMsg), "Deque vazio!");
                    }
                } else if (tecla == SDLK_4 || tecla == SDLK_W) {
                    int val;
                    if (removerFim(&deque, &val)) {
                        snprintf(statusMsg, sizeof(statusMsg), "Removido %d do FIM.", val);
                        atualizarAlvos(&deque);
                    } else {
                        snprintf(statusMsg, sizeof(statusMsg), "Deque vazio!");
                    }
                }
            }
        }

        animarNos(&deque);

        // Fundo 
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Controles e status no topo
        SDL_SetRenderDrawColor(renderer, 220, 220, 230, 255);
        SDL_RenderDebugText(renderer, 20, 20, "DEQUE CIRCULAR (PONTEIROS) - CONTROLES:");
        SDL_RenderDebugText(renderer, 20, 40, "[1 / I] Inserir Inicio   [2 / F] Inserir Fim   [3 / Q] Remover Inicio   [4 / W] Remover Fim");

        SDL_SetRenderDrawColor(renderer, 100, 220, 180, 255);
        SDL_RenderDebugText(renderer, 20, 65, statusMsg);

        // linhas conectando os nós
        if (deque.tamanho > 1) {
            SDL_SetRenderDrawColor(renderer, 130, 140, 170, 255);
            No *atual = deque.inicio;
            for (int i = 0; i < deque.tamanho; i++) {
                SDL_RenderLine(renderer, atual->x, atual->y, atual->prox->x, atual->prox->y);
                atual = atual->prox;
            }
        }

        // caixinhas pra cada nós
        if (deque.tamanho > 0) {
            No *atual = deque.inicio;
            for (int i = 0; i < deque.tamanho; i++) {
                SDL_FRect caixa = { atual->x - 28, atual->y - 20, 56, 40 };

                // Cor diferente para inicio e fim
                if (atual == deque.inicio && atual == deque.fim) {
                    SDL_SetRenderDrawColor(renderer, 180, 120, 40, 255);
                } else if (atual == deque.inicio) {
                    SDL_SetRenderDrawColor(renderer, 46, 160, 67, 255);
                } else if (atual == deque.fim) {
                    SDL_SetRenderDrawColor(renderer, 47, 129, 247, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 70, 78, 95, 255);
                }
                SDL_RenderFillRect(renderer, &caixa);

                // Borda 
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                SDL_RenderRect(renderer, &caixa);

                // Valor do nó
                char texto[16];
                snprintf(texto, sizeof(texto), "%d", atual->valor);
                SDL_RenderDebugText(renderer, atual->x - 10, atual->y - 4, texto);

                // tags de inicio e fim das caixinhas
                if (atual == deque.inicio && atual == deque.fim) {
                    SDL_RenderDebugText(renderer, atual->x - 25, atual->y - 34, "INI/FIM");
                } else if (atual == deque.inicio) {
                    SDL_RenderDebugText(renderer, atual->x - 22, atual->y - 34, "INICIO");
                } else if (atual == deque.fim) {
                    SDL_RenderDebugText(renderer, atual->x - 12, atual->y - 34, "FIM");
                }

                atual = atual->prox;
            }
        }

        SDL_RenderPresent(renderer);
        //SDL_Delay(0); //0 é mais rapdio, maior significa uma animação mais auve
        SDL_Delay(8);
    }


    liberarDeque(&deque);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}