#include <stdio.h>      // Para printf
#include <stdlib.h>     // Para rand(), srand() y malloc()
#include <time.h>       // Para medir tiempo y seed del random

// Función Merge Sort
void merge_sort(int arr[], int n) {
    if (n > 1) {                              // Caso base: si el arreglo tiene 1 elemento, ya está ordenado
        int mid = n / 2;                      // Encuentra el punto medio

        // Reserva memoria para las mitades izquierda y derecha
        int *L = (int *)malloc(mid * sizeof(int));
        int *R = (int *)malloc((n - mid) * sizeof(int));

        // Copia los elementos a cada mitad
        for (int i = 0; i < mid; i++)
            L[i] = arr[i];                    // Llena la mitad izquierda
        for (int i = mid; i < n; i++)
            R[i - mid] = arr[i];              // Llena la mitad derecha

        merge_sort(L, mid);                   // Ordena recursivamente la mitad izquierda
        merge_sort(R, n - mid);               // Ordena recursivamente la mitad derecha

        int i = 0, j = 0, k = 0;             // i = índice de L, j = índice de R, k = índice de arr

        while (i < mid && j < n - mid) {      // Mientras ambas mitades tengan elementos
            if (L[i] < R[j]) {                // Si el elemento izquierdo es menor
                arr[k] = L[i]; i++;           // Lo coloca en arr y avanza en L
            } else {
                arr[k] = R[j]; j++;           // Si no, coloca el derecho y avanza en R
            }
            k++;                              // Avanza en el arreglo principal
        }

        while (i < mid) {                     // Si quedaron elementos en L
            arr[k] = L[i]; i++; k++;          // Los agrega al arreglo
        }

        while (j < n - mid) {                 // Si quedaron elementos en R
            arr[k] = R[j]; j++; k++;          // Los agrega al arreglo
        }

        free(L);                              // Libera memoria de la mitad izquierda
        free(R);                              // Libera memoria de la mitad derecha
    }
}

// Función para imprimir el arreglo
void printArray(int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");          // Agrega coma entre elementos
    }
    printf("]\n");
}

int main() {
    int sizes[] = {10, 100, 1000};            // Lista de tamaños a probar
    int numSizes = 3;                         // Cantidad de tamaños

    srand(time(NULL));                        // Inicializa la semilla del random con el tiempo actual

    for (int s = 0; s < numSizes; s++) {
        int size = sizes[s];

        // Reserva memoria dinámica para el arreglo
        int *data = (int *)malloc(size * sizeof(int));

        // Genera arreglo aleatorio de 'size' elementos
        for (int i = 0; i < size; i++) {
            data[i] = rand() % (size + 1);   // Número aleatorio entre 0 y size
        }

        printf("\n--- Tamaño %d ---\n", size);
        printf("Antes: ");
        printArray(data, size);               // Muestra arreglo sin ordenar

        clock_t start = clock();              // Guarda tiempo de inicio
        merge_sort(data, size);               // Ordena el arreglo
        clock_t end = clock();                // Guarda tiempo de fin

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;  // Calcula tiempo transcurrido

        printf("Después: ");
        printArray(data, size);               // Muestra arreglo ordenado
        printf("Merge Sort size %d: %.5fs\n", size, elapsed);      // Muestra tiempo

        free(data);                           // Libera la memoria del arreglo principal
    }

    return 0;
}