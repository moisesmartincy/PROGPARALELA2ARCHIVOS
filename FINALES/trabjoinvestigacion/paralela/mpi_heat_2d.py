#!/usr/bin/env python3
#
# mpi_heat_2d.py
# Solución paralela (MPI) de la ecuación del calor 2D usando diferencias finitas explícitas.
# - Descomposición en bloques (dominio dividido en filas de procesos)
# - Intercambio de halos con comunicaciones no bloqueantes (Isend/Irecv)
# - Output en archivos NumPy por proceso (puede combinarse fuera)
#
# Requisitos: Python, numpy, mpi4py
# Ejecución: mpiexec -n <P> python3 mpi_heat_2d.py
#
import sys
import numpy as np
from mpi4py import MPI
import argparse
import math
import os

def parse_args():
    p = argparse.ArgumentParser(description="MPI 2D heat equation (explicit FDM) with halo exchange")
    p.add_argument("--nx", type=int, default=200, help="number of points in x")
    p.add_argument("--ny", type=int, default=200, help="number of points in y")
    p.add_argument("--steps", type=int, default=500, help="time steps")
    p.add_argument("--dt", type=float, default=0.0005, help="time step")
    p.add_argument("--alpha", type=float, default=1.0, help="thermal diffusivity")
    p.add_argument("--output-dir", type=str, default="output_mpi", help="directory for per-rank outputs")
    return p.parse_args()

def initialize_local_grid(nx_global, ny_global, rank, size):
    """
    Decomposición simple: dividir en 'size' franjas horizontales (bloques en y)
    Cada proceso recibe ny_local = ny_global / size (con restos distribuidos).
    Agregamos 2 filas extra para halos (uno arriba, uno abajo).
    """
    # calcular rangos en Y para este rank
    ny_base = ny_global // size
    remainder = ny_global % size
    y0 = rank * ny_base + min(rank, remainder)
    ny_local = ny_base + (1 if rank < remainder else 0)
    y1 = y0 + ny_local  # exclusive in global indexing

    # Añadir halos
    # local array tamaño: (nx_global, ny_local + 2) para halos en y
    local = np.zeros((nx_global, ny_local + 2), dtype=np.float64)
    return local, y0, y1, ny_local

def apply_initial_condition(local, nx, ny_local, y0, y1, nx_global, ny_global):
    """
    Inicial: una gaussiana caliente en el centro del dominio global.
    Se mapea cada punto local a coordenadas globales para la condición inicial.
    """
    # parámetros de la gaussiana
    cx = nx_global / 2.0
    cy = ny_global / 2.0
    sigma = min(nx_global, ny_global) * 0.1

    for i in range(nx):
        gx = i + 0.5  # coordenada en x (centro de celda)
        for j_local in range(1, ny_local + 1):
            j_global = y0 + (j_local - 1) + 0.5
            val = math.exp(-((gx - cx)**2 + (j_global - cy)**2) / (2 * sigma * sigma))
            local[i, j_local] = val

def exchange_halos(comm, local, rank, size, nx, ny_local, tag_base=100):
    """
    Intercambio de halos en dirección Y entre procesos vecinos (rank-1, rank+1)
    Se usa comunicación no bloqueante.
    """
    reqs = []

    up = rank - 1
    down = rank + 1

    # enviar fila 1 (first interior row) hacia 'up' como su halo abajo
    if up >= 0:
        # enviar a up la fila local[:,1] y recibir en local[:,0]
        reqs.append(comm.Isend(local[:,1].copy(), dest=up, tag=tag_base+0))
        reqs.append(comm.Irecv(local[:,0], source=up, tag=tag_base+1))
    else:
        # frontera (Dirichlet 0) -> mantener local[:,0] = 0
        local[:,0].fill(0.0)

    # enviar fila ny_local (last interior row) hacia 'down' y recibir en local[:,ny_local+1]
    if down < size:
        reqs.append(comm.Isend(local[:,ny_local].copy(), dest=down, tag=tag_base+1))
        reqs.append(comm.Irecv(local[:,ny_local+1], source=down, tag=tag_base+0))
    else:
        local[:,ny_local+1].fill(0.0)

    # esperar todas
    MPI.Request.Waitall(reqs)

