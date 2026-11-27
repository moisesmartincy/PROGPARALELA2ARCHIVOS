#include "stdio.h"

int main(){
    int a, b, c;
    printf("Introduce dos numeros \n");    
    scanf("%d", &a);
    scanf("%d", &b);
    c = a + b;
    printf("La suma es: %d\n", c);
    
    return 0;
}