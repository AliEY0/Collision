#include "circle.h"

struct Circle *GenerateCircles(int n){
    struct Circle *circles = (struct Circle*)malloc(sizeof(struct Circle) * n);
    for(int i = 0; i < n; ++i){
        circles[i] = CreateRandomCircle();
    }
    return circles;
}

int RandomCoordinate(){
    return (rand() % 250 + Radius);
}

struct Circle CreateRandomCircle(){
    struct Circle circle = {RandomCoordinate(), RandomCoordinate(), Radius, Velocity, Velocity};
    return circle;
}

bool DetectCollisionTwoCircles(struct Circle* cir1, struct Circle* cir2){
    int xDelta = (cir2->xPos - cir1->xPos) *  (cir2->xPos - cir1->xPos);
    int yDelta = (cir2->yPos - cir1->yPos) *  (cir2->yPos - cir1->yPos);
    //printf("X: %d, Y: %d, Radius: %d\n", cir1->xPos, cir1->yPos, cir1->radius);
    //printf("X: %d, Y: %d, Radius: %d\n", cir2->xPos, cir2->yPos, cir2->radius);
    return (cir1->radius + cir2->radius) * (cir1->radius + cir2->radius) > xDelta + yDelta; 
}

void MoveCircle(struct Circle* circle){
    circle->xPos += circle->xVel;
    circle->yPos += circle->yVel;

    if(circle->xPos - circle->radius < 0){
        circle->xPos = circle->radius;
        circle->xVel = -circle->xVel;
    }
    else if(circle->xPos + circle->radius > ScreenSize){
        circle->xPos = ScreenSize - circle->radius;
        circle->xVel = -circle->xVel;
    }

    if(circle->yPos - circle->radius < 0){
        circle->yPos = circle->radius;
        circle->yVel = -circle->yVel;
    }
    else if(circle->yPos + circle->radius > ScreenSize){
        circle->yPos = ScreenSize - circle->radius;
        circle->yVel = -circle->yVel;
    }
}

void HandleCircleCollision(struct Circle* cir1, struct Circle* cir2){
    cir1->xVel = -cir1->xVel;
    cir1->yVel = -cir1->yVel;
    cir2->xVel = -cir2->xVel;
    cir2->yVel = -cir2->yVel;
}

void LineSizeBetweenCircles(struct Circle* cir1, struct Circle* cir2){
    float dx = cir2->xPos - cir1->xPos;
    float dy = cir2->yPos - cir1->yPos;
    float distance = sqrt(dx*dx + dy*dy);
    float minDistance = cir1->radius + cir2->radius;
    if (distance < minDistance)
    {
        float overlap = minDistance - distance;
        if (distance == 0)
            distance = 0.01f;
        float nx = dx / distance;
        float ny = dy / distance;
        float move = overlap / 2.0f;
        cir1->xPos -= nx * move;
        cir1->yPos -= ny * move;
        cir2->xPos += nx * move;
        cir2->yPos += ny * move;
    }
}