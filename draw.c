#include "draw.h"

void draw(struct Circle *circles, int n){
    SDL_Init(SDL_INIT_VIDEO);
    struct SDL_Window* window = SDL_CreateWindow("Collision", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ScreenSize, ScreenSize, 0);
    struct SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    int running = 1;
    SDL_Event event;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        for(int i = 0; i < n; i++){
            MoveCircle(&circles[i]);
        }
        for(int i = 0; i < n; i++){
            for(int j = i + 1; j < n; j++){
                if(DetectCollisionTwoCircles(&circles[i], &circles[j])){
                    //printf("Er is collisie gedetecteerd\n\n");
                    LineSizeBetweenCircles(&circles[i], &circles[j]);
                }
            }
        }
        for(int i = 0; i < n; i++){
            filledCircleRGBA(renderer, circles[i].xPos, circles[i].yPos, circles[i].radius,  250, 80, 0, 255);
        }
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    free(circles);
}
    