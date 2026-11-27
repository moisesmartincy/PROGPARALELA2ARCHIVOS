#include "stdio.h"

void suma(int a, int b, int *c){
    *c = a + b;
}

void resta(int a, int b, int *c){
    *c = a - b;
}

void multiplicacion(int a, int b, int *c){
    *c = a * b;
}

void division(int a, int b, int *c){
    *c = a / b;
}

void main()
{
    printf("Inserta la opcion que desea realizar:\n");
    printf(" 1. Suma\n 2. Resta \n 3. Multiplicacion \n 4. Division\n");
    int opcion, a, b, c;
    scanf("%d", &opcion);

    printf("Inserta dos numeros:\n");
    scanf("%d", &a);
    scanf("%d", &b);

    if(opcion == 1){
        suma(a, b, &c);
        printf("La suma de %d + %d es: %d\n", a, b, c);
    } else{
        if(opcion == 2){
            resta(a, b, &c);
            printf("La resta de %d - %d es: %d\n", a, b, c);
        } else{
            if(opcion == 3){
                multiplicacion(a, b, &c);
                printf("La multiplicacion de %d * % d es: %d\n", a, b, c);
            } else{
                if(opcion == 4){
                    division(a, b, &c);
                    printf("La division de %d / % d es: %d\n", a, b, c);
                }
            }
        }
    }
    
}