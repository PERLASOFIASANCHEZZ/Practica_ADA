#include <stdio.h>      // Para printf
#include <stdlib.h>     // Para rand(), srand(), malloc() y qsort()
#include <time.h>       // Para medir tiempo y seed del random

// Función de comparación requerida por qsort()
// Retorna negativo, cero o positivo según el orden de a y b
int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);   // Ordena de menor a mayor
}

// Función Quick Sort usando qsort() de la librería estándar de C
// equivalente al arr.sort() de Python
void quick_sort(int arr[], int n) {
    qsort(arr, n, sizeof(int), compare);  // Ordena el arreglo usando qsort()
                                          // arr = arreglo, n = tamaño,
                                          // sizeof(int) = tamaño de cada elemento,
                                          // compare = función de comparación
}

// Función para imprimir el arreglo
void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");      // Agrega coma entre elementos
    }
    printf("]\n");
}

int main() {
    int sizes[] = {10, 100, 1000};        // Lista de tamaños a probar
    int numSizes = 3;                     // Cantidad de tamaños

    srand(time(NULL));                    // Inicializa la semilla del random con el tiempo actual

    for (int s = 0; s < numSizes; s++) {
        int size = sizes[s];

        // Reserva memoria dinámica para el arreglo
        int *data = (int *)malloc(size * sizeof(int));

        // Genera arreglo aleatorio de 'size' elementos
        for (int i = 0; i < size; i++) {
            data[i] = rand() % (size + 1);  // Número aleatorio entre 0 y size
        }

        printf("\n--- Tamaño %d ---\n", size);
        printf("Antes: ");
        printArray(data, size);             // Muestra arreglo sin ordenar

        clock_t start = clock();            // Guarda tiempo de inicio
        quick_sort(data, size);             // Ordena el arreglo
        clock_t end = clock();              // Guarda tiempo de fin

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;  // Calcula tiempo transcurrido

        printf("Después: ");
        printArray(data, size);             // Muestra arreglo ordenado
        printf("Quick Sort size %d: %.5fs\n", size, elapsed);      // Muestra tiempo

        free(data);                         // Libera la memoria reservada
    }

    return 0;
}