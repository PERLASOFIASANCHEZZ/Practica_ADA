import time        # Importa módulo para medir tiempo
import random      # Importa módulo para generar números aleatorios

def bubble(arr):
    n = len(arr)   # Obtiene el tamaño del arreglo
    for i in range(n):            # Se repite n veces
        swapped = False           # Bandera para detectar si hubo intercambio
        for j in range(0, n - i - 1):      # Ciclo interno: compara pares adyacentes
                                           # n - i - 1 porque los últimos i elementos ya están ordenados
            if arr[j] > arr[j + 1]:        # Si el elemento actual es mayor al siguiente
                arr[j], arr[j + 1] = arr[j + 1], arr[j]  # Los intercambia
                swapped = True             # Marca que hubo intercambio
        if not swapped:           # Si no hubo intercambios, el arreglo ya está ordenado
            break                 # Termina anticipadamente

sizes = [10, 100, 1_000] # Lista de tamaños a probar
#, 10_000, 1000000,1000000   
for size in sizes:
    data = [random.randint(0, size) for _ in range(size)]  # Genera arreglo aleatorio de 'size' elementos
    
    print(f"\n--- Tamaño {size} ---")
    print(f"Antes: {data}")        # Muestra arreglo sin ordenar

    start = time.time()            # Guarda tiempo de inicio
    bubble(data)                   # Ordena el arreglo
    elapsed = time.time() - start  # Calcula tiempo transcurrido

    print(f"Después: {data}")      # Muestra arreglo ordenado
    print(f"Bubble Sort size {size}: {elapsed:.5f}s")  # Muestra tiempo