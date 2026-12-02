#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define LARGURA 900
#define ALTURA 600
int main(int argc,char *argv[]){

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("\nerro sdl_init: %s\n",SDL_GetError());
        SDL_Quit();
        return 1;
    }

        SDL_Window *janela = SDL_CreateWindow("Trabalho 2 - Lab II", LARGURA, ALTURA, 0);
    if (!janela) {
        printf("Erro SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer *renderer = SDL_CreateRenderer(janela, NULL);
    if(!renderer){
        printf("Erro SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }
    bool rodando = true;
    SDL_Event evento;
    while(rodando){
        while(SDL_PollEvent(&evento)){
            if(evento.type == SDL_EVENT_QUIT){
                rodando = false;
            }
        }
    }
    SDL_SetRenderDrawColor(renderer, 25, 28, 36, 255);
    SDL_RenderClear(renderer);

    SDL_RenderPresent(renderer);
    SDL_Delay(8); // ~30 FPS

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}