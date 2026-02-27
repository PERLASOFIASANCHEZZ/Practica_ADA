import time
import random

def binary(arr, x):
    l, r = 0, len(arr) - 1        # l = límite izquierdo, r = límite derecho

    while l <= r:                  # Mientras el espacio de búsqueda no esté vacío
        m = (l + r) // 2          # Calcula el índice del elemento del medio
        if arr[m] == x: return m  # Si el medio es el buscado, retorna su índice
        elif arr[m] < x: l = m + 1  # Si el medio es menor, busca en la mitad derecha
        else: r = m - 1             # Si el medio es mayor, busca en la mitad izquierda
    return -1                      # Si no lo encuentra, retorna -1

sizes = [10, 100, 1000]
for size in sizes:
    data = sorted([random.randint(0, size) for _ in range(size)])  # Aleatorio pero ordenado
                                                                    # Binary Search requiere orden
    print(f"\n--- Tamaño {size} ---")
    print(f"Arreglo: {data}")

    x = int(input(f"Ingresa el número a buscar (0 a {size}): "))

    start = time.time()
    result = binary(data, x)       # Busca el número
    elapsed = time.time() - start

    if result != -1:
        print(f"Elemento {x} encontrado en el índice: {result}")
    else:
        print(f"Elemento {x} no encontrado en el arreglo")
    print(f"Binary Search size {size}: {elapsed:.8f}s")