#include <stdio.h>
#include <omp.h>
#include <math.h>

int fibo(int n){
    double phi = (1 + sqrt(5)) / 2;
    double psi = (1 - sqrt(5)) / 2;
    return (int)round((pow(phi, n) - pow(psi, n)) / sqrt(5));
}

int main(){
    int n = 10;
    int suma = 0;
    int hilos = 4;

    omp_set_num_threads(hilos);

    #pragma omp parallel for private(n) reduction(+:suma)
    for(int i = 0; i < hilos; i++){
        int c = fibo(n); // private
        printf("Hilo %d calcula Fibonacci(%d) = %d\n", omp_get_thread_num(), n, c);
        suma += c;       // reduction
    }

    printf("El término %d de Fibonacci es: %d\n", n, suma / hilos);

    return 0;
}
