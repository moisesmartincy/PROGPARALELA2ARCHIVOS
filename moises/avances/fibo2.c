#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

//formila
double fibonacci_formula(int n) {
    double phi = (1.0 + sqrt(5.0)) / 2.0;
    return round((pow(phi, n) - pow(-phi, -n)) / sqrt(5.0));
}

int main() {
    int N;
    printf("Ingrese n (n >= 1): ");
    if (scanf("%d", &N) != 1 || N < 1) {
        printf("Entrada invalida. Debe ingresar un entero >= 1.\n");
        return 1;
    }

    //arreglo para los n-1 terminos
    double *serie = (double *) malloc(N * sizeof(double));
    if (!serie) {
        perror("malloc");
        return 1;
    }

    int i;                    
    double suma = 0.0;        

    /* Parallel for:
       - shared(serie, N): serie y N son compartidos entre hilos
       - private(i): cada hilo tiene su propia i
       - reduction(+:suma): suma parcial por hilo se reduce al final */
    #pragma omp parallel for shared(serie, N) private(i) reduction(+:suma)
    for (i = 1; i <= N; i++) {
        double f = fibonacci_formula(i);  
        serie[i - 1] = f;
        suma += f;
        //salida
        printf("Thread %d -> F(%d) = %.0f\n", omp_get_thread_num(), i, f);
    }

    printf("\nF(%d) = %.0f\n", N, serie[N - 1]);
    printf("Suma de los %d terminos = %.0f\n", N, suma);

    free(serie);
    return 0;
}
