#include "MainWindow.h"
#include "stdio.h"
SDL_Window* MainWindow = NULL;

int creatWindow(){
    MainWindow = SDL_CreateWindow("Main", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 600, 600,SDL_WINDOW_RESIZABLE);
    if (!MainWindow) {
        fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
}



