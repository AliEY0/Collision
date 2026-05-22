//#include <immintrin.h>
#include <time.h>
#include "circle.h"
#include "draw.h"

#define Velocity 5
#define Radius 50
#define ScreenSize 500

int main() {
    srand(time(NULL)); 
    int n = 15;
    struct Circle *circles = GenerateCircles(n);
    draw(circles, n);
    return 0;
}
