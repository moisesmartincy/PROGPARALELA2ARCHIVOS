#include "stdio.h"

void suma(int a, int b, int *c){
    *c = a + b;
}

int sumaMultiplicaciones(int a, int b, int *c){
    *c = 0;
    for(int i = 1; i <= b; i++){
        *c = *c + a;
    }
}

void sumaMultiplicaciones2(int a, int b, int *c){
    *c = 0;
    for(int i = 1; i <= a; i++){
        suma(*c, b, c);
    }
}

void main()
{
    int a, b, c, d, e;
    printf("introduzca 2 numeros\n");
    scanf("%d", &a);
    scanf("%d", &b);


    sumaMultiplicaciones(a, b, &d);
    sumaMultiplicaciones2(a, b, &e);

    printf("La multiplicacion de %d + %d es igual a: %d\n", a, b, d);
    printf("La multiplicacion de %d + %d es igual a: %d\n", a, b, e);
}