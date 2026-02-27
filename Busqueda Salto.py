import time
import math
import random

def jump_search(arr, x):
    n = len(arr)                   # Tamaño del arreglo
    step = int(math.sqrt(n))       # Tamaño del salto: raíz cuadrada de n (ej: para 100 elementos, salta de 10 en 10)
    prev = 0                       # Guarda la posición anterior al salto

    while arr[min(step, n) - 1] < x:   # Salta bloques mientras el último elemento del bloque sea menor que x
        prev = step                     # Actualiza la posición anterior
        step += int(math.sqrt(n))       # Avanza al siguiente bloque
        if prev >= n: return -1         # Si se pasó del arreglo, el elemento no existe

    for i in range(prev, min(step, n)):  # Búsqueda lineal dentro del bloque encontrado
        if arr[i] == x: return i         # Si encuentra el elemento, retorna su índice
    return -1                            # Si no lo encuentra, retorna -1

sizes = [10, 100, 1_000]
#, 10_000, 100_000, 1_000_000
for size in sizes:
    data = sorted([random.randint(0, size) for _ in range(size)])  # Aleatorio pero ordenado
                                                                    # Jump Search requiere orden
    print(f"\n--- Tamaño {size} ---")
    print(f"Arreglo: {data}")

    x = int(input(f"Ingresa el número a buscar (0 a {size}): "))

    start = time.time()
    result = jump_search(data, x)  # Busca el número
    elapsed = time.time() - start

    if result != -1:
        print(f"Elemento {x} encontrado en el índice: {result}")
    else:
        print(f"Elemento {x} no encontrado en el arreglo")
    print(f"Jump Search size {size}: {elapsed:.8f}s")