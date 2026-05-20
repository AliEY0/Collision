#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define Radius 5

struct Circle{
    int xPos;
    int yPos;
    int radius;
};

struct Circle CreateRandomCircle(){
    struct Circle circle = {rand() % 6, rand() % 6, Radius % 2}; 
    return circle; 
}

bool DetectCollisionTwoCircles(struct Circle* cir1, struct Circle* cir2){
    int xDelta = (cir2->xPos - cir1->xPos) *  (cir2->xPos - cir1->xPos);
    int yDelta = (cir2->yPos - cir1->yPos) *  (cir2->yPos - cir1->yPos);
    return (cir1->radius + cir1->radius) * (cir1->radius + cir1->radius) > xDelta * yDelta; 
}

int main() {
    srand(time(NULL)); 
    for(int i = 0; i < 5; i++){
        struct Circle cir1 = CreateRandomCircle();
        struct Circle cir2 = CreateRandomCircle();
        printf("X: %d, Y: %d, Radius: %d\n", cir1.xPos, cir1.yPos, cir1.radius);
        printf("X: %d, Y: %d, Radius: %d\n", cir2.xPos, cir2.yPos, cir2.radius);
        if(DetectCollisionTwoCircles(&cir1, &cir2)){
            printf("Er is detectie gedetecteerd\n\n");
        }else{
            printf("Er is geen detectie gedetecteerd\n\n");
        }
    }
    return 0;
}


