#include "stdio.h"

int suma(int a, int b){
    return a + b;
}

void suma2(int a, int b){
    int c = a + b;
    printf("La suma de %d + %d, mediante funcion es: %d\n", a, b, c);
}
void main()
{
    int a, b, c, d;
    printf("introduzca 2 numeros\n");
    scanf("%d", &a);
    scanf("%d", &b);
    
    c = a + b;

    d = suma(a, b);
    
    suma2(a, b);
    
    printf("La suma de %d + %d igual a: %d\n", a, b, c);
    printf("La suma de %d + %d igual a: %d\n", a, b, d);
}