!pip install multiprocessing

import multiprocessing as mp
print("Cantidad de procesadores: " + str(mp.cpu_count()))

import multiprocessing as mp
import time

def tarea(nombre):
    print(f"Empieza proceso {nombre}")
    if nombre % 2 == 0:
        time.sleep(2)
    else:
        time.sleep(1)
    print(f"Finaliza proceso {nombre}")

if __name__ == '__main__':
    procesos = []
    for i in range(5):
        p = mp.Process(target=tarea, args=(i,))
        procesos.append(p)
    for p in procesos:
        p.start()
    for p in procesos:
        p.join()


import multiprocessing as mp
import time
datos = [1, 2, 3, 4, 5]
datos2 = []
for i in datos:
    datos2.append(i**2)
print(datos2)

from multiprocessing import Pool
import multiprocessing as mp
import time
def cuadrado(n):
    time.sleep(2)
    return n*n
if __name__ == '__main__':
    pool = Pool()
    datos2 = pool.map(cuadrado, datos)
    #pool.join()
    pool.close()
    print(datos2)


def fibo(n):
    if n == 0:
        return 0
    elif n == 1:
        return 1
    else:
        return fibo(n - 1) + fibo (n - 2)

if __name__ == '__main__':
    inicio = time.time()
    datos = [fibo(i) for i in range(1,20,2)]
    fin = time.time()
    print(datos)
    print(fin - inicio)



def fibo(n):
    if n == 0:
        return 0
    elif n == 1:
        return 1
    else:
        return fibo(n - 1) + fibo (n - 2)

if __name__ == '__main__':
    pool = Pool()
    datos = [i for i in range(1,35,2)]
    inicio = time.time()
    datos2 = pool.map(fibo, datos)
    fin = time.time()
    pool.close()
    print(datos2)
    print(fin - inicio)

import math
n = 3
phi = (1 + math.sqrt(5)) / 2
psi = (1 - math.sqrt(5)) / 2
fn = (phi**n - psi**n) / math.sqrt(5)
print(int(round(fn)))


##
def fibo(n):
    phi = (1 + math.sqrt(5)) / 2
    psi = (1 - math.sqrt(5)) / 2
    fn = (phi**n - psi**n) / math.sqrt(5)
    return int(round(fn))

if __name__ == '__main__':
    inicio = time.time()
    datos = [fibo(i) for i in range(1, 20, 2)]
    fin = time.time()
    print(datos)
    print(fin - inicio)


def fibo(n):
    phi = (1 + math.sqrt(5)) / 2
    psi = (1 - math.sqrt(5)) / 2
    fn = (phi**n - psi**n) / math.sqrt(5)
    return int(round(fn))

if __name__ == '__main__':
    pool = Pool()
    datos = [i for i in range(1,35,2)]
    inicio = time.time()
    datos2 = pool.map(fibo, datos)
    fin = time.time()
    pool.close()
    print(datos2)
    print(fin - inicio)