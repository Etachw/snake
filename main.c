#include "utarray.h"
#include <stdio.h>
#include <SDL2/SDL.h>
#include "MainWindow.h"
SDL_Event event;
SDL_Renderer* ren;

int main(void) {
    //初始化SDL组件
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }
    // 创建主要窗口
    creatWindow();
    // 创建渲染器
    ren = SDL_CreateRenderer(MainWindow,-1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if(!ren){
        fprintf(stderr, "Renderer created failed.\n");
    }

    //将背景改成白色

    SDL_Rect rect = { 0, 0, 600, 600 };
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderFillRect(ren, &rect);
    SDL_RenderPresent(ren);
    //主事件循环
    
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
            // 其它事件处理...
        }

        // 渲染 / 更新逻辑（如果有）
        SDL_Delay(16); // ~60FPS
    }

    SDL_DestroyWindow(MainWindow);
    SDL_Quit();
    return 0;
}