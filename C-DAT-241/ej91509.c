#include <stdio.h>
#include <pthread.h>

void *funcionparalela(void *args){
    int *numeros = (int*) args;
    numeros[2] = numeros [1] + numeros[0];
}

void main(){
    // definimos el hilo
    pthread_t hilo1;
    int valores[3];
    valores[0] = 6;
    valores[1] = 7;
    valores[2] = 0;

    // creamos el hilo
    pthread_create(&hilo1, NULL, funcionparalela, valores);
    pthread_join(hilo1, NULL);
    printf("%d \n", valores[2]);
}

