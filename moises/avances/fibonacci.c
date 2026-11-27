#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

int main() {
    int n;
    
    printf("ingrese el enesimo termino: ");
    scanf("%d", &n);
    
    if (n < 0) {
        printf("el numeroe es negativo.\n");
        return 1;
    }
    
    long long resultado;
    double start_time = omp_get_wtime();
    
    // calculamos el ensimo termino
    #pragma omp parallel shared(n, resultado)
    {
        double phi = (1.0 + sqrt(5.0)) / 2.0;
        double psi = (1.0 - sqrt(5.0)) / 2.0;
        double sqrt5 = sqrt(5.0);
        
        #pragma omp single
        {
            if (n == 0) {
                resultado = 0;
            } else if (n == 1) {
                resultado = 1;
            } else {
                double fib_val = (pow(phi, n) - pow(psi, n)) / sqrt5;
                resultado = (long long)(fib_val + 0.5);  // Redondeo manual
            }
        }
    }
    
    double end_time = omp_get_wtime();
    
    printf("F(%d) = %lld\n", n, resultado);
    printf("Tiempo de cálculo: %f segundos\n", end_time - start_time);
    printf("Número de hilos utilizados: %d\n", omp_get_max_threads());
    
    return 0;
}