def step_explicit(local, nx, ny_local, dx, dy, dt, alpha):
    """
    Actualizar interior usando esquema explícito 5-point stencil (laplaciano 2D)
    Operamos sobre copia para mantener la invarianza de la iteración (o usar staging)
    """
    # coeficientes
    cx = alpha * dt / (dx*dx)
    cy = alpha * dt / (dy*dy)

    new = local.copy()
    # interior: i in [1..nx-2], j_local in [1..ny_local]
    # cuidado: schema con índices globales en x [0..nx-1], no halos en x (fronteras x = 0,nx-1 Dirichlet 0)
    for i in range(1, nx-1):
        im = i-1
        ip = i+1
        for j in range(1, ny_local+1):
            jm = j-1
            jp = j+1
            lap = (local[im,j] - 2*local[i,j] + local[ip,j])/(dx*dx) + (local[i,jm] - 2*local[i,j] + local[i,jp])/(dy*dy)
            new[i,j] = local[i,j] + alpha * dt * lap
    # aplicar condiciones de frontera en x (Dirichlet = 0)
    new[0,:] = 0.0
    new[nx-1,:] = 0.0
    return new

def save_local_output(local, rank, step, output_dir):
    os.makedirs(output_dir, exist_ok=True)
    path = os.path.join(output_dir, f"rank_{rank:04d}_step_{step:06d}.npy")
    # guardamos solo la parte interior (sin halos)
    np.save(path, local[:,1:-1])

def main():
    args = parse_args()
    comm = MPI.COMM_WORLD
    rank = comm.Get_rank()
    size = comm.Get_size()

    nx = args.nx
    ny = args.ny
    steps = args.steps
    dt = args.dt
    alpha = args.alpha

    dx = 1.0 / (nx - 1)
    dy = 1.0 / (ny - 1)

    local, y0, y1, ny_local = initialize_local_grid(nx, ny, rank, size)
    apply_initial_condition(local, nx, ny_local, y0, y1, nx, ny)

    # Estabilidad CFL para esquema explícito (2D)
    # dt <= 1/(2*alpha*(1/dx^2 + 1/dy^2))
    dt_max = 1.0 / (2*alpha*(1.0/(dx*dx) + 1.0/(dy*dy)))
    if dt > dt_max and rank == 0:
        print(f"WARNING: dt={dt} > dt_max={dt_max:.3e} (posible inestabilidad)")

    # imprimir info
    if rank == 0:
        print(f"MPI size={size}, global grid={nx}x{ny}, dx={dx:.3e}, dy={dy:.3e}, dt={dt}, steps={steps}")

    # main loop
    for step in range(steps):
        # 1) intercambio de halos
        exchange_halos(comm, local, rank, size, nx, ny_local)

        # 2) compute step
        local = step_explicit(local, nx, ny_local, dx, dy, dt, alpha)

        # 3) opcional: guardar cada N iteraciones (aquí cada 50)
        if step % 50 == 0:
            save_local_output(local, rank, step, args.output_dir)

        # 4) (opcional) check convergence (global) cada 100 steps
        if step % 100 == 0:
            # calcular norma local y reducirla
            local_norm = np.linalg.norm(local[:,1:-1])
            total_norm = comm.allreduce(local_norm, op=MPI.SUM)
            if rank == 0:
                print(f"step {step}: global sum-norm={total_norm:.6e}")

    # guardar estado final
    save_local_output(local, rank, steps-1, args.output_dir)

    if rank == 0:
        print("Done. Outputs in", args.output_dir)

if __name__ == "__main__":
    main()
