#!/usr/bin/env python3
# Demo serial para validar el kernel numérico sin MPI.
# Ejecutar: python3 serial_demo.py
import numpy as np
import math
import os

def create_grid(nx, ny):
    return np.zeros((nx, ny), dtype=np.float64)

def apply_initial(u, nx, ny):
    cx = nx / 2.0
    cy = ny / 2.0
    sigma = min(nx, ny) * 0.1
    for i in range(nx):
        for j in range(ny):
            u[i,j] = math.exp(-((i+0.5-cx)**2 + (j+0.5-cy)**2) / (2*sigma*sigma))

def step_explicit(u, dx, dy, dt, alpha):
    nx, ny = u.shape
    new = u.copy()
    for i in range(1, nx-1):
        for j in range(1, ny-1):
            lap = (u[i-1,j] - 2*u[i,j] + u[i+1,j])/(dx*dx) + (u[i,j-1] - 2*u[i,j] + u[i,j+1])/(dy*dy)
            new[i,j] = u[i,j] + alpha * dt * lap
    # fronteras Dirichlet=0
    new[0,:] = 0.0
    new[-1,:] = 0.0
    new[:,0] = 0.0
    new[:,-1] = 0.0
    return new

def run_demo():
    nx = 80
    ny = 80
    steps = 200
    dt = 0.0005
    alpha = 1.0
    dx = 1.0/(nx-1)
    dy = 1.0/(ny-1)

    u = create_grid(nx, ny)
    apply_initial(u, nx, ny)
    outdir = "output_serial_demo"
    os.makedirs(outdir, exist_ok=True)

    for s in range(steps):
        u = step_explicit(u, dx, dy, dt, alpha)
        if s % 50 == 0:
            np.save(os.path.join(outdir, f"step_{s:04d}.npy"), u)
            print("saved step", s)
    np.save(os.path.join(outdir, "final.npy"), u)
    print("Demo finished. Outputs in", outdir)

if __name__ == "__main__":
    run_demo()
