#include "stdio.h"
#include "omp.h"

void main(){
    int suma = 0;
    
    // seteamos el numero de hilos
    omp_set_num_threads(5);

    #pragma omp parallel
    {
        // cantidad de procesadores que tengo
        int procesadores = omp_get_num_threads();
        int procesador = omp_get_thread_num();

        printf("Ejecuta procesador %d de %d procesadores\n", procesador, procesadores);
        

        if(procesador == 0){
            for(int i = 1; i <= 10; i++){
            suma = suma + 1;
            }
        }
    }
    printf("El valor de suma %d\n", suma);
}