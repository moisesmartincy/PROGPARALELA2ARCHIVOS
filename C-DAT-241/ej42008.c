#include "stdio.h"
#include "omp.h"

void main(){
    int k = 0;
    
    // seteamos el numero de hilos
    omp_set_num_threads(4);

    #pragma omp parallel
    {
        // cantidad de procesadores que tengo
        int procesadores = omp_get_num_threads();
        int procesador = omp_get_thread_num();

        printf("Ejecuta procesador %d de %d procesadores\n", procesador, procesadores);
        
        printf("El valor de k %d\n ", k);
    
        k = k + 1;
    }
    printf("El valor de k %d\n", k);
}