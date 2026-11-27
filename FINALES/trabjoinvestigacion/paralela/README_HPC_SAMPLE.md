# Paquete de ejemplo: Solver MPI 2D Heat (FDM explícito)
Este paquete contiene un ejemplo instructivo de cómo implementar una simulación numérica paralela
para la ecuación del calor en 2D usando MPI.

## Contenido
- `mpi_heat_2d.py` : implementación paralela con `mpi4py`. Divide el dominio en franjas horizontales,
  realiza intercambio de halos con comunicaciones no bloqueantes, y guarda salidas por proceso.
- `serial_demo.py` : demo serial para verificar el kernel numérico y obtener salidas rápidamente.

## Requisitos
- Python 3.8+
- numpy
- mpi4py (solo para `mpi_heat_2d.py`)
- Para ejecución en cluster: OpenMPI o MPICH (mpiexec/mpirun)

Instalación recomendada:
```
pip install numpy mpi4py
```

## Ejecución local (serial test)
1. Ejecutar demo serial:
```
python3 serial_demo.py
```
2. Revisar carpeta `output_serial_demo` con archivos `.npy` (se pueden abrir con NumPy o Python).

## Ejecución MPI (paralela)
Ejecuta con mpiexec (por ejemplo 4 procesos):
```
mpiexec -n 4 python3 mpi_heat_2d.py --nx 200 --ny 200 --steps 500 --dt 0.0005 --output-dir output_mpi
```
Notas:
- Asegúrate que `dt` respete la condición de estabilidad (el script avisa si puede ser inestable).
- Los archivos de salida se guardan como `rank_0000_step_000000.npy` por proceso. Se puede combinar externamente.

## Extensiones sugeridas (para proyecto)
- Reescribir el núcleo en C y usar MPI + OpenMP (híbrido) para mejorar rendimiento.
- Implementar esquema implícito (Crank-Nicolson) y resolver sistema lineal con PETSc.
- Añadir I/O paralelo (HDF5 / MPI-IO) para escribir un único archivo de salida.
- Implementar balanceo de carga para mallas adaptativas (AMR).

## Consejos de ejecución en cluster
- Solicita nodos y cores suficientes; mapea procesos para minimizar comunicación entre nodos.
- Usa `mpiexec -bind-to core -map-by socket` o la policy que recomiende tu scheduler (SLURM, PBS).
