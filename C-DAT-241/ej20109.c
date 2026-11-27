#include "stdio.h"
#include "omp.h"

void main(){
    int suma = 0;
    
    // seteamos el numero de hilos
    omp_set_num_threads(4);

    #pragma omp parallel
    {
        // cantidad de procesadores que tengo
        int procesadores = omp_get_num_threads();
        int procesador = omp_get_thread_num();

        printf("Ejecuta procesador %d de %d procesadores\n", procesador, procesadores);
        

        // ahora sin IF
        #pragma omp for reduction(+:suma) 
        for(int i = 1; i <= 10; i++){
            //printf("contador: %d\n", i);
            suma = suma + i;
            printf("El valor de %d y de suma %d\n", i, suma);
        }
    }
    printf("El total de suma %d\n", suma);
}