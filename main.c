#include <SDL2/SDL_events.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define Velocity 5
#define Radius 50
#define ScreenSize 500

struct Circle{
    int xPos;
    int yPos;
    int radius;
    int xVel;
    int yVel;
};

int RandomCoordinate(){
    return (rand() % 250 + 50);
}

struct Circle CreateRandomCircle(){
    struct Circle circle = {RandomCoordinate(), RandomCoordinate(), Radius, Velocity  % 3, Velocity % 3}; 
    return circle; 
}

bool DetectCollisionTwoCircles(struct Circle* cir1, struct Circle* cir2){
    int xDelta = (cir2->xPos - cir1->xPos) *  (cir2->xPos - cir1->xPos);
    int yDelta = (cir2->yPos - cir1->yPos) *  (cir2->yPos - cir1->yPos);
    printf("X: %d, Y: %d, Radius: %d\n", cir1->xPos, cir1->yPos, cir1->radius);
    printf("X: %d, Y: %d, Radius: %d\n", cir2->xPos, cir2->yPos, cir2->radius);
    return (cir1->radius + cir2->radius) * (cir1->radius + cir2->radius) > xDelta + yDelta; 
}

void MoveCircle(struct Circle* circle){
    circle->xPos += circle->xVel;
    circle->yPos += circle->yVel;
    if(circle->xPos - circle->radius <= 0 || circle->xPos + circle->radius >= ScreenSize){
        circle->xVel = -circle->xVel;
    }
    if(circle->yPos - circle->radius <= 0 || circle->yPos + circle->radius >= ScreenSize){
        circle->yVel = -circle->yVel;
    }
}

void HandleCircleCollision(struct Circle* cir1, struct Circle* cir2){
        cir1->xVel = -cir1->xVel;
        cir1->yVel = -cir1->yVel;
        cir2->xVel = -cir2->xVel;
        cir2->yVel = -cir2->yVel;
}

int main() {
    srand(time(NULL)); 
    SDL_Init(SDL_INIT_VIDEO);
    struct SDL_Window* window = SDL_CreateWindow("Collision", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ScreenSize, ScreenSize, 0);
    struct SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    int running = 1;
    SDL_Event event;
    struct Circle cir1 = CreateRandomCircle();
    struct Circle cir2 = CreateRandomCircle();
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
        }
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        MoveCircle(&cir1);
        MoveCircle(&cir2);
        if(DetectCollisionTwoCircles(&cir1, &cir2)){
            printf("Er is detectie gedetecteerd\n\n");
            HandleCircleCollision(&cir1, &cir2);
        }else{
            printf("Er is geen detectie gedetecteerd\n\n");
        }

        filledCircleRGBA(renderer, cir1.xPos, cir1.yPos, cir1.radius,  250, 80, 0, 255);
        filledCircleRGBA(renderer, cir2.xPos, cir2.yPos, cir2.radius,  250, 80, 0, 255);
        //filledCircleRGBA(renderer, 250, 250, 80, 0, 0, 255, 255);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
