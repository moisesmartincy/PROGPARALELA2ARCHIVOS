

/**
 * FDTD 1D Completo con MPI
 * Simula un pulso gaussiano propagándose en el dominio.
 *
 * Correcciones:
 * 1. Estabilidad CFL: C_CONST reducido a 0.99 para evitar la divergencia (NaN).
 * 2. Lógica MPI: Comunicación de Ez y Hy en el orden correcto y con índices de Ghost Cells adecuados.
 */
#include <mpi.h>
#include <vector>
#include <iostream>
#include <cmath>
#include <algorithm>

// --- Constantes FDTD ---
// C_CONST = c * (dt / dx). Debe ser <= 1.0. Usamos 0.99 para estabilidad.
const double C_CONST = 0.99; 
const double IMPEDANCE = 1.0; // Impedancia característica (para simplificar)

void run_fdtd(int rank, int size, int n_local, int N_GLOBAL) {
    // Alocamos memoria + 2 celdas fantasma (Ghost Cells: índice 0 y n_local+1)
    std::vector<double> Ez(n_local + 2, 0.0);
    std::vector<double> Hy(n_local + 2, 0.0);

    // Definir vecinos
    int L = (rank == 0) ? MPI_PROC_NULL : rank - 1;
    int R = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;

    // --- Inyección del Pulso Inicial ---
    int global_center_start = N_GLOBAL / 2 - 10;
    int global_center_end = N_GLOBAL / 2 + 10;
    int global_offset = rank * n_local;

    // Ez está definido en los índices 1 a n_local (celdas reales)
    for(int i = 1; i <= n_local; ++i) {
        int global_idx = global_offset + (i - 1);
        
        // Pulso inicial simple centrado
        if(global_idx >= global_center_start && global_idx < global_center_end) {
            Ez[i] = 1.0;
        }
    }

    // Buffers para MPI_Sendrecv
    double E_send_R, E_recv_L; // Para intercambio de Ez
    double E_send_L, E_recv_R; 
    double H_send_R, H_recv_L; // Para intercambio de Hy
    double H_send_L, H_recv_R; 
    
    // Bucle Temporal
    for (int t = 0; t < 500; t++) {
        
        // --- 1. Actualizar E (Calculo de Ez[1] a Ez[n_local]) ---
        // Ez usa Hy[i] y Hy[i-1]. Necesita las celdas fantasma Hy[0] y Hy[n_local+1] de la iteración anterior.
        for (int i = 1; i <= n_local; i++) {
            Ez[i] = Ez[i] + C_CONST * (Hy[i] - Hy[i-1]); 
        }

        // --- 2. COMUNICACIÓN E (para actualizar H, necesitamos Ez[0] y Ez[n_local+1]) ---
        
        // Preparar datos reales a enviar a los vecinos
        E_send_R = Ez[n_local]; // Real derecho va a R
        E_send_L = Ez[1];       // Real izquierdo va a L
        
        // 2a. Intercambio 1: Enviar a R, Recibir de L
        // (Envía borde derecho a R, Recibe Ez[0] de L)
        MPI_Sendrecv(&E_send_R, 1, MPI_DOUBLE, R, 0, // Enviar Ez[n_local] a R
                     &E_recv_L, 1, MPI_DOUBLE, L, 0, // Recibir Ez[0] de L
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        Ez[0] = E_recv_L; // Almacenar el valor fantasma izquierdo (Ez[0])

        // 2b. Intercambio 2: Enviar a L, Recibir de R
        // (Envía borde izquierdo a L, Recibe Ez[n_local+1] de R)
        MPI_Sendrecv(&E_send_L, 1, MPI_DOUBLE, L, 1, // Enviar Ez[1] a L
                     &E_recv_R, 1, MPI_DOUBLE, R, 1, // Recibir Ez[n_local+1] de R
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        Ez[n_local+1] = E_recv_R; // Almacenar el valor fantasma derecho (Ez[n_local+1])

        // --- 3. Actualizar H (Calculo de Hy[1] a Hy[n_local]) ---
        // Hy usa Ez[i] y Ez[i+1]. Necesita las celdas fantasma Ez[0] y Ez[n_local+1] recién recibidas.
        for (int i = 1; i <= n_local; i++) {
            Hy[i] = Hy[i] + (C_CONST / IMPEDANCE) * (Ez[i] - Ez[i+1]); 
        }

        // --- 4. COMUNICACIÓN H (para actualizar E en el siguiente paso, necesitamos Hy[0] y Hy[n_local+1]) ---

        // Preparar datos reales a enviar a los vecinos
        H_send_R = Hy[n_local]; // Real derecho va a R
        H_send_L = Hy[1];       // Real izquierdo va a L

        // 4a. Intercambio 1: Enviar a R, Recibir de L
        // (Envía borde derecho a R, Recibe Hy[0] de L)
        MPI_Sendrecv(&H_send_R, 1, MPI_DOUBLE, R, 2, // Enviar Hy[n_local] a R
                     &H_recv_L, 1, MPI_DOUBLE, L, 2, // Recibir Hy[0] de L
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        Hy[0] = H_recv_L; // Almacenar el valor fantasma izquierdo (Hy[0])

        // 4b. Intercambio 2: Enviar a L, Recibir de R
        // (Envía borde izquierdo a L, Recibe Hy[n_local+1] de R)
        MPI_Sendrecv(&H_send_L, 1, MPI_DOUBLE, L, 3, // Enviar Hy[1] a L
                     &H_recv_R, 1, MPI_DOUBLE, R, 3, // Recibir Hy[n_local+1] de R
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        Hy[n_local+1] = H_recv_R; // Almacenar el valor fantasma derecho (Hy[n_local+1])
        
        // Visualización simple (solo proceso 0)
        // Visualización simple (solo proceso 0)
        if(rank == 0 && t % 100 == 0) 
            std::cout << "Paso " << t << ": Simulación FDTD progresando..." << std::endl;
    }
    
    // --- Recolección de datos (GATHER) ---
    if (rank == 0) {
        std::vector<double> Ez_global(N_GLOBAL);
        
        // 1. Copiar los datos locales del proceso 0 (ignorando celdas fantasma)
        std::copy(Ez.begin() + 1, Ez.begin() + n_local + 1, Ez_global.begin());
        
        // 2. Recibir de los demás procesos (1 a size-1)
        for (int p = 1; p < size; ++p) {
            // Recibir en la posición correcta del array global: p * n_local
            MPI_Recv(Ez_global.data() + p * n_local, n_local, MPI_DOUBLE, p, 99, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        
        // --- Imprimir Resultados ---
        std::cout << "\nVerificación final (Ez):" << std::endl;
        // Imprimir el pulso para verificar que se ha movido o dispersado
        for(int i = 0; i < N_GLOBAL; i += N_GLOBAL/10) {
            std::cout << "Ez[" << i << "] = " << Ez_global[i] << std::endl;
        }
        std::cout << "..." << std::endl;
    } else {
        // Enviar datos locales (ignorando celdas fantasma) al proceso 0
        MPI_Send(Ez.data() + 1, n_local, MPI_DOUBLE, 0, 99, MPI_COMM_WORLD);
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N_GLOBAL = 1000;
    
    // Verificación básica de divisibilidad para simplificar la distribución
    if (N_GLOBAL % size != 0) {
        if (rank == 0) {
            std::cerr << "Error: N_GLOBAL (" << N_GLOBAL << ") debe ser divisible por el número de procesos (" << size << ")." << std::endl;
        }
        MPI_Finalize();
        return 1;
    }
    
    int n_local = N_GLOBAL / size;

    if(rank==0) std::cout << "--- Inicio FDTD (" << size << " procesos, " << n_local << " celdas/proc) ---" << std::endl;
    
    double t_start = MPI_Wtime();
    run_fdtd(rank, size, n_local, N_GLOBAL);
    double t_end = MPI_Wtime();

    if(rank==0) std::cout << "--- Fin FDTD. Tiempo: " << (t_end - t_start) << " s ---" << std::endl;

    MPI_Finalize();
    return 0;
}
