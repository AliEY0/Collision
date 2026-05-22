#pragma once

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

struct Circle CreateRandomCircle();
bool DetectCollisionTwoCircles(struct Circle* cir1, struct Circle* cir2);
void MoveCircle(struct Circle* circle);
void HandleCircleCollision(struct Circle* cir1, struct Circle* cir2);
void LineSizeBetweenCircles(struct Circle* cir1, struct Circle* cir2);
int RandomCoordinate();
struct Circle *GenerateCircles(int n);