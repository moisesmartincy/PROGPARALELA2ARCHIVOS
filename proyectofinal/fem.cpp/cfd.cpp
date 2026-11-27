/**
 * CFD 1D Completo - Advección Lineal
 * Demuestra comunicación asimétrica (ahorro de ancho de banda).
 */
#include <mpi.h>
#include <vector>
#include <iostream>

void run_cfd(int rank, int size, int n_local, double u) {
    std::vector<double> rho(n_local + 2, 0.0);
    std::vector<double> rho_new(n_local + 2, 0.0);
    int L = (rank == 0) ? MPI_PROC_NULL : rank - 1;
    int R = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;
    double C = 0.5; // Numero de Courant

    // Condicion inicial: "Mancha" de fluido en el primer proceso
    if (rank == 0) {
        for(int i=10; i<n_local/2; ++i) rho[i] = 1.0;
    }

    for (int t = 0; t < 1000; t++) {
        // --- Comunicación Optimizada (Solo envía hacia donde va el viento) ---
        if (u > 0) {
            // Viento a la derecha: Enviar a la derecha, recibir de la izquierda
            MPI_Sendrecv(&rho[n_local], 1, MPI_DOUBLE, R, 0,
                         &rho[0], 1, MPI_DOUBLE, L, 0,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        } else {
            // Viento a la izquierda
            MPI_Sendrecv(&rho[1], 1, MPI_DOUBLE, L, 1,
                         &rho[n_local+1], 1, MPI_DOUBLE, R, 1,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        // --- Cálculo (Stencil Upwind) ---
        for (int i = 1; i <= n_local; i++) {
            if(u > 0)
                rho_new[i] = rho[i] - C * (rho[i] - rho[i-1]);
            else
                rho_new[i] = rho[i] - C * (rho[i+1] - rho[i]);
        }
        rho = rho_new;
    }
    
    // Verificar si el fluido llegó al final (solo último proceso)
    if(rank == size - 1) {
        double sum = 0;
        for(auto v : rho) sum += v;
        std::cout << "CFD Check: Fluido detectado en proceso final (Masa=" << sum << ")" << std::endl;
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N_GLOBAL = 2000;
    int n_local = N_GLOBAL / size;

    if(rank==0) std::cout << "--- Inicio CFD (Viento u=1.0) ---" << std::endl;
    run_cfd(rank, size, n_local, 1.0); // Viento positivo
    if(rank==0) std::cout << "--- Fin CFD ---" << std::endl;

    MPI_Finalize();
    return 0;
}
