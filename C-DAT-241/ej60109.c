#include "stdio.h"
#include "omp.h"

void main(){
    int suma = 0, i;
    int vector[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    // seteamos el numero de hilos
    omp_set_num_threads(4);

    
    //#pragma omp parallel private(i) shared(vector, suma)
    #pragma omp parallel private(i) shared(vector) reduction (+:suma)
    {
        int procesador = omp_get_thread_num();
        #pragma omp for
        for(int i = 1; i <= 10; i++){
            printf("Procesador %d vector en i %d\n ", procesador, vector[i]);
            suma = suma + vector[i];
        }    
    }
    printf("Resultado final: %d \n", suma);
    //printf("Final s %d p %d \n", suma, sumap);
}