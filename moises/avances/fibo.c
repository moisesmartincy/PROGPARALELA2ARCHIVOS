#include <stdio.h>
#include <math.h>
#include <omp.h>



int main() {
    int N = 0;
    double resultado = 0.0;
    int entrada_valida = 0; // 0 = inválida, 1 = válida

    // TODA la ejecución dentro de la región paralela
    #pragma omp parallel shared(N, entrada_valida) reduction(+:resultado)
    {

        // Fórmula de Binet
double fibonacci_formula(int n) {
    double phi = (1.0 + sqrt(5.0)) / 2.0;
    return round((pow(phi, n) - pow(-phi, -n)) / sqrt(5.0));
}
        int thread_id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();
        
        // Solo el hilo maestro (thread 0) hace la entrada y validación
        #pragma omp master
        {
            printf("Ingrese n (n >= 1): ");
            if (scanf("%d", &N) == 1 && N >= 1) {
                entrada_valida = 1;
            } else {
                printf("Entrada inválida. Debe ingresar un entero >= 1.\n");
                entrada_valida = 0;
            }
        }
        
        // Barrera: todos los hilos esperan a que el maestro termine la entrada
        #pragma omp barrier
        
        // Si la entrada es válida, todos los hilos participan en el cálculo
        if (entrada_valida) {
            int i;
            #pragma omp for private(i)
            for (i = 1; i <= N; i++) {
                double termino = fibonacci_formula(i);
                if (i == N) {
                    resultado += termino;
                }
            }
        }
    }

    // Solo imprimir si la entrada fue válida
    if (N >= 1) {
        printf("El término F(%d) = %.0f\n", N, resultado);
    }
    
    return 0;
}