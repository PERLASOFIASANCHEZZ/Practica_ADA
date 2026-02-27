import time
import random

def quick_sort(arr):
    arr.sort()    # Usa el método sort() de Python (Timsort) para ordenar el arreglo

sizes = [10, 100, 1_000]
#, 10_000, 100_000, 1_000_000
for size in sizes:
    data = [random.randint(0, size) for _ in range(size)]  # Genera arreglo aleatorio

    print(f"\n--- Tamaño {size} ---")
    print(f"Antes: {data}")        # Muestra arreglo sin ordenar

    start = time.time()
    quick_sort(data)               # Ordena el arreglo
    elapsed = time.time() - start

    print(f"Después: {data}")      # Muestra arreglo ordenado
    print(f"Quick Sort size {size}: {elapsed:.5f}s")