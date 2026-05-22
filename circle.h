#pragma once

#include <stdio.h>
#include <stdbool.h>
#define Velocity 2
#define Radius 10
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