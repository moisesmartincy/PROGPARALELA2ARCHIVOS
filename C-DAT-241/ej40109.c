#include "stdio.h"
#include "omp.h"

void main(){
    int suma = 0;
    int sumap = 0;
    
    // seteamos el numero de hilos
    omp_set_num_threads(4);
    #pragma omp parallel shared(suma) private(sumap)
    {
        int procesador = omp_get_thread_num();
        suma = suma + 1;
        sumap = sumap + 1;
        printf("Procesador: %d s %d p %d \n", procesador, suma, sumap);
    }
    printf("Final s %d p %d \n", suma, sumap);
}