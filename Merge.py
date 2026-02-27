import time
import random

def merge_sort(arr):
    if len(arr) > 1:               # Caso base: si el arreglo tiene 1 elemento, ya está ordenado
        mid = len(arr) // 2        # Encuentra el punto medio
        L, R = arr[:mid], arr[mid:]  # Divide el arreglo en mitad izquierda y derecha

        merge_sort(L)              # Ordena recursivamente la mitad izquierda
        merge_sort(R)              # Ordena recursivamente la mitad derecha

        i = j = k = 0             # i = índice de L, j = índice de R, k = índice de arr

        while i < len(L) and j < len(R):   # Mientras ambas mitades tengan elementos
            if L[i] < R[j]:                # Si el elemento izquierdo es menor
                arr[k] = L[i]; i += 1      # Lo coloca en arr y avanza en L
            else:
                arr[k] = R[j]; j += 1      # Si no, coloca el derecho y avanza en R
            k += 1                         # Avanza en el arreglo principal

        while i < len(L):                  # Si quedaron elementos en L
            arr[k] = L[i]; i += 1; k += 1  # Los agrega al arreglo

        while j < len(R):                  # Si quedaron elementos en R
            arr[k] = R[j]; j += 1; k += 1  # Los agrega al arreglo

sizes = [10, 100, 1_000]
#, 10_000, 100_000, 1_000_000
for size in sizes:
    data = [random.randint(0, size) for _ in range(size)]  # Genera arreglo aleatorio

    print(f"\n--- Tamaño {size} ---")
    print(f"Antes: {data}")        # Muestra arreglo sin ordenar

    start = time.time()
    merge_sort(data)               # Ordena el arreglo
    elapsed = time.time() - start

    print(f"Después: {data}")      # Muestra arreglo ordenado
    print(f"Merge Sort size {size}: {elapsed:.5f}s")