/**
 * FEM Solver - Gradiente Conjugado
 * Demuestra el cuello de botella de Allreduce (Sincronización Global).
 */
#include <mpi.h>
#include <vector>
#include <iostream>
#include <cmath>

// Operacion Global: Producto Punto
double dot_product_mpi(const std::vector<double>& a, const std::vector<double>& b, int n) {
    double local_sum = 0.0;
    for(int i=0; i<n; ++i) local_sum += a[i] * b[i];
    
    double global_sum = 0.0;
    // BARRERA GLOBAL: Todos esperan aquí
    MPI_Allreduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
    return global_sum;
}

// Operacion Local: Producto Matriz-Vector (Laplaciano 1D)
void spmv_parallel(const std::vector<double>& p, std::vector<double>& Ap, int n, int rank, int size) {
    int L = (rank == 0) ? MPI_PROC_NULL : rank - 1;
    int R = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;
    double p_left = 0, p_right = 0;

    // Intercambio de halos
    MPI_Sendrecv(&p[0], 1, MPI_DOUBLE, L, 0, &p_right, 1, MPI_DOUBLE, R, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    MPI_Sendrecv(&p[n-1], 1, MPI_DOUBLE, R, 1, &p_left, 1, MPI_DOUBLE, L, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    // Stencil [-1, 2, -1]
    for(int i=0; i<n; ++i) {
        double left_val  = (i == 0) ? p_left : p[i-1];
        double right_val = (i == n-1) ? p_right : p[i+1];
        Ap[i] = 2.0 * p[i] - left_val - right_val;
    }
}

void solve_fem_cg(int n, int rank, int size) {
    std::vector<double> x(n, 0.0);
    std::vector<double> r(n, 1.0); // Vector fuerza inicial (todo 1)
    std::vector<double> p = r;
    std::vector<double> Ap(n);

    double rs_old = dot_product_mpi(r, r, n);

    for(int k = 0; k < 1000; ++k) {
        spmv_parallel(p, Ap, n, rank, size);
        
        double pAp = dot_product_mpi(p, Ap, n); // Sincronizacion 1
        double alpha = rs_old / pAp;

        for(int i=0; i<n; ++i) {
            x[i] += alpha * p[i];
            r[i] -= alpha * Ap[i];
        }

        double rs_new = dot_product_mpi(r, r, n); // Sincronizacion 2
        
        if(rank == 0 && k % 100 == 0) 
            std::cout << "FEM Iter " << k << " Error cuadratico: " << rs_new << std::endl;

        if (sqrt(rs_new) < 1e-5) break;

        double beta = rs_new / rs_old;
        for(int i=0; i<n; ++i) p[i] = r[i] + beta * p[i];
        rs_old = rs_new;
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N_GLOBAL = 10000;
    int n_local = N_GLOBAL / size;

    if(rank==0) std::cout << "--- Inicio FEM Solver (Gradiente Conjugado) ---" << std::endl;
    solve_fem_cg(n_local, rank, size);
    if(rank==0) std::cout << "--- Fin FEM ---" << std::endl;

    MPI_Finalize();
    return 0;
}
