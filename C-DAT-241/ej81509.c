#include <stdio.h>
#include <pthread.h>

void *funcionparalela(void *args){
    printf("Ejecutandose paralelo: \n");
}

void main(){
    // definimos el hilo
    pthread_t hilo1;
    
    // creamos el hilo
    pthread_create(&hilo1, NULL, funcionparalela, NULL);
    printf("Ejecutandose principal: \n");
    
    pthread_join(hilo1, NULL);
}

