#include <stdio.h>      // Para printf
#include <stdlib.h>     // Para rand() y srand()
#include <time.h>       // Para medir tiempo y seed del random

// Función para intercambiar dos elementos
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Función Bubble Sort
void bubble(int arr[], int n) {
    int swapped;                          // Bandera para detectar si hubo intercambio
    for (int i = 0; i < n; i++) {        // Se repite n veces
        swapped = 0;                      // Reinicia la bandera en cada pasada
        for (int j = 0; j < n - i - 1; j++) {  // Compara pares adyacentes
                                                // n - i - 1 porque los últimos i elementos ya están ordenados
            if (arr[j] > arr[j + 1]) {          // Si el elemento actual es mayor al siguiente
                swap(&arr[j], &arr[j + 1]);     // Los intercambia
                swapped = 1;                    // Marca que hubo intercambio
            }
        }
        if (!swapped) break;             // Si no hubo intercambios, el arreglo ya está odenado
    }
}

// Función para imprimir el arreglo
void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");     // Agrega coma entre elementos
    }
    printf("]\n");
}

int main() {
    int sizes[] = {10, 100, 1000};       // Lista de tamaños a probar
    int numSizes = 3;                    // Cantidad de tamaños

    srand(time(NULL));                   // Inicializa la semilla del random con el tiempo actual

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
        printArray(data, size);              // Muestra arreglo sin ordenar

        clock_t start = clock();             // Guarda tiempo de inicio
        bubble(data, size);                  // Ordena el arreglo
        clock_t end = clock();               // Guarda tiempo de fin

        // Calcula tiempo transcurrido en segundos
        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Después: ");
        printArray(data, size);              // Muestra arreglo ordenado
        printf("Bubble Sort size %d: %.5fs\n", size, elapsed);  // Muestra tiempo

        free(data);                          // Libera la memoria reservada
    }

    return 0;
}