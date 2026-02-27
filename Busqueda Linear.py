import time
import random

def linear(arr, x):
    for i, v in enumerate(arr):   # Recorre el arreglo obteniendo índice i y valor v
        if v == x: return i       # Si encuentra el valor, retorna su índice
    return -1                     # Si no lo encuentra, retorna -1

sizes = [10, 100, 1000]
for size in sizes:
    data = [random.randint(0, size) for _ in range(size)]  # Genera arreglo aleatorio

    print(f"\n--- Tamaño {size} ---")
    print(f"Arreglo: {data}")      # Muestra el arreglo

    x = int(input(f"Ingresa el número a buscar (0 a {size}): "))  # Pide número al usuario

    start = time.time()
    result = linear(data, x)       # Busca el número en el arreglo
    elapsed = time.time() - start

    if result != -1:               # Si el resultado no es -1, fue encontrado
        print(f"Elemento {x} encontrado en el índice: {result}")
    else:
        print(f"Elemento {x} no encontrado en el arreglo")
    print(f"Linear Search size {size}: {elapsed:.5f}s")