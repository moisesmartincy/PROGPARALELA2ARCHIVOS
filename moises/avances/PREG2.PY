from multiprocessing import Pool
import threading
import math
import time

def fibonacii(n):
    if n <= 0:
        return 0
    phi = (1 + math.sqrt(5)) / 2
    psi = (1 - math.sqrt(5)) / 2
    return round((phi**n - psi**n) / math.sqrt(5))

def fibomultiprocesing(N):
    with Pool() as p:
        serie = p.map(fibonacci_formula, range(1, N + 1))
    return serie

def fibothread(N):
    serie = [0] * N
    
    def fib_thread(n, result_list):
        result_list[n-1] = fibonacci_formula(n)
    
    threads = []
    for i in range(1, N + 1):
        thread = threading.Thread(target=fib_thread, args=(i, serie))
        threads.append(thread)
        thread.start()
    
    for thread in threads:
        thread.join()
    
    return serie


def benchmark_approaches(N):
    print(f"\n{'='*50}")
    print(f"BENCHMARK PARA N = {N}")
    print(f"{'='*50}")
    
    start = time.time()
    
    start = time.time()
    serie_mp = calculate_fibonacci_multiprocessing(N)
    time_mp = time.time() - start
    
    start = time.time()
    serie_th = calculate_fibonacci_threading(N)
    time_th = time.time() - start
    
    assert serie_seq == serie_mp == serie_th
    
    print(f"Resultado: {serie_seq}")

if __name__ == "__main__":
    N = 10
    
    print("COMPARACIÓN DE ENFOQUES PARA FIBONACCI")
    
    benchmark_approaches(N)
    
    print(f"Multiprocessing: {calculate_fibonacci_multiprocessing(N)}")
    print(f"Threading:       {calculate_fibonacci_threading(N)}")
    print(f"Secuencial:      {calculate_fibonacci_sequential(N)}")