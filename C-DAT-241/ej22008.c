#include "stdio.h"

int suma(int a, int b, int *c){
    *c = a + b;
}
void main()
{
    int a, b, c, d;
    printf("introduzca 2 numeros\n");
    scanf("%d", &a);
    scanf("%d", &b);

    suma(a, b, &c);
    
    printf("La suma de %d + %d igual a: %d\n", a, b, c);
}