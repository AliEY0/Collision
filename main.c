//#include <immintrin.h>
#include <time.h>
#include "circle.h"
#include "draw.h"

int main() {
    srand(time(NULL)); 
    int n = 50;
    struct Circle *circles = GenerateCircles(n);
    draw(circles, n);
    return 0;
}
