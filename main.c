#include <SDL3/SDL.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        printf("Erro ao inicializar SDL3: %s\n", SDL_GetError());
        return 1;
    }
    printf("SDL3 inicializado com sucesso!\n");
    SDL_Quit();
    return 0;
}
